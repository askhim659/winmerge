/**
 *  @file DiffContext.h
 *
 *  @brief Declarations of CDiffContext and diff structures
 */
#pragma once

#define POCO_NO_UNWINDOWS 1
#include <Poco/Mutex.h>
#include <cstdint>
#include <functional>
#include <memory>
#include <utility>
#include <vector>
#include "PathContext.h"
#include "DiffItemList.h"
#include "FilterList.h"
#include "SubstitutionList.h"
#include "PropertySystem.h"
#include "Merge20/Merge20FileStates.h"
#include "Merge20/Merge20Undo.h"

class PackingInfo;
class PrediffingInfo;
class IDiffFilter;
class CompareStats;
class IAbortable;
class CDiffWrapper;
class CompareOptions;
class RenameMoveDetection;
struct FilterExpression;
struct DIFFOPTIONS;

/** Interface to a provider of plugin info */
class IPluginInfos
{
public:
	virtual void FetchPluginInfos(const String& filteredFilenames, 
                                      PackingInfo ** infoUnpacker, 
                                      PrediffingInfo ** infoPrediffer) = 0;
};

/** Information on the number of duplicate hash values */
struct DuplicateInfo
{
	int groupid;
	int count[3];
	bool nonpaired;
};

/**
 * The folder compare context.
 * This class holds data of the current folder compare. There are paths
 * to compare, filters used, compare options etc. And compare results list
 * is also contained in this class. Many compare classes and functions have
 * a pointer to instance of this class. 
 *
 * @note If you add new member variables, remember to copy values in
 * CDiffContext::CDiffContext(..,CDiffContext) constructor!
 */
class CDiffContext : public DiffItemList
{
public:
	/** @brief Special values for difference counts. */
	enum
	{
		DIFFS_UNKNOWN = -1, /**< Difference count unknown (generally). */
		DIFFS_UNKNOWN_QUICKCOMPARE = -9, /**< Unknown because of quick-compare method. */
	};

	CDiffContext(const PathContext & paths, int compareMethod);
	~CDiffContext();

	void UpdateVersion(DIFFITEM &di, int nIndex) const;

	/**
	 * Get the main compare method used in this compare.
	 * @return Compare method used.
	 */
	int GetCompareMethod(void) const { return m_nCompMethod; }

	//@{
	/**
	 * @name Path accessor functions.
	 *
	 * These functions return left/right path associated to DiffContext.
	 * There is no setter fuctions and path can be set only via constructor.
	 * Normalized paths are preferred to use - short paths are expanded
	 * and trailing slashes removed (except from root path).
	 */
	/**
	 * Get left-side compare path.
	 * @return full path in left-side.
	 */
	String GetLeftPath() const { return m_paths.GetLeft(false); }
	String GetMiddlePath() const { return m_paths.GetMiddle(false); }
	/**
	 * Get right-side compare path.
	 * @return full path in right-side.
	 */
	String GetRightPath() const { return m_paths.GetRight(false); }
	String GetPath(int nIndex) const { return m_paths.GetPath(nIndex, false); }
	/**
	 * Get left-side compare path in normalized form.
	 * @return full path in left-side.
	 */
	String GetNormalizedLeft() const { return m_paths.GetLeft(); }
	String GetNormalizedMiddle() const { return m_paths.GetMiddle(); }
	/**
	 * Get right-side compare path in normalized form.
	 * @return full path in left-side.
	 */
	String GetNormalizedRight() const { return m_paths.GetRight(); }
	String GetNormalizedPath(int nIndex) const { return m_paths.GetPath(nIndex, true); }
	PathContext GetNormalizedPaths() const
	{
		PathContext paths;
		for (int nIndex = 0; nIndex < m_paths.GetSize(); nIndex++)
			paths.SetPath(nIndex, m_paths.GetPath(nIndex, true));
		return paths;
	}
	//@}

	// change an existing difference
	bool UpdateInfoFromDiskHalf(DIFFITEM &di, int nIndex);
	void UpdateStatusFromDisk(DIFFITEM *diffpos, int nIndex);

	bool CreateCompareOptions(int compareMethod, const DIFFOPTIONS & options);
	CompareOptions * GetCompareOptions(int compareMethod);

	// retrieve or manufacture plugin info for specified file comparison
	void FetchPluginInfos(const String& filteredFilenames,
		PackingInfo ** infoUnpacker, PrediffingInfo ** infoPrediffer);

	//@{
	/**
	 * @name Compare aborting interface.
	 * These functions handle compare aborting using IAbortable interface.
	 */
	bool ShouldAbort() const;

