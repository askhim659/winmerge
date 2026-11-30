/////////////////////////////////////////////////////////////////////////////
//    WinMerge:  an interactive diff/merge utility
//    Copyright (C) 1997  Dean P. Grimm
//    SPDX-License-Identifier: GPL-2.0-or-later
/////////////////////////////////////////////////////////////////////////////
/**
 *  @file DirView.h
 *
 *  @brief Declaration of class CDirView
 */
#pragma once

/////////////////////////////////////////////////////////////////////////////
// CDirView view
#include <afxcview.h>
#include <memory>
#include <mutex>
#include <optional>
#include <unordered_map>
#include "OptionsDirColors.h"
#include "SortHeaderCtrl.h"
#include "UnicodeString.h"
#include "DirItemIterator.h"
#include "DirActions.h"
#include "IListCtrlImpl.h"
#include "FileOpenFlags.h"
#include "7zCommon.h"
#include "Merge20/Merge20GrepDlg.h"
#include "Merge20/Merge20Impact.h"
#include "Merge20/Merge20BulkClassifyDlg.h"
#include "Merge20/Merge20FolderImpactSearch.h"

class FileActionScript;

typedef enum { eMain, eContext } eMenuType;
typedef enum { DO_NOT_EXPAND, EXPAND_ALL, EXPAND_DIFFERENT, EXPAND_IDENTICAL } eExpandSubfoldersType;

class CDirDoc;
class CDirFrame;
struct Merge20SessionDisplay;

class PackingInfo;
class PathContext;
class DirCompProgressBar;
class CompareStats;
struct DirColInfo;
class CLoadSaveCodepageDlg;
class CShellContextMenu;
class CDiffContext;
class DirViewColItems;
class DirItemEnumerator;
struct IListCtrl;
class CFileFilterHelperMenu;

/**
 * @brief Flags controlling CDirView::OnCtxtDirZip() / CreateZipItems() behavior.
 *        (Moved out of the Merge7z adapter class, since that class no longer
 *        knows anything about WinMerge's directory-compare domain.)
 */
namespace DirViewZipFlags
{
	enum
	{
		Left = 0x0000,
		Right = 0x0001,
		Middle = 0x0002,
		Original = 0x0004,
		Altered = 0x0008,
		DiffsOnly = 0x0020,
	};
}

/**
 * @brief Position value for special items (..) in directory compare view.
 */
const uintptr_t SPECIAL_ITEM_POS = (uintptr_t)(reinterpret_cast<DIFFITEM *>( - 1L));

/** Default column width in directory compare */
constexpr int DefColumnWidth = 111;

/**
 * @brief Directory compare results view.
 *
 * Directory compare view is list-view based, so it shows one result (for
 * folder or file, commonly called as 'item') in one line. User can select
 * visible columns, re-order columns, sort by column etc.
 *
 * Actual data is stored in CDiffContext in CDirDoc. Dircompare items and
 * CDiffContext items are linked by storing POSITION of CDiffContext item
 * as CDirView listitem key.
 */
class CDirView : public CListView, public IMerge20FolderImpactSink
{
	friend struct FileCmpReport;
protected:
	CDirView();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CDirView)

// Attributes
public:
	CDirDoc* GetDocument(); // non-debug version is inline
	// const version, for const methods to be able to call
	const CDirDoc * GetDocument() const { return const_cast<CDirView *>(this)->GetDocument(); }
	const CDiffContext& GetDiffContext() const;
	CDiffContext& GetDiffContext();
	const DirViewColItems* GetDirViewColItems() const { return m_pColItems.get(); };

