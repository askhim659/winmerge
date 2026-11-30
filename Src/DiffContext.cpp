/////////////////////////////////////////////////////////////////////////////
//    WinMerge:  an interactive diff/merge utility
//    Copyright (C) 1997-2000  Thingamahoochie Software
//    Author: Dean Grimm
//    SPDX-License-Identifier: GPL-2.0-or-later
/////////////////////////////////////////////////////////////////////////////
/**
 *  @file DiffContext.cpp
 *
 *  @brief Implementation of CDiffContext
 */ 

#include "pch.h"
#include "DiffContext.h"
#include "CompareOptions.h"
#include "Merge20/Merge20FolderImpact.h"
#include "VersionInfo.h"
#include "paths.h"
#include "codepage_detect.h"
#include "IAbortable.h"
#include "DiffWrapper.h"
#include "FilterEngine/FilterExpression.h"
#include "RenameMoveDetection.h"
#include "DebugNew.h"

using Poco::FastMutex;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

/**
 * @brief Construct CDiffContext.
 *
 * @param [in] pszLeft Initial left-side path.
 * @param [in] pszRight Initial right-side path.
 * @param [in] compareMethod Main compare method for this compare.
 */
CDiffContext::CDiffContext(const PathContext & paths, int compareMethod)
: m_piFilterGlobal(nullptr)
, m_piPluginInfos(nullptr)
, m_nCompMethod(compareMethod)
, m_bIgnoreSmallTimeDiff(false)
, m_pCompareStats(nullptr)
, m_piAbortable(nullptr)
, m_bStopAfterFirstDiff(false)
, m_pFilterList(nullptr)
, m_pSubstitutionList(nullptr)
, m_pContentCompareOptions(nullptr)
, m_pQuickCompareOptions(nullptr)
, m_pOptions(nullptr)
, m_bPluginsEnabled(false)
, m_bRecursive(false)
, m_bWalkUniques(true)
, m_bIgnoreReparsePoints(false)
, m_bIgnoreCodepage(false)
, m_iGuessEncodingType(0)
, m_nQuickCompareLimit(0)
, m_nBinaryCompareLimit(0)
, m_bEnableImageCompare(false)
, m_pImgfileFilter(nullptr)
, m_dColorDistanceThreshold(0.0)
, m_bPreferWICDecoder(false)
, m_pRenameMoveDetection(nullptr)
{
	int index;
	for (index = 0; index < paths.GetSize(); index++)
		m_paths.SetPath(index, paths[index]);
}

/**
 * @brief Destructor.
 */
CDiffContext::~CDiffContext() = default;

/**
 * @brief Merge20 (S1): review state of one file from the sidecar map.
 * @param [in] relPath Relative path (DIFFITEM::getItemRelativePath()).
 * @return Review state, TODO when the file has no entry yet.
 */
ReviewState CDiffContext::GetMerge20ReviewState(const String& relPath) const
{
	return m_merge20FileStates.GetReviewState(relPath);
}

/**
 * @brief Merge20 (Panel P0, design section 12.5): tell the registered
 * frame that a per-file state changed, so its file-list panel can
 * refresh. The frame's callback posts MSG_MERGE20_FILELIST_REFRESH
 * to itself (no polling). A no-op when no frame is registered.
 */
/**
 * @brief Merge20 (Panel P1, design section 12.5): register one more
 * frame for the notification, keyed by its window handle. Registering
 * twice with the same key replaces that frame's callback, so a frame
 * that registers again (recreated, for example) is never notified
 * twice. Entries of closed frames are removed by
 * RemoveMerge20FileListNotifyCallback (Panel P3); until then their
 * callback only posts to a destroyed HWND, which is a harmless no-op.
 */
void CDiffContext::AddMerge20FileListNotifyCallback(std::uintptr_t key, Merge20FileListNotifyCallback callback)
{
	for (auto& entry : m_merge20FileListNotifyExtra)
	{
		if (entry.first == key)
		{
			entry.second = std::move(callback);
			return;
		}
	}
	m_merge20FileListNotifyExtra.emplace_back(key, std::move(callback));
}