	/**
	 * Set pointer to IAbortable interface.
	 * This function sets pointer to interface used to abort the compare when
	 * user wants to.
	 * @param [in] piAbortable Pointer to interface.
	 */
	void SetAbortable(IAbortable * piAbortable) { m_piAbortable = piAbortable; }

	/**
	 * Returns a pointer to current IAbortable interface.
	 * This function returns a pointer to interface used to abort the compare.
	 * @return Pointer to current IAbortable interface.
	 */
	const IAbortable * GetAbortable() const { return m_piAbortable; }
	//@}

	int GetCompareDirs() const { return m_paths.GetSize(); }

	/**
	 * @name Merge20 per-file work state (S1).
	 * The review state (and later the output checkbox, action category,
	 * risk, summary and memo) lives in a sidecar map keyed by relative
	 * path, not in DIFFITEM (DiffItem.h forbids GUI state there). The map
	 * lives here, in CDiffContext, rather than in CDirDoc as design
	 * section 2.2 first sketched it: column getters only receive a
	 * `const CDiffContext *` plus a DIFFITEM, and CDiffContext has no
	 * back-pointer to CDirDoc, so a CDirDoc member would be unreachable
	 * from the "Review State" column. CDirDoc owns the single CDiffContext
	 * (m_pCtxt, reused across rescans), so the lifetime is the same.
	 * CDirDoc exposes the same accessors for the key handling in S2.
	 */
	/** @brief Review state of one file (TODO when it has no entry yet). */
	ReviewState GetMerge20ReviewState(const String& relPath) const;
	/** @brief Set the review state of one file. */
	void SetMerge20ReviewState(const String& relPath, ReviewState state);
	/**
	 * @brief Set the review state of one item.
	 * Unlike the path-based overload above, this one also records the
	 * initial output flag (see GetMerge20IncludeInOutput) when the file
	 * gets its first entry, so the stored flag never falls back to the
	 * struct default (true) for a NEW_ONLY or identical file.
	 */
	void SetMerge20ReviewState(const DIFFITEM& di, ReviewState state);
	/**
	 * @brief Output checkbox flag of one file: the stored flag when the
	 * file has an entry, otherwise the initial value from its existence
	 * category (design section 3.2: MODIFIED / OLD_ONLY start ON,
	 * NEW_ONLY / IDENTICAL start OFF).
	 */
	bool GetMerge20IncludeInOutput(const DIFFITEM& di) const;
	/** @brief Set the output checkbox flag of one file. */
	void SetMerge20IncludeInOutput(const DIFFITEM& di, bool include, bool bRecordUndo = true);
	/** @brief Set the output checkbox flag of one file, by relative path (B10 undo application: no DIFFITEM needed, never recorded). */
	void SetMerge20IncludeInOutput(const String& relPath, bool include);
	/**
	 * @brief Set the review state of one file and apply the output-flag
	 * linkage (spec section 4(b), HTML setRev/cycRev): DONE turns the
	 * output flag back ON except for NEW_ONLY files (2-way right-only),
	 * HOLD and KEEP turn it OFF, TODO and SPECIAL leave it unchanged.
	 */
	void ApplyMerge20ReviewState(const DIFFITEM& di, ReviewState state, bool bRecordUndo = true);
	/**
	 * @brief Store the S4 classification of one file (action category,
	 * risk, counts, summary, encodings) in the sidecar map, keeping
	 * the stored review state, output flag and memo. Called by CDirDoc
	 * when a merge doc reports a freshly computed classification.
	 */
	void SetMerge20Classification(const String& relPath, const Merge20FileState& state);
	/**
	 * @brief Merge20 (B6): mark one file's impact search as running
	 * (the folder list shows an ellipsis in the Impact column).
	 * No-op when the file already has a finished result.
	 */
	void SetMerge20FolderImpactStarted(const String& relPath);
	/**
	 * @brief Merge20 (B6): store one file's finished impact
	 * aggregation (hit count, distinct files, limit flag) and
	 * clear the computing mark.
	 */
	void SetMerge20FolderImpactResult(const String& relPath, int hitCount, int filesAffected, bool limitReached);
	/** @brief Audit memo of one file (S8). */
	String GetMerge20Memo(const String& relPath) const;
	/** @brief Set the audit memo of one file (S8). */
	void SetMerge20Memo(const String& relPath, const String& memo);
	/** @brief Store the per-diff judgments of one file (S8). */
	void SetMerge20DiffJudgments(const String& relPath, const std::vector<Merge20DiffJudgment>& judgments);
	/** @brief Store the split diff groups of one file (D5). */
	void SetMerge20SplitGroups(const String& relPath, const std::vector<Merge20SplitGroup>& groups);
	/**
	 * @brief Restore a whole saved per-file state (S8): review state,
	 * output flag, classification, memo and diff judgments. Used by
	 * the session restore; unlike SetMerge20Classification it does not
	 * keep the current review state, output flag or memo.
	 */
	void SetMerge20SessionState(const String& relPath, const Merge20FileState& state);
	/**
	 * @brief Reset a file whose contents changed since the session was
	 * saved (S8, spec section 6.1): review back to TODO, output flag
	 * back to its initial value, classification and diff judgments
	 * cleared. The audit memo is kept.
	 */
	void ResetMerge20ChangedFile(const DIFFITEM& di);
	/** @brief Direct access to the sidecar map (for S2 and later slices). */
	Merge20FileStates& GetMerge20FileStates() { return m_merge20FileStates; }
	/** @brief Direct access to the sidecar map (const version). */
	const Merge20FileStates& GetMerge20FileStates() const { return m_merge20FileStates; }
	/**
	 * @brief Judgment undo / redo stack of this folder compare (B10).
	 * One stack per folder compare: the folder list and every file
	 * compare of this compare share it, so an operation done in one
	 * place can be undone from the other. A standalone file compare
	 * has no folder context, so its judgments are not recorded.
	 * The stack stores values only (see Merge20Undo.h); applying an
	 * entry is CDirDoc::Merge20Undo / Merge20Redo.
	 */
	Merge20UndoStack& GetMerge20UndoStack() { return m_merge20UndoStack; }
	/** @brief Const view of the judgment undo / redo stack. */
	const Merge20UndoStack& GetMerge20UndoStack() const { return m_merge20UndoStack; }
	/** @brief Record one judgment operation for undo (no-op entries are ignored by the stack). */
	void Merge20RecordUndo(const Merge20UndoEntry& entry) { m_merge20UndoStack.Push(entry); }
	/** @brief Drop the undo / redo history (session restore: the restored states make every entry stale). */
	void Merge20ClearUndoHistory() { m_merge20UndoStack.Clear(); }