// Operations
public:
	CDirFrame * GetParentFrame();

	void StartCompare(CompareStats *pCompareStats);
	void Redisplay();
	int RedisplayChildren(DIFFITEM *diffpos, int level, UINT &index, int &alldiffs);
	DirViewUIState* SaveUIState();
	void RestoreUIState(const DirViewUIState* pUIState);
	void UpdateResources();
	void LoadColumnHeaderItems();
	DIFFITEM *GetItemKey(int idx) const;
	int GetItemIndex(DIFFITEM *key);
	bool IsDiffItemSpecial(const DIFFITEM* diffpos) const { return diffpos == reinterpret_cast<DIFFITEM*>(SPECIAL_ITEM_POS); };
	// for populating list
	void DeleteItem(int sel, bool removeDIFFITEM = false);
	void DeleteAllDisplayItems();
	void SetFont(const LOGFONT & lf);

	void SortColumnsAppropriately();

	UINT GetSelectedCount() const;
	int GetFirstSelectedInd();
	void AddParentFolderItem(bool bEnable);
	void RefreshOptions();

	bool HasNextDiff();
	bool HasPrevDiff();
	void MoveToNextDiff();
	void MoveToPrevDiff();
	void OpenNextDiff();
	void OpenPrevDiff();
	void OpenFirstFile();
	void OpenLastFile();
	void OpenNextFile();
	void OpenPrevFile();
	bool IsFirstFile();
	bool IsLastFile();
	// Merge20 (Phase 4 D3): position of one file in the displayed list,
	// for the dedicated bar's file name + (n/m) display (see
	// IDirDoc::GetMerge20FilePosition). False when the item is not a
	// displayed file row.
	bool Merge20GetFilePosition(const DIFFITEM& di, int& nPos, int& nTotal, bool bTodoOnly) const;
	// Merge20 (Panel P3, design section 12.7): open one folder item
	// in a file compare (P-R7). The panel's row click goes through
	// CDirDoc::Merge20MoveToFile, which opens the target first and
	// only then closes the current file compare (P5c); this is the
	// selection step, mirroring Merge20OpenFileAtLine (Grep jump).
	// Returns false when the item is hidden by the current filter
	// (the message box is shown); true once the selection was
	// opened, which does not yet prove the file load succeeded.
	bool Merge20OpenFile(const DIFFITEM& di);
	// Merge20 (best-workflow B12): same as Merge20OpenFile, but
	// silent: false when the item is hidden by the current filter,
	// with no message box. The session resume uses it so a target
	// that cannot be opened falls back to the folder list alone.
	bool Merge20OpenFileQuiet(const DIFFITEM& di);
	// Merge20 (Phase 4 D7): Grep file list for the dialog, and the
	// jump from a Grep hit to its file and diff.
	std::vector<Merge20GrepFile> Merge20BuildGrepFiles();
	// Merge20 (best-workflow B6, gap analysis section 4.2 B6):
	// folder-level impact aggregation. Start a background run over
	// every classified file with S4 symbols that still needs its
	// impact computed (the safety net after a bulk classification:
	// each classified file already queues itself through
	// Merge20QueueFolderImpactFile when its classification lands).
	// A running run is left alone (its queue already holds the
	// files). 2-way folder compares only.
	void Merge20StartFolderImpact();
	// Merge20 (best-workflow B6): queue one file's aggregation
	// (called by CDirDoc::SetMerge20Classification when a file is
	// classified, in the Rescan path and in the bulk drain alike).
	// Starts a run when none is active, appends to the running
	// one otherwise; a no-op for files with no symbols, files
	// that already have a result, files already queued, and
	// 3-way compares.
	void Merge20QueueFolderImpactFile(const String& relPath);
	// Merge20 (best-workflow B6): IMerge20FolderImpactSink. All
	// three run on the aggregator worker thread: they only append
	// to the pending queue and post WM_MERGE20_FOLDER_IMPACT, and
	// the view applies the queue on the UI thread (see
	// OnMerge20FolderImpact).
	void OnMerge20FolderImpactFileStarted(const String& relPath) override;
	void OnMerge20FolderImpactFileDone(const String& relPath, const Merge20FolderImpactSummary& summary) override;
	void OnMerge20FolderImpactFinished(int filesDone, int totalHits, long long elapsedMs) override;
	// Merge20 (Phase 4 D10): bulk classification file list for the dialog.
	std::vector<Merge20BulkClassifyFile> Merge20BuildBulkClassifyFiles();
	void Merge20OpenFileAtLine(const Merge20GrepHit& hit);
	// Merge20 (best-workflow B5): same jump from an impact-list
	// hit (the symbol is not needed: the diff index is resolved
	// at click time from the opened compare document, like a
	// Grep hit).
	void Merge20OpenFileAtLine(const Merge20ImpactHit& hit);

	void SetActivePane(int pane);

// Implementation types
private:

// Implementation in DirActions.cpp
private:
	void GetItemFileNames(int sel, String& strLeft, String& strRight) const;
	void GetItemFileNames(int sel, PathContext * paths) const;
	void FormatEncodingDialogDisplays(CLoadSaveCodepageDlg * dlg);
	DirActions MakeDirActions(DirActions::method_type func) const;
	DirActions MakeDirActions(DirActions::method_type2 func) const;
	Counts Count(DirActions::method_type2 func) const;
	void DoDirAction(DirActions::method_type func, const String& status_message);
	void DoDirActionTo(SIDE_TYPE stype, DirActions::method_type func, const String& status_message);
	void DoOpen(SIDE_TYPE stype);
	void DoOpenWith(SIDE_TYPE stype);
	void DoOpenWithEditor(SIDE_TYPE stype);
	void DoOpenParentFolder(SIDE_TYPE stype);
	bool AreItemsComparable(SELECTIONTYPE selectionType, bool openableForDir = true);
	bool AreItemsComparableIndivisually(UINT nID, bool openableForDir);
	void DoUpdateOpen(SELECTIONTYPE selectionType, CCmdUI* pCmdUI, bool openableForDir = true);
	void ConfirmAndPerformActions(FileActionScript & actions);
	void PerformActionList(FileActionScript & actions);
	void UpdateAfterFileScript(FileActionScript & actionList);
	void DoFileEncodingDialog();