/**
 * @brief Merge20 (Panel P3, design section 12.5): unregister one
 * frame's notification. Erases every entry with the key (there is
 * at most one: Add replaces same-key entries); an unknown key is
 * a no-op, so a frame destroyed without registering, or registered
 * twice, is safe to remove.
 */
void CDiffContext::RemoveMerge20FileListNotifyCallback(std::uintptr_t key)
{
	for (auto it = m_merge20FileListNotifyExtra.begin(); it != m_merge20FileListNotifyExtra.end();)
	{
		if (it->first == key)
			it = m_merge20FileListNotifyExtra.erase(it);
		else
			++it;
	}
}

/**
 * @brief Merge20 (Panel P1, design section 12.5): suspend the
 * notification while a bulk update runs. Nested suspends nest.
 */
void CDiffContext::SuspendMerge20FileListNotify() const
{
	++m_nMerge20FileListNotifySuspend;
}

/**
 * @brief Merge20 (Panel P1, design section 12.5): end one suspend.
 * When the outermost suspend ends and a change happened while
 * suspended, notify once with the final state.
 */
void CDiffContext::ResumeMerge20FileListNotify() const
{
	if (m_nMerge20FileListNotifySuspend > 0)
		--m_nMerge20FileListNotifySuspend;
	if (m_nMerge20FileListNotifySuspend == 0 && m_bMerge20FileListNotifyPending)
	{
		m_bMerge20FileListNotifyPending = false;
		NotifyMerge20FileListChanged();
	}
}

void CDiffContext::NotifyMerge20FileListChanged() const
{
	if (m_nMerge20FileListNotifySuspend > 0)
	{
		m_bMerge20FileListNotifyPending = true;
		return;
	}
	if (m_merge20FileListNotify)
		m_merge20FileListNotify();
	for (const auto& entry : m_merge20FileListNotifyExtra)
	{
		if (entry.second)
			entry.second();
	}
}

/**
 * @brief Merge20 (S1): set the review state of one file in the sidecar map.
 * @param [in] relPath Relative path (DIFFITEM::getItemRelativePath()).
 * @param [in] state New review state.
 */
void CDiffContext::SetMerge20ReviewState(const String& relPath, ReviewState state)
{
	m_merge20FileStates.SetReviewState(relPath, state);
	NotifyMerge20FileListChanged();
}

/**
 * @brief Merge20 (S2): initial output flag from the existence category.
 * @param [in] di Difference item.
 * @return False for identical files and for NEW_ONLY files (2-way
 * right-only), true otherwise (changed files and OLD_ONLY files).
 * This is the initial value of Merge20FileState::includeInOutput
 * (design section 3.2, spec section 4(b)); it is used only while the
 * file has no sidecar entry yet.
 */
static bool IsMerge20InitialIncludeInOutput(const CDiffContext& ctxt, const DIFFITEM& di)
{
	if (di.diffcode.isResultSame())
		return false;
	if (ctxt.GetCompareDirs() < 3 && di.diffcode.isSideSecondOnly())
		return false;
	return true;
}

/**
 * @brief Merge20 (S2): set the review state of one item.
 * @param [in] di Difference item.
 * @param [in] state New review state.
 */
void CDiffContext::SetMerge20ReviewState(const DIFFITEM& di, ReviewState state)
{
	const String relPath = di.getItemRelativePath();
	if (!m_merge20FileStates.HasState(relPath))
		m_merge20FileStates.GetOrCreateState(relPath).includeInOutput = IsMerge20InitialIncludeInOutput(*this, di);
	m_merge20FileStates.SetReviewState(relPath, state);
	NotifyMerge20FileListChanged();
}

/**
 * @brief Merge20 (S2): output checkbox flag of one file.
 * @param [in] di Difference item.
 * @return Stored flag when the file has an entry, otherwise the initial
 * value from its existence category.
 */
bool CDiffContext::GetMerge20IncludeInOutput(const DIFFITEM& di) const
{
	const String relPath = di.getItemRelativePath();
	if (m_merge20FileStates.HasState(relPath))
		return m_merge20FileStates.GetIncludeInOutput(relPath);
	return IsMerge20InitialIncludeInOutput(*this, di);
}