	/**
	 * @brief Frame notification for per-file state changes (Panel P0,
	 * design section 12.5). The frame registers a callback that posts
	 * MSG_MERGE20_FILELIST_REFRESH to itself, so the file-list panel
	 * refreshes without polling. The callback is a std::function
	 * (not an HWND) because this header must stay MFC-free (pch.h
	 * group: StdAfx.h, and the MSG_ constants with it, are not
	 * visible here). Only the last registered frame is notified:
	 * the context is shared by every file compare opened from the
	 * same folder compare.
	 */
	using Merge20FileListNotifyCallback = std::function<void()>;
	void SetMerge20FileListNotifyCallback(Merge20FileListNotifyCallback callback) { m_merge20FileListNotify = std::move(callback); }
	// Merge20 (Panel P1, design section 12.5): register one more
	// frame for the notification, keyed by its window handle (as an
	// integer: this header must stay MFC-free, so HWND cannot be
	// named here). Every registered frame is notified, so the
	// P0 "last registered frame wins" limit is gone. Registering
	// twice with the same key replaces that frame's callback.
	// Entries of closed frames are removed by
	// RemoveMerge20FileListNotifyCallback (Panel P3); until then
	// their callback only posts to a destroyed HWND, which is a
	// harmless no-op.
	void AddMerge20FileListNotifyCallback(std::uintptr_t key, Merge20FileListNotifyCallback callback);
	// Merge20 (Panel P3, design section 12.5): unregister one
	// frame's notification. P1 left entries of closed frames in
	// the list (the post to a dead HWND was a harmless no-op, but
	// the list grew with every file compare opened from the same
	// folder compare). The frame calls this from DestroyWindow
	// with the same key it registered with; removing an unknown
	// key is a no-op.
	void RemoveMerge20FileListNotifyCallback(std::uintptr_t key);
	// Merge20 (Panel P1, design section 12.5): suspend the
	// notification while a bulk update runs (session restore,
	// bulk classify), so a 1000-file run posts one refresh instead
	// of one per file. Nested suspends nest; Resume notifies once
	// when the outermost suspend ends and a change happened while
	// suspended. Both are const: Notify is const, and the counters
	// are mutable bookkeeping, not compare state.
	void SuspendMerge20FileListNotify() const;
	void ResumeMerge20FileListNotify() const;
	void NotifyMerge20FileListChanged() const;

	void Swap(int idx1, int idx2)
	{
		String tmp;
		tmp = m_paths.GetPath(idx1);
		m_paths.SetPath(idx1, m_paths.GetPath(idx2));
		m_paths.SetPath(idx2, tmp);
		DiffItemList::Swap(idx1, idx2);
	}

	const DIFFOPTIONS *GetOptions() const { return m_pOptions.get(); }