// End DirActions.cpp
	void ReflectGetdispinfo(NMLVDISPINFO *);
	bool HasShowableDescendant(DIFFITEM *parent);

// Implementation in DirViewColHandler.cpp
public:
	void UpdateColumnNames();
	void SetColAlignments();
	// class CompareState is used to pass parameters to the PFNLVCOMPARE callback function.
	class CompareState
	{
	private:
		const DirViewColItems *const pColItems;
		const CDiffContext *const pCtxt;
		const int sortCol;
		const bool bSortAscending;
		const bool bTreeMode;
	public:
		CompareState(const CDiffContext *pCtxt, const DirViewColItems *pColItems, int sortCol, bool bSortAscending, bool bTreeMode);
		static int CALLBACK CompareFunc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);
	} friend;
	void UpdateDiffItemStatus(UINT nIdx);
	// Merge20 (Panel P3): the folder status-bar count is written by
	// CDirDoc::Merge20UpdateDirViewItem / Merge20UpdateDirViewStatus
	// after panel-initiated state changes (P-R8), so the count
	// follows panel changes at once (the P2 known limitation).
	// Public like UpdateDiffItemStatus above. UI U1 makes the text
	// itself public too (GetMerge20StatusCountText, below): the brand
	// header shows the same count on its right end.
	void UpdateMerge20StatusCount();
	String GetMerge20StatusCountText();
	// Merge20 (UI U2): the per-state count itself, so the main frame
	// can show the same unreviewed (TODO) count in the title bar.
	// Public like GetMerge20StatusCountText above (U1 did the same
	// for the text); the implementation is unchanged.
	void Merge20CountDisplayedByReviewState(int counts[5]);
private:
	void InitiateSort();
	void NameColumn(const DirColInfo *col, int subitem);
	void AddNewItem(int i, DIFFITEM *diffpos, int iImage, int iIndent);
// End DirViewCols.cpp

private:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDirView)
public:
	virtual void OnInitialUpdate();
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	virtual BOOL OnChildNotify(UINT, WPARAM, LPARAM, LRESULT*);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CDirView();
	int GetFocusedItem();
	int GetFirstDifferentItem();
	int GetLastDifferentItem();
	int AddSpecialItems();
	std::vector<String>	GetCurrentColRegKeys();
	void OpenSpecialItems(CDirDoc *pDoc, DIFFITEM *pos1, DIFFITEM *pos2, DIFFITEM *pos3);