/**
 * @brief Merge20 (S2): set the output checkbox flag of one file.
 * @param [in] di Difference item.
 * @param [in] include New output flag.
 * @param [in] bRecordUndo False for bulk / linkage / restore callers
 *             (batch check, conclusion linkage): only a single user
 *             toggle is an undo step (B10). A toggle that changes
 *             nothing is never recorded.
 */
void CDiffContext::SetMerge20IncludeInOutput(const DIFFITEM& di, bool include, bool bRecordUndo /*= true*/)
{
	const bool bOldInclude = GetMerge20IncludeInOutput(di);
	m_merge20FileStates.SetIncludeInOutput(di.getItemRelativePath(), include);
	if (bRecordUndo && bOldInclude != include)
	{
		Merge20UndoEntry entry;
		entry.kind = Merge20UndoKind::IncludeInOutput;
		entry.relPath = di.getItemRelativePath();
		entry.oldInclude = bOldInclude;
		entry.newInclude = include;
		Merge20RecordUndo(entry);
	}
	NotifyMerge20FileListChanged();
}

/**
 * @brief Merge20 (B10): set the output checkbox flag of one file, by relative path.
 * @param [in] relPath Relative path (DIFFITEM::getItemRelativePath()).
 * @param [in] include New output flag.
 * Raw setter for undo application: no linkage, no recording.
 */
void CDiffContext::SetMerge20IncludeInOutput(const String& relPath, bool include)
{
	m_merge20FileStates.SetIncludeInOutput(relPath, include);
	NotifyMerge20FileListChanged();
}

/**
 * @brief Merge20 (S2): set the review state and apply the output linkage.
 * @param [in] di Difference item.
 * @param [in] state New review state.
 * @param [in] bRecordUndo False for non-user callers (none today:
 *             every caller is a user operation -- folder-list keys,
 *             panel cycling -- so the default records). The entry
 *             holds the review state and the output flag before and
 *             after the linkage, so undo rewinds both at once (B10).
 */
void CDiffContext::ApplyMerge20ReviewState(const DIFFITEM& di, ReviewState state, bool bRecordUndo /*= true*/)
{
	const String relPath = di.getItemRelativePath();
	const ReviewState oldReview = GetMerge20ReviewState(relPath);
	const bool bOldInclude = GetMerge20IncludeInOutput(di);
	// Merge20 (Panel P5f, D-12): set the review state without
	// notifying here. The old code called SetMerge20ReviewState
	// (which notifies) and then notified again after the output
	// linkage below, so one review change posted two refreshes
	// (the double notification §38.2 recorded as intentional).
	// The state set itself is inlined (including the initial
	// output-flag seeding SetMerge20ReviewState does), and the
	// single notification below carries the final state, review
	// state and output flag together.
	if (!m_merge20FileStates.HasState(relPath))
		m_merge20FileStates.GetOrCreateState(relPath).includeInOutput = IsMerge20InitialIncludeInOutput(*this, di);
	m_merge20FileStates.SetReviewState(relPath, state);
	Merge20FileState& st = m_merge20FileStates.GetOrCreateState(di.getItemRelativePath());
	switch (state)
	{
	case ReviewState::DONE:
		// DONE turns the output flag back ON, except for NEW_ONLY files
		// (2-way right-only), which stay OFF (HTML setRev/cycRev).
		if (!(GetCompareDirs() < 3 && di.diffcode.isSideSecondOnly()))
			st.includeInOutput = true;
		break;
	case ReviewState::HOLD:
	case ReviewState::KEEP:
		st.includeInOutput = false;
		break;
	case ReviewState::TODO:
	case ReviewState::SPECIAL:
	default:
		break;
	}
	// The single notification, with the final state.
	NotifyMerge20FileListChanged();
	if (bRecordUndo)
	{
		Merge20UndoEntry entry;
		entry.kind = Merge20UndoKind::ReviewState;
		entry.relPath = relPath;
		entry.oldReview = oldReview;
		entry.newReview = state;
		entry.oldInclude = bOldInclude;
		entry.newInclude = GetMerge20IncludeInOutput(di);
		Merge20RecordUndo(entry);
	}
}