	void GetComparePaths(const DIFFITEM& di, PathContext& tFiles) const;
	String GetFilteredFilenames(const DIFFITEM& di) const;
	static String GetFilteredFilenames(const PathContext& paths) { return strutils::join(paths.begin(), paths.end(), _T("|")); }
	void CreateDuplicateValueMap();

	IDiffFilter * m_piFilterGlobal; /**< Interface for file filtering. */
	IDiffFilter * m_pImgfileFilter; /**< Interface for image file filtering */
	IPluginInfos * m_piPluginInfos;
	int m_iGuessEncodingType;

	bool m_bIgnoreSmallTimeDiff; /**< Ignore small timedifferences when comparing by date */
	CompareStats *m_pCompareStats; /**< Pointer to compare statistics */

	/**
	 * Optimize compare by stopping after first difference.
	 * In some compare methods (currently quick compare) we can stop the
	 * compare right after finding the first difference. This speeds up the
	 * compare, but also causes compare statistics to be inaccurate.
	 */
	bool m_bStopAfterFirstDiff;

	/**
	 * Threshold size for switching to quick compare.
	 * When diffutils compare is selected, files bigger (in bytes) than this
	 * value are compared using Quick compare. This is because diffutils simply
	 * cannot compare large files. And large files are usually binary files.
	 */
	int m_nQuickCompareLimit;

	int m_nBinaryCompareLimit;

	/**
	 * Walk into unique folders and add contents.
	 * This enables/disables walking into unique folders. If we don't walk into
	 * unique folders, they are shown as such in folder compare results. If we
	 * walk into unique folders, we'll show all files in the unique folder and
	 * in possible subfolders.
	 *
	 * This value is true by default.
	 */
	bool m_bWalkUniques;
	bool m_bIgnoreReparsePoints;
	bool m_bIgnoreCodepage;
	bool m_bEnableImageCompare;
	double m_dColorDistanceThreshold;
	bool m_bPreferWICDecoder;

	bool m_bRecursive; /**< Do we include subfolders to compare? */
	bool m_bPluginsEnabled; /**< Are plugins enabled? */
	std::shared_ptr<FilterList> m_pFilterList; /**< Filter list for line filters */
	std::shared_ptr<SubstitutionList> m_pSubstitutionList; /// list for Substitution Filters
	std::unique_ptr<PropertySystem> m_pPropertySystem; /**< pointer to Property System */
	std::vector<std::map<std::vector<uint8_t>, DuplicateInfo>> m_duplicateValues; /**< Number of duplicate hash values */
	std::vector<String> m_vCurrentlyHiddenItems; /**< The list of currently hidden items */
	Merge20FileStates m_merge20FileStates; /**< Merge20 per-file work state (review state etc.), keyed by relative path; see GetMerge20ReviewState(). */
	Merge20UndoStack m_merge20UndoStack; /**< Merge20 judgment undo / redo history (B10), one stack per folder compare. */
	Merge20FileListNotifyCallback m_merge20FileListNotify; /**< Panel P0: frame refresh callback, empty when no panel is registered. */
	// Merge20 (Panel P1): one callback per open file-compare frame,
	// keyed by window handle (see AddMerge20FileListNotifyCallback).
	// Entries of closed frames stay here; their callback only posts
	// to a destroyed HWND (harmless no-op), so no unregister is needed.
	std::vector<std::pair<std::uintptr_t, Merge20FileListNotifyCallback>> m_merge20FileListNotifyExtra;
	mutable int m_nMerge20FileListNotifySuspend = 0; /**< Panel P1: bulk-update suspend depth (0 = notifications fire). */
	mutable bool m_bMerge20FileListNotifyPending = false; /**< Panel P1: a change happened while notifications were suspended. */
	std::unique_ptr<FilterExpression> m_pAdditionalCompareExpression; /** Additional compare condition applied in folder comparison */
	std::unique_ptr<RenameMoveDetection> m_pRenameMoveDetection; /** Move detection object */

private:
	/**
	 * The main compare method used.
	 * This is the main compare method set when compare is started. There
	 * can be temporary switches to other method (e.g. for large file) but
	 * this main method must be set back for next file.
	 */
	int m_nCompMethod;

	std::unique_ptr<DIFFOPTIONS> m_pOptions; /**< Generalized compare options. */
	std::unique_ptr<CompareOptions> m_pContentCompareOptions; /**< Per compare method compare options. */
	std::unique_ptr<CompareOptions> m_pQuickCompareOptions;   /**< Per compare method compare options. */
	PathContext m_paths; /**< (root) paths for this context */
	IAbortable *m_piAbortable; /**< Interface for aborting the compare. */
	Poco::FastMutex m_mutex;
};