// Implementation data
protected:
	CSortHeaderCtrl m_ctlSortHeader;
	CImageList m_imageList;
	CImageList m_imageState;
	CListCtrl* m_pList;
	std::unique_ptr<IListCtrl> m_pIList;
	int m_nEscCloses; /**< Cached value for option for ESC closing window */
	eExpandSubfoldersType m_nExpandSubdirs;
	CFont m_font; /**< User-selected font */
	bool m_bTreeMode; /**< `true` if tree mode is on*/
	DirViewFilterSettings m_dirfilter;
	clock_t m_elapsed; /**< Elapsed time of the compare */
	bool m_bUserCancelEdit; /**< `true` if the user cancels rename */
	String m_lastCopyFolder; /**< Last Copy To -target folder. */

	std::vector<ListViewOwnerDataItem> m_listViewItems;
	std::optional<int> m_firstDiffItem;
	std::optional<int> m_lastDiffItem;
	DIRCOLORSETTINGS m_cachedColors; /**< Cached color settings */
	std::unordered_map<DIFFITEM*, bool> m_hasShowableDescendantCache;
	bool m_bUseColors;

	std::unique_ptr<CShellContextMenu> m_pShellContextMenuLeft; /**< Shell context menu for group of left files */
	std::unique_ptr<CShellContextMenu> m_pShellContextMenuMiddle; /**< Shell context menu for group of middle files */
	std::unique_ptr<CShellContextMenu> m_pShellContextMenuRight; /**< Shell context menu for group of right files */
	std::unique_ptr<CShellContextMenu> m_pShellContextMenuBoth; /**< Shell context menu for group of both files */
	HMENU m_hCurrentMenu; /**< Current shell context menu (either left or right) */
	std::unique_ptr<DirViewTreeState> m_pSavedTreeState;
	std::unique_ptr<DirViewUIState> m_pSavedUIState;
	std::unique_ptr<DirViewColItems> m_pColItems;
	std::unique_ptr<CFileFilterHelperMenu> m_pFilterMenu;
	int m_nActivePane;
	CMerge20GrepDlg m_wndGrep; /**< Grep dialog (Merge20 Phase 4 D7): modeless, created on first use, hidden on close */
	CMerge20BulkClassifyDlg m_wndBulkClassify; /**< Bulk classification dialog (Merge20 Phase 4 D10): modeless, created on first use, hidden on close */
	// Merge20 (best-workflow B6): background folder-impact
	// aggregation (one B5 search per classified file, chained on
	// a worker thread). The view owns it (like the bulk dialog)
	// so the run outlives the dialog that triggered it, and
	// stops with the view.
	CMerge20FolderImpactSearch m_folderImpactSearch;
	// Merge20 (best-workflow B6): pending aggregation results
	// posted from the worker thread (see OnMerge20FolderImpact).
	// The sink appends under this mutex and posts
	// WM_MERGE20_FOLDER_IMPACT; the handler drains the queue on
	// the UI thread.
	std::mutex m_folderImpactMutex;
	std::vector<Merge20FolderImpactPendingItem> m_folderImpactPending;

	// Merge20 (Phase 4 D9): slim list state. The full (non-slim)
	// column orders/widths are remembered while slim is on, so
	// toggling back restores the user's layout exactly and the
	// slim orders/widths are never saved to the options.
	bool m_bMerge20Slim = false;
	String m_sMerge20FullColumnOrders;
	String m_sMerge20FullColumnWidths;
	CImageList m_merge20SlimImageList; /**< Taller rows for the wrapped review tag */

	// Generated message map functions
	afx_msg void OnColumnClick(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnContextMenu(CWnd*, CPoint point);
	//{{AFX_MSG(CDirView)
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnDirCopy(UINT id);
	afx_msg std::optional<bool> PromptCopyOnlyDiffItems();
	afx_msg std::optional<bool> PromptPatchOnlyDiffItems();
	template<SIDE_TYPE srctype, SIDE_TYPE dsttype>
	afx_msg void OnCtxtDirCopy();
	afx_msg void OnUpdateDirCopy(CCmdUI* pCmdUI);
	template<SIDE_TYPE srctype, SIDE_TYPE dsttype>
	afx_msg void OnUpdateCtxtDirCopy(CCmdUI* pCmdUI);
	template<SIDE_TYPE srctype, SIDE_TYPE dsttype>
	afx_msg void OnCtxtDirMove();
	template<SIDE_TYPE srctype, SIDE_TYPE dsttype>
	afx_msg void OnUpdateCtxtDirMove(CCmdUI* pCmdUI);
	template<SIDE_TYPE stype>
	afx_msg void OnCtxtDirDel();
	template<SIDE_TYPE stype>
	afx_msg void OnUpdateCtxtDirDel(CCmdUI* pCmdUI);
	afx_msg void OnCtxtDirDelBoth();
	afx_msg void OnUpdateCtxtDirDelBoth(CCmdUI* pCmdUI);
	template<SIDE_TYPE stype>
	afx_msg void OnCtxtDirOpen() { DoOpen(stype); }
	template<SIDE_TYPE stype>
	afx_msg void OnUpdateCtxtDirOpen(CCmdUI* pCmdUI);
	template<SIDE_TYPE stype>
	afx_msg void OnCtxtDirOpenWith() { DoOpenWith(stype); }
	template<SIDE_TYPE stype>
	afx_msg void OnUpdateCtxtDirOpenWith(CCmdUI* pCmdUI);
	template<SIDE_TYPE stype>
	afx_msg void OnCtxtDirOpenWithEditor() { DoOpenWithEditor(stype); }
	template<SIDE_TYPE stype>
	afx_msg void OnUpdateCtxtDirOpenWithEditor(CCmdUI* pCmdUI);
	template<SIDE_TYPE stype>
	afx_msg void OnCtxtDirOpenParentFolder() { DoOpenParentFolder(stype); }
	template<SIDE_TYPE stype>
	afx_msg void OnUpdateCtxtDirOpenParentFolder(CCmdUI* pCmdUI);
	template<SIDE_TYPE stype>
	afx_msg void OnCtxtDirCopyTo();
	template<SIDE_TYPE stype>
	afx_msg void OnUpdateCtxtDirCopyTo(CCmdUI* pCmdUI);
	afx_msg void OnUpdateCtxtDirCopyBothTo(CCmdUI* pCmdUI);
	afx_msg void OnUpdateCtxtDirCopyBothDiffsOnlyTo(CCmdUI* pCmdUI);
	template<SIDE_TYPE stype>
	afx_msg void OnUpdateCtxtDirCopy2(CCmdUI* pCmdUI);
	afx_msg void OnUpdateCtxtDirCopyBoth2(CCmdUI* pCmdUI);
	afx_msg void OnDestroy();
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnClick(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnFirstdiff();
	afx_msg void OnUpdateFirstdiff(CCmdUI* pCmdUI);
	afx_msg void OnLastdiff();
	afx_msg void OnUpdateLastdiff(CCmdUI* pCmdUI);
	afx_msg void OnNextdiff();
	afx_msg void OnUpdateNextdiff(CCmdUI* pCmdUI);
	afx_msg void OnPrevdiff();
	afx_msg void OnUpdatePrevdiff(CCmdUI* pCmdUI);
	afx_msg void OnCurdiff();
	afx_msg void OnUpdateCurdiff(CCmdUI* pCmdUI);
	afx_msg void OnUpdateSave(CCmdUI* pCmdUI);
	afx_msg LRESULT OnUpdateUIMessage(WPARAM wParam, LPARAM lParam);
	afx_msg void OnRefresh();
	afx_msg void OnUpdateRefresh(CCmdUI* pCmdUI);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg void OnSettingChange(UINT uFlags, LPCTSTR lpszSection);
	afx_msg void OnEditColumns();
	template<SIDE_TYPE stype>
	afx_msg void OnReadOnly();
	afx_msg void OnUpdateReadOnly(CCmdUI* pCmdUI, SIDE_TYPE stype);
	template<SIDE_TYPE stype>
	afx_msg void OnUpdateReadOnly(CCmdUI* pCmdUI) { OnUpdateReadOnly(pCmdUI, stype); }
	afx_msg void OnUpdateStatusLeftRO(CCmdUI* pCmdUI);
	afx_msg void OnUpdateStatusMiddleRO(CCmdUI* pCmdUI);
	afx_msg void OnUpdateStatusRightRO(CCmdUI* pCmdUI);
	afx_msg void OnCustomizeColumns();
	afx_msg void OnOpenWithUnpacker();
	afx_msg void OnUpdateCtxtOpenWithUnpacker(CCmdUI* pCmdUI);
	afx_msg void OnToolsGenerateReport();
	afx_msg LRESULT OnGenerateFileCmpReport(WPARAM wParam, LPARAM lParam);
	afx_msg void OnToolsGeneratePatch();
	afx_msg void OnCtxtDirZip(int flag);
	template<int flag>
	afx_msg void OnCtxtDirZip() { OnCtxtDirZip(flag); }
	afx_msg void OnCtxtDirShellContextMenu(UINT id) { ShowShellContextMenu(id); }
	afx_msg void OnSelectAll();
	afx_msg void OnUpdateSelectAll(CCmdUI* pCmdUI);
	afx_msg void OnPluginSettings(UINT nID);
	afx_msg void OnUpdatePluginMode(CCmdUI* pCmdUI);
	afx_msg void OnCopyPathnames(SIDE_TYPE side);
	template<SIDE_TYPE side>
	afx_msg void OnCopyPathnames() { OnCopyPathnames(side); }
	afx_msg void OnCopyBothPathnames();
	afx_msg void OnCopyFilenames();
	afx_msg void OnUpdateCopyFilenames(CCmdUI* pCmdUI);
	afx_msg void OnCopyToClipboard(SIDE_TYPE side);
	template<SIDE_TYPE side>
	afx_msg void OnCopyToClipboard() { OnCopyToClipboard(side); }
	afx_msg void OnCopyBothToClipboard();
	afx_msg void OnCopyAllDisplayedColumns();
	afx_msg void OnUpdateCopyAllDisplayedColumns(CCmdUI* pCmdUI);
	afx_msg void OnItemRename();
	afx_msg void OnUpdateItemRename(CCmdUI* pCmdUI);
	afx_msg void OnHideFilenames();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	template<SIDE_TYPE stype>
	afx_msg void OnCtxtDirMoveTo();
	template<SIDE_TYPE stype>
	afx_msg void OnUpdateCtxtDirMoveTo(CCmdUI* pCmdUI);
	afx_msg void OnUpdateHideFilenames(CCmdUI* pCmdUI);
	afx_msg void OnDelete();
	afx_msg void OnUpdateDelete(CCmdUI* pCmdUI);
	// Merge20 (S3): batch check dialog, per-directory check/uncheck
	afx_msg void OnMerge20BatchCheck();
	// Merge20 (S6): diff-list CSV export
	afx_msg void OnMerge20CsvExport();
	// Merge20 (B8): verification report export (standalone)
	afx_msg void OnMerge20VerifyReport();
	// Merge20 (B9): end-of-session summary dialog
	afx_msg void OnMerge20Summary();
	// Merge20 (Phase 3 L4): learning dialog
	afx_msg void OnMerge20Learn();
	// Merge20 (Phase 4 D7): Grep cross-file search dialog
	afx_msg void OnMerge20Grep();
	// Merge20 (Phase 4 D10): bulk classification dialog
	afx_msg void OnMerge20BulkClassify();
	// Merge20 (best-workflow B6): apply the pending folder-impact
	// results on the UI thread (WM_MERGE20_FOLDER_IMPACT).
	afx_msg LRESULT OnMerge20FolderImpact(WPARAM wParam, LPARAM lParam);
	// Merge20 (Phase 4 D8): master management dialog
	afx_msg void OnMerge20Master();
	// Merge20 (Wave 5 F2): FORM compare (view-only) launch
	afx_msg void OnMerge20FormCompare();
	// Merge20 (Phase 4 D9): slim list toggle
	afx_msg void OnMerge20Slim();
	// Merge20 (Phase 4 D11): review-state filter toggle (command range
	// ID_MERGE20_SHOW_REVIEW_TODO..ID_MERGE20_SHOW_REVIEW_KEEP)
	afx_msg void OnMerge20ShowReview(UINT nID);
	// Merge20 (S8): session save/restore, audit-memo editor
	afx_msg void OnMerge20SessionSave();
	afx_msg void OnMerge20SessionRestore();
	afx_msg void OnUpdateMerge20Session(CCmdUI* pCmdUI);
	afx_msg void OnMerge20MemoEdit();
	afx_msg void OnMerge20DirCheckAll();
	afx_msg void OnMerge20DirUncheckAll();
	// Merge20 (best-workflow B10): judgment undo / redo (folder compare context menu + Ctrl+Z / Ctrl+Shift+Z / Ctrl+Y).
	afx_msg void OnMerge20UndoJudgment();
	// Merge20 (best-workflow B11): audit-log viewer and CSV export (folder compare context menu).
	afx_msg void OnMerge20AuditView();
	afx_msg void OnMerge20AuditCsv();
	afx_msg void OnUpdateMerge20Audit(CCmdUI* pCmdUI);
	afx_msg void OnUpdateMerge20UndoJudgment(CCmdUI* pCmdUI);
	afx_msg void OnMerge20RedoJudgment();
	afx_msg void OnUpdateMerge20RedoJudgment(CCmdUI* pCmdUI);
	afx_msg void OnUpdateMerge20DirCheck(CCmdUI* pCmdUI);
	afx_msg void OnMarkedRescan();
	afx_msg void OnUpdateStatusNum(CCmdUI* pCmdUI);
	afx_msg void OnViewShowHiddenItems();
	afx_msg void OnUpdateViewShowHiddenItems(CCmdUI* pCmdUI);
	afx_msg void OnViewTreeMode();
	afx_msg void OnUpdateViewTreeMode(CCmdUI* pCmdUI);
	afx_msg void OnViewShowEmptyFolders();
	afx_msg void OnUpdateViewShowEmptyFolders(CCmdUI* pCmdUI);
	afx_msg void OnViewExpandAllSubdirs();
	afx_msg void OnViewExpandDifferentSubdirs();
	afx_msg void OnViewExpandIdenticalSubdirs();
	afx_msg void OnUpdateViewExpandSubdirs(CCmdUI* pCmdUI);
	afx_msg void OnViewCollapseAllSubdirs();
	afx_msg void OnUpdateViewCollapseAllSubdirs(CCmdUI* pCmdUI);
	afx_msg void OnViewSwapPanes(int pane1, int pane2);
	template <int pane1, int pane2>
	afx_msg void OnViewSwapPanes() { OnViewSwapPanes(pane1, pane2); }
	afx_msg void OnUpdateViewSwapPanes(CCmdUI* pCmdUI, int pane1, int pane2);
	template <int pane1, int pane2>
	afx_msg void OnUpdateViewSwapPanes(CCmdUI* pCmdUI) { OnUpdateViewSwapPanes(pCmdUI, pane1, pane2); }
	afx_msg void OnOptionsShowDifferent();
	afx_msg void OnOptionsShowIdentical();
	afx_msg void OnOptionsShowUniqueLeft();
	afx_msg void OnOptionsShowUniqueMiddle();
	afx_msg void OnOptionsShowUniqueRight();
	afx_msg void OnOptionsShowBinaries();
	afx_msg void OnOptionsShowSkipped();
	afx_msg void OnOptionsShowDifferentLeftOnly();
	afx_msg void OnOptionsShowDifferentMiddleOnly();
	afx_msg void OnOptionsShowDifferentRightOnly();
	afx_msg void OnOptionsShowMissingLeftOnly();
	afx_msg void OnOptionsShowMissingMiddleOnly();
	afx_msg void OnOptionsShowMissingRightOnly();
	afx_msg void OnUpdateOptionsShowdifferent(CCmdUI* pCmdUI);
	afx_msg void OnUpdateOptionsShowidentical(CCmdUI* pCmdUI);
	afx_msg void OnUpdateOptionsShowuniqueleft(CCmdUI* pCmdUI);
	afx_msg void OnUpdateOptionsShowuniquemiddle(CCmdUI* pCmdUI);
	afx_msg void OnUpdateOptionsShowuniqueright(CCmdUI* pCmdUI);
	afx_msg void OnUpdateOptionsShowBinaries(CCmdUI* pCmdUI);
	afx_msg void OnUpdateOptionsShowSkipped(CCmdUI* pCmdUI);
	afx_msg void OnUpdateOptionsShowDifferentLeftOnly(CCmdUI* pCmdUI);
	afx_msg void OnUpdateOptionsShowDifferentMiddleOnly(CCmdUI* pCmdUI);
	afx_msg void OnUpdateOptionsShowDifferentRightOnly(CCmdUI* pCmdUI);
	afx_msg void OnUpdateOptionsShowMissingLeftOnly(CCmdUI* pCmdUI);
	afx_msg void OnUpdateOptionsShowMissingMiddleOnly(CCmdUI* pCmdUI);
	afx_msg void OnUpdateOptionsShowMissingRightOnly(CCmdUI* pCmdUI);
	afx_msg void OnMergeCompare(UINT nID);
	afx_msg void OnMergeCompareWithRenamedMoved();
	template<SELECTIONTYPE seltype>
	afx_msg void OnMergeCompare2() { OpenSelection(seltype); }
	afx_msg void OnMergeCompareNonHorizontally();
	afx_msg void OnMergeCompareAs(UINT nID);
	afx_msg void OnUpdateMergeCompare(CCmdUI *pCmdUI);
	template<SELECTIONTYPE seltype>
	afx_msg void OnUpdateMergeCompare2(CCmdUI* pCmdUI) { DoUpdateOpen(seltype, pCmdUI); }
	afx_msg void OnUpdateNoUnpacker(CCmdUI* pCmdUI);
	afx_msg void OnViewCompareStatistics();
	afx_msg void OnFileEncoding();
	afx_msg void OnHelp();
	afx_msg void OnEditCopy();
	afx_msg void OnEditCut();
	afx_msg void OnEditPaste();
	afx_msg void OnEditUndo();
	afx_msg void OnUpdateEditUndo(CCmdUI* pCmdUI);
	afx_msg void OnItemChanged(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnBeginLabelEdit(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEndLabelEdit(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnODFindItem(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnCustomDraw(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnBeginDrag(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnStatusBarClick(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnViewDisplayFilterBarApply();
	afx_msg void OnViewDisplayFilterBar();
	afx_msg void OnFilterMenuCommand(UINT nID);

	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	bool OnHeaderBeginDrag(LPNMHEADER hdr, LRESULT* pResult);
	bool OnHeaderEndDrag(LPNMHEADER hdr, LRESULT* pResult);
	void HideItems(const std::vector<String>& ItemsToHide);
	bool IsItemToHide(const String& currentItem, const std::vector<String>& ItemsToHide) const;

private:
	void Open(CDirDoc *pDoc, const PathContext& paths, fileopenflags_t dwFlags[3], FileTextEncoding encoding[3], PackingInfo * infoUnpacker = nullptr);
	void OpenSelection(CDirDoc *pDoc, SELECTIONTYPE selectionType = SELECTIONTYPE_NORMAL, PackingInfo * infoUnpacker = nullptr, bool openableForDir = true);
	void OpenSelection(int sel1, int sel2, int sel3, CDirDoc* pDoc, SELECTIONTYPE selectionType = SELECTIONTYPE_NORMAL, PackingInfo* infoUnpacker = nullptr, bool openableForDir = true);
	void OpenSelection(SELECTIONTYPE selectionType = SELECTIONTYPE_NORMAL, PackingInfo * infoUnpacker = nullptr, bool openableForDir = true);
	void OpenSelectionAs(UINT id);
	void OpenSelectionAs(int sel1, int sel2, int sel3, UINT id);
	bool GetSelectedItems(int * sel1, int * sel2, int * sel3);
	void OpenParentDirectory(CDirDoc *pDocOpen);
	template<SIDE_TYPE srctype, SIDE_TYPE dsttype>
	void DoUpdateDirCopy(CCmdUI* pCmdUI, eMenuType menuType);
	template<SIDE_TYPE srctype, SIDE_TYPE dsttype>
	void DoUpdateDirMove(CCmdUI* pCmdUI, eMenuType menuType);
	const DIFFITEM &GetDiffItem(int sel) const;
	DIFFITEM &GetDiffItem(int sel);
	int GetSingleSelectedItem() const;
	void MoveFocus(int currentInd, int i, int selCount);

	void FixReordering();
	void HeaderContextMenu(CPoint point, int i);
	void ListContextMenu(CPoint point, int i);
	// Merge20 (S3): batch check, per-directory check/uncheck, status count
	// Merge20 (Phase 4 D3): patrol targets over the displayed rows
	// (true = file in the patrol set), and the Up/Down-key patrol move.
	std::vector<bool> Merge20BuildPatrolTargets(bool bTodoOnly) const;
	// Merge20 (best-workflow B3): patrol order of the displayed
	// rows: the target row indices in patrol order. List order
	// when risk-order patrol is off (the D3 order), risk order
	// (High, Medium, None, unclassified last) when it is on.
	// The same order drives OpenNextFile/OpenPrevFile, the
	// Up/Down-key patrol and the dedicated bar's (n/m) display.
	std::vector<int> Merge20BuildPatrolOrder(bool bTodoOnly) const;
	bool Merge20MoveFocusToTodo(int direction);
	void Merge20SetOutputForDirectory(const DIFFITEM& dir, bool include);
	void Merge20SetOutputForAllFiles(bool include);
	void ShowShellContextMenu(UINT id);
	CShellContextMenu* GetCorrespondingShellContextMenu(HMENU hMenu) const;
	void ReloadColumns();
	// Merge20 (Phase 4 D9): slim list (design section 5.2/D9).
	bool IsMerge20Slim() const { return m_bMerge20Slim; }
	void SetMerge20Slim(bool bSlim);
	void ApplyMerge20SlimColumnWidths();
	int GetMerge20SlimColumnLog(const tchar_t* regName) const;
	int GetMerge20SlimColumnPhys(const tchar_t* regName) const;
	void BuildMerge20SlimImageList();
	void RestoreMerge20SlimImageList();
	bool IsLabelEdit() const;
	void CollapseSubdir(int sel);
	void ExpandSubdir(int sel, bool bRecursive = false);
	void GetColors(int nRow, int nCol, COLORREF& clrBk, COLORREF& clrText) const;
	int GetDefColumnWidth() const { return MulDiv(DefColumnWidth, CClientDC(const_cast<CDirView *>(this)).GetDeviceCaps(LOGPIXELSX), 72); };

public:
	// Merge20 (S8): display settings for the session save/restore
	void Merge20GetDisplaySettings(Merge20SessionDisplay& display);
	void Merge20SetDisplayFilter(const Merge20SessionDisplay& display);
	// Merge20 (H-FILTER): re-read the deck option keys into
	// m_dirfilter and rebuild the list. Called by the deck bar
	// after a toggle, and by Merge20SetDisplayFilter. Public so the
	// deck bar (not a CDirView member) can call it.
	void Merge20RefreshFilterDeck();
	// Merge20 (H-FILTER): push the current deck option state into
	// the deck bar's checkboxes. The bar can go stale when the
	// review submenu or a session restore changes the same keys.
	// No-op when the frame has no deck bar yet.
	void Merge20SyncFilterDeckBar();
	void Merge20ApplyColumnSettings(const String& orders, const String& widths);
	void Merge20RestoreViewPosition(const String& focusedPath, int topIndex);
	// Merge20 (Phase 4 D11, design section 4.1(b)): put the saved
	// Grep search string back at the head of the search history (and
	// into the open Grep dialog, if any). An empty string is a no-op.
	void Merge20RestoreGrepText(const String& text);
	DirItemIterator Begin() const { return DirItemIterator(m_pIList.get()); }
	DirItemIterator End() const { return DirItemIterator(); }
	DirItemIterator RevBegin() const { return DirItemIterator(m_pIList.get(), -1, false, true); }
	DirItemIterator RevEnd() const { return DirItemIterator(); }
	DirItemIterator SelBegin() const { return DirItemIterator(m_pIList.get(), -1, true); }
	DirItemIterator SelEnd() const { return DirItemIterator(); }
	DirItemIterator SelRevBegin() const { return DirItemIterator(m_pIList.get(), -1, true, true); }
	DirItemIterator SelRevEnd() const { return DirItemIterator(); }
};

#ifndef _DEBUG  // debug version in DirView.cpp
inline CDirDoc* CDirView::GetDocument()
{ return reinterpret_cast<CDirDoc*>(m_pDocument); }
#endif