/**
 * @brief Merge20 (S4): store the classification of one file.
 * @param [in] relPath Relative path (DIFFITEM::getItemRelativePath()).
 * @param [in] state Classification result from Merge20ClassifyDoc (or
 * the bulk path, D10).
 * Only the S4 fields are copied (action, risk, counts, summary,
 * encodings, classified flag, and since D10 the simpleCompare flag);
 * the review state, output flag and memo that the user may already
 * have set are kept.
 * Merge20 (B6): the S4 symbols are copied too (impactSymbols), and
 * a fresh classification invalidates the previous aggregation
 * (the symbols may have changed), so the counts go back to
 * not-computed and the file is queued for aggregation again by
 * the caller (CDirDoc::SetMerge20Classification).
 */
void CDiffContext::SetMerge20Classification(const String& relPath, const Merge20FileState& state)
{
	Merge20FileState& st = m_merge20FileStates.GetOrCreateState(relPath);
	st.classified = true;
	st.action = state.action;
	st.risk = state.risk;
	st.nMissing = state.nMissing;
	st.nModified = state.nModified;
	st.nAdded = state.nAdded;
	st.nExcluded = state.nExcluded;
	st.summary = state.summary;
	st.leftEncoding = state.leftEncoding;
	st.rightEncoding = state.rightEncoding;
	st.simpleCompare = state.simpleCompare;
	st.impactSymbols = state.impactSymbols;
	st.impactHits = Merge20FolderImpactNotComputed;
	st.impactFiles = 0;
	st.impactComputing = false;
	st.impactLimitReached = false;
	NotifyMerge20FileListChanged();
}

/**
 * @brief Merge20 (B6): mark one file's impact search as running.
 * @param [in] relPath Relative path (DIFFITEM::getItemRelativePath()).
 * The folder list shows an ellipsis in the Impact column while
 * this is set; the finished result (SetMerge20FolderImpactResult)
 * clears it. A no-op when the file already has a finished result
 * (the search never starts for such a file).
 */
void CDiffContext::SetMerge20FolderImpactStarted(const String& relPath)
{
	Merge20FileState& st = m_merge20FileStates.GetOrCreateState(relPath);
	if (st.impactHits != Merge20FolderImpactNotComputed)
		return;
	st.impactComputing = true;
	NotifyMerge20FileListChanged();
}

/**
 * @brief Merge20 (B6): store one file's finished impact aggregation.
 * @param [in] relPath Relative path (DIFFITEM::getItemRelativePath()).
 * @param [in] hitCount Uses found in other files (0 when the search ran and found nothing).
 * @param [in] filesAffected Distinct other files with at least one use.
 * @param [in] limitReached True when the 80-hit cutoff stopped the scan.
 * Clears the computing mark. The folder list shows the count (0
 * included: an explicit "searched, nothing found"); files that
 * were never searched keep impactHits at NotComputed and show
 * nothing.
 */
void CDiffContext::SetMerge20FolderImpactResult(const String& relPath, int hitCount, int filesAffected, bool limitReached)
{
	Merge20FileState& st = m_merge20FileStates.GetOrCreateState(relPath);
	st.impactHits = hitCount;
	st.impactFiles = filesAffected;
	st.impactComputing = false;
	st.impactLimitReached = limitReached;
	NotifyMerge20FileListChanged();
}

/**
 * @brief Merge20 (S8): audit memo of one file from the sidecar map.
 * @param [in] relPath Relative path (DIFFITEM::getItemRelativePath()).
 * @return Memo text, empty when the file has no entry yet.
 */
String CDiffContext::GetMerge20Memo(const String& relPath) const
{
	return m_merge20FileStates.GetMemo(relPath);
}

/**
 * @brief Merge20 (S8): set the audit memo of one file in the sidecar map.
 * @param [in] relPath Relative path (DIFFITEM::getItemRelativePath()).
 * @param [in] memo New memo text.
 */
void CDiffContext::SetMerge20Memo(const String& relPath, const String& memo)
{
	m_merge20FileStates.SetMemo(relPath, memo);
	NotifyMerge20FileListChanged();
}

/**
 * @brief Merge20 (S8): store the per-diff judgments of one file.
 * @param [in] relPath Relative path (DIFFITEM::getItemRelativePath()).
 * @param [in] judgments Judgments extracted from the file's merge doc.
 *
 * Merge20 (Panel P5e, D-5): notify the file-list panel when the
 * stored judgments actually changed, so a B1 conclusion made in
 * an open file compare reaches the B4 remainder line (the stash
 * runs on merge-doc close and before a session save, and inside
 * GetMerge20CloseWarnCounts during a panel refresh). The
 * notification is change-gated on purpose: the stash also runs
 * on every panel refresh, and an unconditional notification
 * there would post another refresh on every refresh. An
 * identical stash stays silent; a changed stash notifies once
 * (a suspended notification still coalesces through
 * NotifyMerge20FileListChanged).
 */
void CDiffContext::SetMerge20DiffJudgments(const String& relPath, const std::vector<Merge20DiffJudgment>& judgments)
{
	Merge20FileState& state = m_merge20FileStates.GetOrCreateState(relPath);
	bool changed = state.diffJudgments.size() != judgments.size();
	if (!changed)
	{
		for (size_t i = 0; i < judgments.size(); ++i)
		{
			if (!Merge20DiffJudgmentEquals(state.diffJudgments[i], judgments[i]))
			{
				changed = true;
				break;
			}
		}
	}
	state.diffJudgments = judgments;
	if (changed)
		NotifyMerge20FileListChanged();
}

/**
 * @brief Merge20 (D5): store the split diff groups of one file.
 * @param [in] relPath Relative path (DIFFITEM::getItemRelativePath()).
 * @param [in] groups Split groups of the file's merge doc.
 */
void CDiffContext::SetMerge20SplitGroups(const String& relPath, const std::vector<Merge20SplitGroup>& groups)
{
	m_merge20FileStates.GetOrCreateState(relPath).splitGroups = groups;
}

/**
 * @brief Merge20 (S8): restore a whole saved per-file state.
 * @param [in] relPath Relative path (DIFFITEM::getItemRelativePath()).
 * @param [in] state Saved state from the session file. Every field is
 * copied verbatim, including the review state, output flag, memo and
 * diff judgments.
 */
void CDiffContext::SetMerge20SessionState(const String& relPath, const Merge20FileState& state)
{
	m_merge20FileStates.GetOrCreateState(relPath) = state;
}

/**
 * @brief Merge20 (S8): reset a file whose contents changed since the
 * session was saved (spec section 6.1).
 * @param [in] di Difference item.
 * The review state returns to TODO, the output flag to its initial
 * value, and the classification and diff judgments are cleared. The
 * audit memo is kept: it is the reviewer's note, not a claim about
 * the file's contents.
 */
void CDiffContext::ResetMerge20ChangedFile(const DIFFITEM& di)
{
	Merge20FileState& st = m_merge20FileStates.GetOrCreateState(di.getItemRelativePath());
	const String memo = st.memo;
	st = Merge20FileState{};
	st.memo = memo;
	st.includeInOutput = IsMerge20InitialIncludeInOutput(*this, di);
}

/**
 * @brief Update info in item in result list from disk.
 * This function updates result list item's file information from actual
 * file in the disk. This updates info like date, size and attributes.
 * @param [in] diffpos DIFFITEM to update.
 * @param [in] nIndex index to update 
 */
void CDiffContext::UpdateStatusFromDisk(DIFFITEM *diffpos, int nIndex)
{
	DIFFITEM &di = GetDiffRefAt(diffpos);
	di.diffFileInfo[nIndex].ClearPartial();
	if (di.diffcode.exists(nIndex))
		UpdateInfoFromDiskHalf(di, nIndex);
}

/**
 * @brief Update file information from disk for DIFFITEM.
 * This function updates DIFFITEM's file information from actual file in
 * the disk. This updates info like date, size and attributes.
 * @param [in, out] di DIFFITEM to update.
 * @param [in] nIndex index to update
 * @return true if file exists
 */
bool CDiffContext::UpdateInfoFromDiskHalf(DIFFITEM &di, int nIndex)
{
	String filepath = paths::ConcatPath(paths::ConcatPath(m_paths[nIndex], di.diffFileInfo[nIndex].path), di.diffFileInfo[nIndex].filename);
	DiffFileInfo & dfi = di.diffFileInfo[nIndex];
	if (!dfi.Update(filepath))
		return false;
	UpdateVersion(di, nIndex);
	dfi.encoding = codepage_detect::Guess(filepath, m_iGuessEncodingType);
	return true;
}

/**
 * @brief Determine if file is one to have a version information.
 * This function determines if the given file has a version information
 * attached into it in resource. This is done by comparing file extension to
 * list of known filename extensions usually to have a version information.
 * @param [in] ext Extension to check.
 * @return true if extension has version info, false otherwise.
 */
static bool CheckFileForVersion(const String& ext)
{
	String lower_ext = strutils::makelower(ext);
	if (lower_ext == _T(".exe") || lower_ext == _T(".dll") || lower_ext == _T(".sys") ||
	    lower_ext == _T(".drv") || lower_ext == _T(".ocx") || lower_ext == _T(".cpl") ||
	    lower_ext == _T(".scr") || lower_ext == _T(".lang"))
	{
		return true;
	}
	return false;
}

/**
 * @brief Load file version from disk.
 * Update fileversion for given item and side from disk. Note that versions
 * are read from only some filetypes. See CheckFileForVersion() function
 * for list of files to check versions.
 * @param [in,out] di DIFFITEM to update.
 * @param [in] bLeft If true left-side file is updated, right-side otherwise.
 */
void CDiffContext::UpdateVersion(DIFFITEM &di, int nIndex) const
{
	DiffFileInfo & dfi = di.diffFileInfo[nIndex];
	if (!di.diffcode.exists(nIndex) || di.diffcode.isDirectory() || !CheckFileForVersion(paths::FindExtension(di.diffFileInfo[nIndex].filename)))
	{
		dfi.version.SetFileVersionNone();
		return;
	}
	
	const String spath = paths::ConcatPath(
		di.getFilepath(nIndex, GetNormalizedPath(nIndex)), di.diffFileInfo[nIndex].filename);
	
	// Get version info if it exists
	CVersionInfo ver(spath.c_str());
	unsigned verMS = 0;
	unsigned verLS = 0;
	if (ver.GetFixedFileVersion(verMS, verLS))
		dfi.version.SetFileVersion(verMS, verLS);
}

/**
 * @brief Create compare-method specific compare options class.
 * This function creates a compare options class that is specific for
 * main compare method. Compare options class is initialized from
 * given set of options.
 * @param [in] compareMethod Selected compare method.
 * @param [in] options Initial set of compare options.
 * @return true if creation succeeds.
 */
bool CDiffContext::CreateCompareOptions(int compareMethod, const DIFFOPTIONS & options)
{
	m_pContentCompareOptions.reset();
	m_pQuickCompareOptions.reset();
	m_pOptions.reset(new DIFFOPTIONS);
	*m_pOptions.get() = options;

	m_nCompMethod = compareMethod;
	if (GetCompareOptions(m_nCompMethod) == nullptr)
	{
		// For Date and Date+Size compare `nullptr` is ok since they don't have actual
		// compare options.
		if (m_nCompMethod == CMP_DATE || m_nCompMethod == CMP_DATE_SIZE ||
			m_nCompMethod == CMP_SIZE || m_nCompMethod == CMP_EXISTENCE)
		{
			return true;
		}
		else
			return false;
	}
	return true;
}

/**
 * @brief Get compare-type specific compare options.
 * This function returns per-compare method options. The compare options
 * returned are converted from general options to match options for specific
 * comapare type. Not all compare options in general set are available for
 * some other compare type. And some options can have different values.
 * @param [in] compareMethod Compare method used.
 * @return Compare options class.
 */
CompareOptions * CDiffContext::GetCompareOptions(int compareMethod)
{
	FastMutex::ScopedLock lock(m_mutex);
	CompareOptions *pCompareOptions = nullptr;

	// Otherwise we have to create new options
	switch (compareMethod)
	{
	case CMP_CONTENT:
		if (m_pContentCompareOptions != nullptr)
			return m_pContentCompareOptions.get();
		m_pContentCompareOptions.reset(pCompareOptions = new DiffutilsOptions());
		break;

	case CMP_QUICK_CONTENT:
		if (m_pQuickCompareOptions != nullptr)
			return m_pQuickCompareOptions.get();
		m_pQuickCompareOptions.reset(pCompareOptions = new QuickCompareOptions());
		break;
	}


	if (pCompareOptions != nullptr)
		pCompareOptions->SetFromDiffOptions(*m_pOptions);

	return pCompareOptions;
}

/** @brief Forward call to retrieve plugin info (winds up in DirDoc) */
void CDiffContext::FetchPluginInfos(const String& filteredFilenames,
		PackingInfo ** infoUnpacker, PrediffingInfo ** infoPrediffer)
{
	if (!m_piPluginInfos)
		return;
	m_piPluginInfos->FetchPluginInfos(filteredFilenames, infoUnpacker, infoPrediffer);
}

/**
 * @brief Check if user has requested aborting the compare.
 * @return true if user has requested abort, false otherwise.
 */
bool CDiffContext::ShouldAbort() const
{
	return m_piAbortable!=nullptr && m_piAbortable->ShouldAbort();
}

/**
 * @brief Get actual compared paths from DIFFITEM.
 * @param [in] pCtx Pointer to compare context.
 * @param [in] di DiffItem from which the paths are created.
 * @param [out] left Gets the left compare path.
 * @param [out] right Gets the right compare path.
 * @note If item is unique, same path is returned for both.
 */
void CDiffContext::GetComparePaths(const DIFFITEM &di, PathContext & tFiles) const
{
	int nDirs = GetCompareDirs();

	tFiles.SetSize(nDirs);

	for (int nIndex = 0; nIndex < nDirs; nIndex++)
	{
		if (di.diffcode.exists(nIndex))
		{
			tFiles.SetPath(nIndex,
				paths::ConcatPath(GetPath(nIndex), di.diffFileInfo[nIndex].GetFile()), false);
		}
		else
		{
			tFiles.SetPath(nIndex, paths::NATIVE_NULL_DEVICE_NAME, false);
		}
	}
}

String CDiffContext::GetFilteredFilenames(const DIFFITEM& di) const
{
	PathContext paths;
	GetComparePaths(di, paths);
	return GetFilteredFilenames(paths);
}

void CDiffContext::CreateDuplicateValueMap()
{
	if (!m_pPropertySystem)
		return;
	const int nDirs = GetCompareDirs();
	m_duplicateValues.clear();
	m_duplicateValues.resize(m_pPropertySystem->GetCanonicalNames().size());
	DIFFITEM *pos = GetFirstDiffPosition();
	std::vector<int> currentGroupId(m_duplicateValues.size());
	while (pos != nullptr)
	{
		const DIFFITEM& di = GetNextDiffPosition(pos);
		for (int pane = 0; pane < nDirs; ++pane)
		{
			const PropertyValues* pValues = di.diffFileInfo[pane].m_pAdditionalProperties.get();
			if (pValues)
			{
				for (size_t j = 0; j < pValues->GetSize(); ++j)
				{
					if (pValues->IsHashValue(j) )
					{
						std::vector<uint8_t> value = pValues->GetHashValue(j);
						if (!value.empty())
						{
							auto it = m_duplicateValues[j].find(value);
							if (it == m_duplicateValues[j].end())
							{
								DuplicateInfo info{};
								++info.count[pane];
								info.nonpaired = !di.diffcode.existAll();
								m_duplicateValues[j].insert_or_assign(value, info);
							}
							else
							{
								if (it->second.groupid == 0)
								{
									int count = 0;
									for (int k = 0; k < nDirs; ++k)
										count += it->second.count[k];
									if (count > 0)
									{
										++currentGroupId[j];
										it->second.groupid = currentGroupId[j];
									}
								}
								++it->second.count[pane];
								if (!it->second.nonpaired && !di.diffcode.existAll())
									it->second.nonpaired = true;
							}
						}
					}
				}
			}
		}
	}
}
