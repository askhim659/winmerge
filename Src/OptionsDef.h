/** 
 * @file  OptionsDef.h
 *
 * @brief Constants for option-names
 */
#pragma once

#include "UnicodeString.h"

// User's language
inline const String OPT_SELECTED_LANGUAGE{_T("Locale/LanguageId"s)};

// Logging
inline const String OPT_LOGGING {_T("Settings/Logging"s)};

// View-menu
inline const String OPT_SHOW_UNIQUE_LEFT {_T("Settings/ShowUniqueLeft"s)};
inline const String OPT_SHOW_UNIQUE_MIDDLE {_T("Settings/ShowUniqueMiddle"s)};
inline const String OPT_SHOW_UNIQUE_RIGHT {_T("Settings/ShowUniqueRight"s)};
inline const String OPT_SHOW_DIFFERENT {_T("Settings/ShowDifferent"s)};
inline const String OPT_SHOW_IDENTICAL {_T("Settings/ShowIdentical"s)};
inline const String OPT_SHOW_BINARIES {_T("Settings/ShowBinaries"s)};
inline const String OPT_SHOW_SKIPPED {_T("Settings/ShowSkipped"s)};
inline const String OPT_SHOW_DIFFERENT_LEFT_ONLY {_T("Settings/ShowDifferentLeftOnly"s)};
inline const String OPT_SHOW_DIFFERENT_MIDDLE_ONLY {_T("Settings/ShowDifferentMiddleOnly"s)};
inline const String OPT_SHOW_DIFFERENT_RIGHT_ONLY {_T("Settings/ShowDifferentRightOnly"s)};
inline const String OPT_SHOW_MISSING_LEFT_ONLY {_T("Settings/ShowMissingLeftOnly"s)};
inline const String OPT_SHOW_MISSING_MIDDLE_ONLY {_T("Settings/ShowMissingMiddleOnly"s)};
inline const String OPT_SHOW_MISSING_RIGHT_ONLY {_T("Settings/ShowMissingRightOnly"s)};
inline const String OPT_SHOW_EMPTY_FOLDERS {_T("Settings/ShowEmptyFolders"s)};
inline const String OPT_TREE_MODE {_T("Settings/TreeMode"s)};

// Show/hide toolbar/statusbar/tabbar
inline const String OPT_SHOW_MENUBAR {_T("Settings/ShowMenubar"s)};
inline const String OPT_SHOW_TOOLBAR {_T("Settings/ShowToolbar"s)};
inline const String OPT_SHOW_STATUSBAR {_T("Settings/ShowStatusbar"s)};
inline const String OPT_SHOW_TABBAR {_T("Settings/ShowTabbar"s)};
inline const String OPT_SHOW_OUTPUTBAR {_T("Settings/ShowOutputbar"s)};
inline const String OPT_REBAR_STATE {_T("Settings/ReBarState"s)};
inline const String OPT_TOOLBAR_SIZE {_T("Settings/ToolbarSize"s)};
inline const String OPT_RESIZE_PANES {_T("Settings/AutoResizePanes"s)};
inline const String OPT_MDI_BUTTON_VISIBILITY {_T("Settings/MDIButtonVisibility"s)};

inline const String OPT_SYNTAX_HIGHLIGHT {_T("Settings/HiliteSyntax"s)};
inline const String OPT_SYNTAX_HIGHLIGHT_MODE {_T("Settings/HiliteSyntaxMode"s)};
inline const String OPT_VIEW_WHITESPACE {_T("Settings/ViewWhitespace"s)};
inline const String OPT_VIEW_EOL {_T("Settings/ViewEOL"s)};
inline const String OPT_SCROLL_TO_FIRST {_T("Settings/ScrollToFirst"s)};
inline const String OPT_SCROLL_TO_FIRST_INLINE_DIFF {_T("Settings/ScrollToFirstInlineDiff"s)};
inline const String OPT_RENDERING_MODE {_T("Settings/RenderingMode"s)};

// Difference (in-line) highlight
inline const String OPT_WORDDIFF_HIGHLIGHT {_T("Settings/HiliteWordDiff"s)};
inline const String OPT_BREAK_ON_WORDS {_T("Settings/BreakOnWords"s)};
inline const String OPT_BREAK_TYPE {_T("Settings/BreakType"s)};
inline const String OPT_BREAK_SEPARATORS {_T("Settings/HiliteBreakSeparators"s)};

// Backup options
inline const String OPT_BACKUP_FOLDERCMP {_T("Backup/EnableFolder"s)};
inline const String OPT_BACKUP_FILECMP {_T("Backup/EnableFile"s)};
inline const String OPT_BACKUP_LOCATION {_T("Backup/Location"s)};
inline const String OPT_BACKUP_GLOBALFOLDER {_T("Backup/GlobalFolder"s)};
inline const String OPT_BACKUP_ADD_BAK {_T("Backup/NameAddBak"s)};
inline const String OPT_BACKUP_ADD_TIME {_T("Backup/NameAddTime"s)};

inline const String OPT_DIRVIEW_SORT_COLUMN {_T("Settings/DirViewSortCol"s)};
inline const String OPT_DIRVIEW_SORT_COLUMN3 {_T("Settings/DirViewSortCol3"s)};
inline const String OPT_DIRVIEW_SORT_ASCENDING {_T("Settings/DirViewSortAscending"s)};
inline const String OPT_DIRVIEW_EXPAND_SUBDIRS {_T("Settings/DirViewExpandSubdirs"s)};
inline const String OPT_DIRVIEW_COLUMN_ORDERS {_T("DirView/ColumnOrders"s)};
inline const String OPT_DIRVIEW_COLUMN_WIDTHS {_T("DirView/ColumnWidths"s)};
inline const String OPT_DIRVIEW3_COLUMN_ORDERS {_T("DirView3/ColumnOrders"s)};
inline const String OPT_DIRVIEW3_COLUMN_WIDTHS {_T("DirView3/ColumnWidths"s)};

inline const String OPT_ADDITIONAL_PROPERTIES {_T("Settings/AdditionalProperties"s)};

// Window/Pane
inline const String OPT_ACTIVE_FRAME_MAX {_T("Settings/ActiveFrameMax"s)};
inline const String OPT_ACTIVE_PANE {_T("Settings/ActivePane"s)};
inline const String OPT_LOCBAR_MOVECURSOR_ONCLICK {_T("Settings/LocBarMoveCursorOnClick"s)};

// Folder/File Compare Report
inline const String OPT_REPORTFILES_REPORTTYPE {_T("ReportFiles/ReportType"s)};
inline const String OPT_REPORTFILES_COPYTOCLIPBOARD {_T("ReportFiles/CopyToClipboard"s)};
inline const String OPT_REPORTFILES_OPENREPORTFILE {_T("ReportFiles/OpenReportFile"s)};
inline const String OPT_REPORTFILES_INCLUDEFILECMPREPORT {_T("ReportFiles/IncludeFileCmpReport"s)};
inline const String OPT_REPORTFILES_INCLUDEALLIMAGEPAGES {_T("ReportFiles/IncludeAllImagePages"s)};

// archive
inline const String OPT_ARCHIVE_INCLUDEREPORT {_T("Archives/IncludeReport"s)};
inline const String OPT_ARCHIVE_INCLUDEPATCH {_T("Archives/IncludePatch"s)};
inline const String OPT_ARCHIVE_INCLUDEPROJECT {_T("Archives/IncludeProject"s)};
inline const String OPT_ARCHIVE_COPYTOCLIPBOARD {_T("Archives/CopyToClipboard"s)};

// File compare
inline const String OPT_AUTOMATIC_RESCAN {_T("Settings/AutomaticRescan"s)};
inline const String OPT_ALLOW_MIXED_EOL {_T("Settings/AllowMixedEOL"s)};
inline const String OPT_COPY_GRANULARITY {_T("Settings/CopyGranularity"s)};
inline const String OPT_TAB_SIZE {_T("Settings/TabSize"s)};
inline const String OPT_TAB_TYPE {_T("Settings/TabType"s)};
inline const String OPT_WORDWRAP {_T("Settings/WordWrap"s)};
inline const String OPT_WORDWRAP_TABLE {_T("Settings/WordWrapTable"s)};
inline const String OPT_VIEW_LINENUMBERS {_T("Settings/ViewLineNumbers"s)};
inline const String OPT_VIEW_FILEMARGIN {_T("Settings/ViewFileMargin"s)};
inline const String OPT_VIEW_TOPMARGIN {_T("Settings/ViewTopMargin"s)};
inline const String OPT_VIEW_TOPMARGIN_TABLE {_T("Settings/ViewTopMarginTable"s)};
inline const String OPT_VIEW_ZOOM {_T("Settings/ViewZoom"s)};
inline const String OPT_LINE_NUMBER_USED_AS_HEADERS {_T("Settings/LineNumberUsedAsHeaders"s)};
inline const String OPT_DIFF_CONTEXT {_T("Settings/DiffContextV2"s)};
inline const String OPT_INVERT_DIFF_CONTEXT {_T("Settings/InvertDiffContext"s)};

inline const String OPT_EXT_EDITOR_CMD {_T("Settings/ExternalEditor"s)};
inline const String OPT_USE_RECYCLE_BIN {_T("Settings/UseRecycleBin"s)};
inline const String OPT_SINGLE_INSTANCE {_T("Settings/SingleInstance"s)};
inline const String OPT_MERGE_MODE {_T("Settings/MergingMode"s)};
inline const String OPT_CLOSE_WITH_ESC {_T("Settings/CloseWithEsc"s)};
inline const String OPT_CLOSE_WITH_OK {_T("Settings/CloseWithOK"s)};
inline const String OPT_VERIFY_OPEN_PATHS {_T("Settings/VerifyOpenPaths"s)};
inline const String OPT_AUTO_COMPLETE_SOURCE {_T("Settings/AutoCompleteSource"s)};
inline const String OPT_IGNORE_SMALL_FILETIME {_T("Settings/IgnoreSmallFileTime"s)};
inline const String OPT_ASK_MULTIWINDOW_CLOSE {_T("Settings/AskClosingMultipleWindows"s)};
inline const String OPT_PRESERVE_FILETIMES {_T("Settings/PreserveFiletimes"s)};

inline const String OPT_CP_DEFAULT_MODE {_T("Settings/CodepageDefaultMode"s)};
inline const String OPT_CP_DEFAULT_CUSTOM {_T("Settings/CodepageDefaultCustomValue"s)};
inline const String OPT_CP_DETECT {_T("Settings/CodepageDetection"s)};

inline const String OPT_PROJECTS_PATH {_T("Settings/ProjectsPath"s)};
inline const String OPT_USE_SYSTEM_TEMP_PATH {_T("Settings/UseSystemTempPath"s)};
inline const String OPT_CUSTOM_TEMP_PATH {_T("Settings/CustomTempPath"s)};

inline const String OPT_SPLIT_HORIZONTALLY {_T("Settings/SplitHorizontally"s)};
inline const String OPT_FILE_SIZE_THRESHOLD {_T("Settings/OPT_FILE_SIZE_THRESHOLD"s)};

inline const String OPT_AUTO_RELOAD_MODIFIED_FILES {_T("Settings/AutoReloadModifiedFiles"s)};

// Color options
// SysColor hook
inline const String OPT_SYSCOLOR_HOOK_ENABLED {_T("Settings/SysColorHookEnabled"s)};
inline const String OPT_SYSCOLOR_HOOK_COLORS {_T("Settings/SysColorHookColors"s)};

// The difference color
inline const String OPT_CLR_DIFF {_T("Settings/DifferenceColor"s)};
// The selected difference color
inline const String OPT_CLR_SELECTED_DIFF {_T("Settings/SelectedDifferenceColor"s)};
// The difference deleted color
inline const String OPT_CLR_DIFF_DELETED {_T("Settings/DifferenceDeletedColor"s)};
// The selected difference deleted color
inline const String OPT_CLR_SELECTED_DIFF_DELETED {_T("Settings/SelectedDifferenceDeletedColor"s)};
// The difference text color
inline const String OPT_CLR_DIFF_TEXT {_T("Settings/DifferenceTextColor"s)};
// The selected difference text color
inline const String OPT_CLR_SELECTED_DIFF_TEXT {_T("Settings/SelectedDifferenceTextColor"s)};
// The ignored lines color
inline const String OPT_CLR_TRIVIAL_DIFF {_T("Settings/TrivialDifferenceColor"s)};
// The ignored and deleted lines color
inline const String OPT_CLR_TRIVIAL_DIFF_DELETED {_T("Settings/TrivialDifferenceDeletedColor"s)};
// The ignored text color
inline const String OPT_CLR_TRIVIAL_DIFF_TEXT {_T("Settings/TrivialDifferenceTextColor"s)};
// The moved block color
inline const String OPT_CLR_MOVEDBLOCK {_T("Settings/MovedBlockColor"s)};
// The moved block deleted lines color
inline const String OPT_CLR_MOVEDBLOCK_DELETED {_T("Settings/MovedBlockDeletedColor"s)};
// The moved block text color
inline const String OPT_CLR_MOVEDBLOCK_TEXT {_T("Settings/MovedBlockTextColor"s)};
// The selected moved block color
inline const String OPT_CLR_SELECTED_MOVEDBLOCK {_T("Settings/SelectedMovedBlockColor"s)};
// The selected moved block deleted lines
inline const String OPT_CLR_SELECTED_MOVEDBLOCK_DELETED {_T("Settings/SelectedMovedBlockDeletedColor"s)};
// The selected moved block text color
inline const String OPT_CLR_SELECTED_MOVEDBLOCK_TEXT {_T("Settings/SelectedMovedBlockTextColor"s)};
// The SNP block color
inline const String OPT_CLR_SNP {_T("Settings/SNPColor"s)};
// The SNP block deleted lines color
inline const String OPT_CLR_SNP_DELETED {_T("Settings/SNPDeletedColor"s)};
// The SNP block text color
inline const String OPT_CLR_SNP_TEXT {_T("Settings/SNPTextColor"s)};
// The selected SNP block color
inline const String OPT_CLR_SELECTED_SNP {_T("Settings/SelectedSNPColor"s)};
// The selected SNP block deleted lines
inline const String OPT_CLR_SELECTED_SNP_DELETED {_T("Settings/SelectedSNPDeletedColor"s)};
// The selected SNP block text color
inline const String OPT_CLR_SELECTED_SNP_TEXT {_T("Settings/SelectedSNPTextColor"s)};
// The word difference color
inline const String OPT_CLR_WORDDIFF {_T("Settings/WordDifferenceColor"s)};
// The word difference deleted color
inline const String OPT_CLR_WORDDIFF_DELETED {_T("Settings/WordDifferenceDeletedColor"s)};
// The word difference text color
inline const String OPT_CLR_WORDDIFF_TEXT {_T("Settings/WordDifferenceTextColor"s)};
// The selected word difference color
inline const String OPT_CLR_SELECTED_WORDDIFF {_T("Settings/SelectedWordDifferenceColor"s)};
// The word difference deleted color
inline const String OPT_CLR_SELECTED_WORDDIFF_DELETED {_T("Settings/SelectedWordDifferenceDeletedColor"s)};
// The selected word difference text color
inline const String OPT_CLR_SELECTED_WORDDIFF_TEXT {_T("Settings/SelectedWordDifferenceTextColor"s)};
// Whether to use default (theme) text colors
inline const String OPT_CLR_DEFAULT_TEXT_COLORING {_T("Settings/DefaultTextColoring"s)};

// DirCompare Color options
// The item equal background color
inline const String OPT_DIRCLR_ITEM_EQUAL {_T("Settings/DirItemEqualColor"s)};
// The item equal text color
inline const String OPT_DIRCLR_ITEM_EQUAL_TEXT {_T("Settings/DirItemEqualTextColor"s)};
// The item diff background color
inline const String OPT_DIRCLR_ITEM_DIFF {_T("Settings/DirItemDiffColor"s)};
// The item diff text color
inline const String OPT_DIRCLR_ITEM_DIFF_TEXT {_T("Settings/DirItemDiffTextColor"s)};
// The item not-exist-all background color
inline const String OPT_DIRCLR_ITEM_NOT_EXIST_ALL {_T("Settings/DirItemNotExistAllColor"s)};
// The item not-exist-all text color
inline const String OPT_DIRCLR_ITEM_NOT_EXIST_ALL_TEXT {_T("Settings/DirItemNotExistAllTextColor"s)};
// The item filtered background color
inline const String OPT_DIRCLR_ITEM_FILTERED {_T("Settings/DirItemFilteredColor"s)};
// The item filtered text color
inline const String OPT_DIRCLR_ITEM_FILTERED_TEXT {_T("Settings/DirItemFilteredTextColor"s)};
// The background color
inline const String OPT_DIRCLR_MARGIN {_T("Settings/DirMarginColor"s)};
// Use dir compare coloring?
inline const String OPT_DIRCLR_USE_COLORS {_T("Settings/UseDirCompareColors"s)};

inline const String OPT_COLOR_MODE {_T("Settings/ColorMode"s)};
inline const String OPT_COLOR_MODE_EFFECTIVE {_T("Settings/ColorModeEffective"s)};
inline const String OPT_COLOR_SCHEME {_T("Settings/ColorScheme"s)};
inline const String OPT_COLOR_SCHEME_DARK {_T("Settings/ColorSchemeDark"s)};

// Compare options
inline const String OPT_CMP_IGNORE_WHITESPACE {_T("Settings/IgnoreSpace"s)};
inline const String OPT_CMP_IGNORE_BLANKLINES {_T("Settings/IgnoreBlankLines"s)};
inline const String OPT_CMP_FILTER_COMMENTLINES {_T("Settings/FilterCommentsLines"s)};
inline const String OPT_CMP_IGNORE_CASE {_T("Settings/IgnoreCase"s)};
inline const String OPT_CMP_IGNORE_NUMBERS {_T("Settings/IgnoreNumbers"s)};
inline const String OPT_CMP_IGNORE_EOL {_T("Settings/IgnoreEol"s)};
inline const String OPT_CMP_IGNORE_CODEPAGE {_T("Settings/IgnoreCodepage"s)};
inline const String OPT_CMP_IGNORE_MISSING_TRAILING_EOL {_T("Settings/IgnoreMissingTrailingEol"s)};
inline const String OPT_CMP_IGNORE_LINE_BREAKS {_T("Settings/IgnoreLineBreaks"s)};
inline const String OPT_CMP_METHOD {_T("Settings/CompMethod2"s)};
inline const String OPT_CMP_MOVED_BLOCKS {_T("Settings/MovedBlocks"s)};
inline const String OPT_CMP_ALIGN_SIMILAR_LINES {_T("Settings/MatchSimilarLines"s)};
inline const String OPT_CMP_STOP_AFTER_FIRST {_T("Settings/StopAfterFirst"s)};
inline const String OPT_CMP_QUICK_LIMIT {_T("Settings/QuickMethodLimit"s)};
inline const String OPT_CMP_BINARY_LIMIT {_T("Settings/BinaryMethodLimit"s)};
inline const String OPT_CMP_COMPARE_THREADS {_T("Settings/CompareThreads"s)};
inline const String OPT_CMP_WALK_UNIQUE_DIRS {_T("Settings/ScanUnpairedDir"s)};
inline const String OPT_CMP_IGNORE_REPARSE_POINTS {_T("Settings/IgnoreReparsePoints"s)};
inline const String OPT_CMP_INCLUDE_SUBDIRS {_T("Settings/Recurse"s)};
inline const String OPT_CMP_DIFF_ALGORITHM {_T("Settings/DiffAlgorithm"s)};
inline const String OPT_CMP_INDENT_HEURISTIC {_T("Settings/IndentHeuristic"s)};
inline const String OPT_CMP_COMPLETELY_BLANK_OUT_IGNORED_CHANGES {_T("Settings/CompletelyBlankOutIgnoredChanges"s)};
inline const String OPT_CMP_ADDITIONAL_CONDITION {_T("Settings/AdditionalCompareCondition"s)};

// Renamed/moved detection options
inline const String OPT_CMP_RENAME_MOVE_DETECTION {_T("Settings/RenameMoveDetection"s)};
inline const String OPT_CMP_RENAME_MOVE_KEY {_T("Settings/RenameMoveKey"s)};
inline const String OPT_CMP_RENAME_MOVE_MERGE_MODE {_T("Settings/RenameMoveMergeMode"s)};

// Image Compare options
inline const String OPT_CMP_IMG_FILEPATTERNS {_T("Settings/ImageFilePatterns"s)};
inline const String OPT_CMP_IMG_SHOWDIFFERENCES {_T("Settings/ImageShowDifferences"s)};
inline const String OPT_CMP_IMG_BLINKDIFFERENCES {_T("Settings/ImageBlinkDifferences"s)};
inline const String OPT_CMP_IMG_OVERLAYMODE {_T("Settings/ImageOverlayMode"s)};
inline const String OPT_CMP_IMG_OVERLAYALPHA {_T("Settings/ImageOverlayAlpha"s)};
inline const String OPT_CMP_IMG_DRAGGING_MODE {_T("Settings/ImageDraggingMode"s)};
inline const String OPT_CMP_IMG_ZOOM {_T("Settings/ImageZoom"s)};
inline const String OPT_CMP_IMG_USEBACKCOLOR {_T("Settings/ImageUseBackColor"s)};
inline const String OPT_CMP_IMG_BACKCOLOR {_T("Settings/ImageBackColor"s)};
inline const String OPT_CMP_IMG_DIFFBLOCKSIZE {_T("Settings/ImageDiffBlockSize"s)};
inline const String OPT_CMP_IMG_DIFFCOLORALPHA {_T("Settings/ImageDiffColorAlpha"s)};
inline const String OPT_CMP_IMG_THRESHOLD {_T("Settings/ImageColorDistanceThreshold"s)};
inline const String OPT_CMP_IMG_INSERTIONDELETIONDETECTION_MODE {_T("Settings/ImageInsertionDeletionDetectionMode"s)};
inline const String OPT_CMP_IMG_VECTOR_IMAGE_ZOOM_RATIO {_T("Settings/ImageVectorImageZoomRatio"s)};
inline const String OPT_CMP_IMG_BLINKINTERVAL {_T("Settings/ImageBlinkInterval"s)};
inline const String OPT_CMP_IMG_OVERLAYANIMATIONINTERVAL {_T("Settings/ImageOverlayAnimationInterval"s)};

inline const String OPT_CMP_ENABLE_IMGCMP_IN_DIRCMP {_T("Settings/EnableImageCompareInFolderCompare"s)};
inline const String OPT_CMP_IMG_OCR_RESULT_TYPE {_T("Settings/ImageOcrResultType"s)};
inline const String OPT_CMP_IMG_PREFER_WIC_DECODER {_T("Settings/ImagePreferWICDecoder"s)};
inline const String OPT_CMP_IMG_SPLITTER_RATIOS {_T("Settings/ImageSplitterRatios"s)};

// Text file Compare options
inline const String OPT_CMP_TEXT_SPLITTER_RATIOS {_T("Settings/TextSplitterRatios"s)};

// WebPage Compare options
inline const String OPT_CMP_WEB_USERDATAFOLDER_TYPE {_T("Settings/WebPageUserDataFolderType"s)};
inline const String OPT_CMP_WEB_USERDATAFOLDER_PERPANE {_T("Settings/WebPageUserDataFolderPerPane"s)};
inline const String OPT_CMP_WEB_FIT_TO_WINDOW {_T("Settings/WebPageFitToWindow"s)};
inline const String OPT_CMP_WEB_SHOWDIFFERENCES {_T("Settings/WebPageShowDifferences"s)};
inline const String OPT_CMP_WEB_VIEW_WIDTH {_T("Settings/WebPageViewWidth"s)};
inline const String OPT_CMP_WEB_VIEW_HEIGHT {_T("Settings/WebPageViewHeight"s)};
inline const String OPT_CMP_WEB_ZOOM {_T("Settings/WebZoom"s)};
inline const String OPT_CMP_WEB_SPLITTER_RATIOS {_T("Settings/WebPageSplitterRatios"s)};
inline const String OPT_CMP_WEB_USER_AGENT {_T("Settings/WebUserAgent"s)};
inline const String OPT_CMP_WEB_SYNC_EVENTS {_T("Settings/WebSyncEvents"s)};
inline const String OPT_CMP_WEB_SYNC_EVENT_FLAGS {_T("Settings/WebSyncEventFlags"s)};
inline const String OPT_CMP_WEB_URL_PATTERN_TO_INCLUDE {_T("Settings/WebPageURLPatternToInclude"s)};
inline const String OPT_CMP_WEB_URL_PATTERN_TO_EXCLUDE {_T("Settings/WebPageURLPatternToExclude"s)};

// Binary options
inline const String OPT_CMP_BIN_FILEPATTERNS {_T("Settings/BinaryFilePatterns"s)};
inline const String OPT_CMP_BIN_SPLITTER_RATIOS {_T("Settings/BinarySplitterRatios"s)};

// Table options
inline const String OPT_CMP_CSV_FILEPATTERNS {_T("Settings/CSVFilePatterns"s)};
inline const String OPT_CMP_CSV_DELIM_CHAR   {_T("Settings/CSVDelimiterCharacter"s)};
inline const String OPT_CMP_TSV_FILEPATTERNS {_T("Settings/TSVFilePatterns"s)};
inline const String OPT_CMP_DSV_FILEPATTERNS {_T("Settings/DSVFilePatterns"s)};
inline const String OPT_CMP_DSV_DELIM_CHAR   {_T("Settings/DSVDelimiterCharacter"s)};
inline const String OPT_CMP_TBL_ALLOW_NEWLINES_IN_QUOTES {_T("Settings/TableAllowNewlinesInQuotes"s)};
inline const String OPT_CMP_TBL_QUOTE_CHAR   {_T("Settings/TableQuoteCharacter"s)};
inline const String OPT_CMP_TBL_SPLITTER_RATIOS {_T("Settings/TableSplitterRatios"s)};

/// Are regular expression linefilters enabled?
inline const String OPT_LINEFILTER_ENABLED {_T("Settings/IgnoreRegExp"s)};
/// Currently selected filefilter
inline const String OPT_FILEFILTER_CURRENT {_T("Settings/FileFilterCurrent"s)};
inline const String OPT_FILTER_USERPATH {_T("Settings/UserFilterPath"s)};
inline const String OPT_FILEFILTER_SHARED {_T("Settings/Filters/Shared"s)};
inline const String OPT_USERDATA_LOCATION {_T("Settings/UserDataLocation"s)};

// Merge Result Pane
inline const String OPT_MERGE_RESULT_PANE_ENABLED {_T("Settings/MergeResultPaneEnabled"s)};

// Merge20 (S4, design section 3.1): risk keywords for the rule-based
// summary. Semicolon-separated list of important words (tax, amount,
// rate, rounding, SQL, ...). A diff line containing any of them counts
// as one attention point for the risk level (spec section 3 (2/4)).
// Editable in the settings (registry/INI value); a settings-page
// editor is follow-up work.
inline const String OPT_MERGE20_RISK_KEYWORDS {_T("Merge20/RiskKeywords"s)};

// Merge20 (S8, design section 3.6): session auto-save, learning
// (Phase 3 key prepared in Phase 2), batch-approve dialog (S5 key
// prepared in Phase 2; always shown, no "don't show again"), and the
// review-state filter defaults (no filter UI exists yet; the keys are
// ready for the future filter UI, and their values are recorded in
// the session file).
// Merge20 (best-workflow B7, gap analysis section 4.2 B7):
// per-check ON/OFF switches for the output-time final
// verification. All default ON; the gate adapter reads them
// (Merge20VerifyLoadOptions), the engine takes the struct, so
// a settings-page editor can flip them without touching the
// engine. There is no settings page yet: until one exists the
// keys are flipped in the INI/registry directly.
inline const String OPT_MERGE20_VERIFY_REDIFF {_T("Merge20/VerifyRediff"s)};
inline const String OPT_MERGE20_VERIFY_LINE_COUNT {_T("Merge20/VerifyLineCount"s)};
inline const String OPT_MERGE20_VERIFY_SYNTAX {_T("Merge20/VerifySyntax"s)};
inline const String OPT_MERGE20_VERIFY_CONSISTENCY {_T("Merge20/VerifyConsistency"s)};
inline const String OPT_MERGE20_SESSION_AUTOSAVE {_T("Merge20/SessionAutoSave"s)};
inline const String OPT_MERGE20_LEARNING_ENABLED {_T("Merge20/LearningEnabled"s)};
// Merge20 (Phase 3 L1, design section 4.3): this PC's learning source
// id ("u-<GUID>", generated on first use). Never "self": the HTML tool
// treats "self" specially, so the fork must not use it as an id.
inline const String OPT_MERGE20_LEARNING_OWNER {_T("Merge20/LearningOwner"s)};
inline const String OPT_MERGE20_BATCH_APPROVE_DIALOG {_T("Merge20/BatchApproveDialog"s)};
inline const String OPT_MERGE20_SHOW_REVIEW_TODO {_T("Merge20/ShowReviewTodo"s)};
inline const String OPT_MERGE20_SHOW_REVIEW_DONE {_T("Merge20/ShowReviewDone"s)};
inline const String OPT_MERGE20_SHOW_REVIEW_HOLD {_T("Merge20/ShowReviewHold"s)};
inline const String OPT_MERGE20_SHOW_REVIEW_SPECIAL {_T("Merge20/ShowReviewSpecial"s)};
inline const String OPT_MERGE20_SHOW_REVIEW_KEEP {_T("Merge20/ShowReviewKeep"s)};

// Merge20 (H-FILTER, coverage matrix H-11/H-13/H-39): filter-deck
// state. The existence group (Merge20FileStatus order) and the
// action group (ActionCategory order) are new keys; the review
// group reuses the OPT_MERGE20_SHOW_REVIEW_* keys above (D11), so
// the deck checkboxes and the folder-list context-menu submenu
// ("Show review states") edit one stored state. The bar visibility
// has its own key (P0 precedent: one key per bar, never shared).
inline const String OPT_MERGE20_SHOW_STATUS_MODIFIED {_T("Merge20/ShowStatusModified"s)};
inline const String OPT_MERGE20_SHOW_STATUS_OLD_ONLY {_T("Merge20/ShowStatusOldOnly"s)};
inline const String OPT_MERGE20_SHOW_STATUS_NEW_ONLY {_T("Merge20/ShowStatusNewOnly"s)};
inline const String OPT_MERGE20_SHOW_STATUS_IDENTICAL {_T("Merge20/ShowStatusIdentical"s)};
inline const String OPT_MERGE20_SHOW_ACTION_MERGE_CLEAN_OLD {_T("Merge20/ShowActionMergeCleanOld"s)};
inline const String OPT_MERGE20_SHOW_ACTION_REVIEW_MIXED {_T("Merge20/ShowActionReviewMixed"s)};
inline const String OPT_MERGE20_SHOW_ACTION_REVIEW_MOD_ONLY {_T("Merge20/ShowActionReviewModOnly"s)};
inline const String OPT_MERGE20_SHOW_ACTION_NO_MERGE_NEW_ADD {_T("Merge20/ShowActionNoMergeNewAdd"s)};
inline const String OPT_MERGE20_SHOW_ACTION_COPY_OLD_FILE {_T("Merge20/ShowActionCopyOldFile"s)};
inline const String OPT_MERGE20_SHOW_ACTION_SKIP_NEW_FILE {_T("Merge20/ShowActionSkipNewFile"s)};
inline const String OPT_MERGE20_SHOW_ACTION_NO_ACTION_IDENTICAL {_T("Merge20/ShowActionNoActionIdentical"s)};
inline const String OPT_MERGE20_FILTERDECK_VISIBLE {_T("Merge20/FilterDeckVisible"s)};

// Merge20 (Phase 4 D0, design sections 4.1 and 5.2/D0): dedicated
// compare mode, auto sniper, unreviewed-only tour, slim list, focus
// dock and Grep. Defaults match the HTML tool (17_v17.15.html):
// DEF_SCALE 0.75, snFont 20, snLayout 'cols'. The keys have no UI
// yet (D1-D9 add the readers); D11 wires them into session save.
inline const String OPT_MERGE20_DED_MODE {_T("Merge20/DedMode"s)};
inline const String OPT_MERGE20_DED_PINNED {_T("Merge20/DedPinned"s)};
// Merge20 (Phase 4 D11, D2 residual (c)): pin the dedicated bar on
// the first dedicated-mode entry ever, so a first-time user sees the
// bar (and its pin button) instead of an auto-hidden bar whose only
// way back is the invisible 8px top hover strip. Cleared on that
// first entry; the user's own pin choice then rules. This key is a
// D11 addition beyond the design section 4.1(a) table (see
// MERGE20_NOTES.md section 37).
inline const String OPT_MERGE20_DED_PIN_FIRST {_T("Merge20/DedPinFirst"s)};
inline const String OPT_MERGE20_DED_ZOOM {_T("Merge20/DedZoom"s)};
inline const String OPT_MERGE20_TODO_ONLY {_T("Merge20/TodoOnly"s)};
// Merge20 (best-workflow B3, gap analysis section 4.2 B3): risk-order
// patrol mode. When on, the D3 unreviewed-only patrol (and, with
// TODO-only off, the all-files patrol) visits files in risk order
// (High, Medium, None, unclassified last) instead of list order,
// and the in-file diff patrol visits diffs in per-diff risk order.
// The mode is a display + state key only; the patrol behaviour is
// B3. Default false (list order, as before).
inline const String OPT_MERGE20_RISK_ORDER {_T("Merge20/RiskOrder"s)};
inline const String OPT_MERGE20_SNIPER_ON {_T("Merge20/SniperOn"s)};
inline const String OPT_MERGE20_SNIPER_FONT {_T("Merge20/SniperFont"s)};
inline const String OPT_MERGE20_SNIPER_LAYOUT {_T("Merge20/SniperLayout"s)};
inline const String OPT_MERGE20_SLIM {_T("Merge20/Slim"s)};
inline const String OPT_MERGE20_DOCK_HIDDEN {_T("Merge20/DockHidden"s)};
// Merge20 (Panel P0, design section 12.6/12.7): the persistent
// file-list panel toggle. A dedicated key: OPT_MERGE20_DOCK_HIDDEN
// already stores the Diff Pane (focus dock) visibility, and both
// OnBarCheck and SavePosition write it from m_wndDetailBar, so
// reusing it would make the two bars fight over one key (see
// MERGE20_NOTES.md section 38). P0 persists the toggle only; the
// width persists through the bar's own SaveState/LoadState, and
// slim/search persistence is P4 (design section 12.7).
inline const String OPT_MERGE20_FILELIST_VISIBLE {_T("Merge20/FileListVisible"s)};
// Merge20 (UI U1, design section 4/U1): the WizMerge brand header
// (app-internal header bar at the top of the main frame) toggle. A
// dedicated key: the bar's visibility is NOT part of the dock state
// (OPT_REBAR_STATE / "Settings-MainFrame"), so hiding it never leaks
// into the saved layout of the other bars.
inline const String OPT_MERGE20_BRAND_HEADER {_T("Merge20/BrandHeader"s)};
// Merge20 (UI U2, design section 4/U2): show the folder-compare
// progress ("WizMerge - <N> unreviewed - <doc>") in the main-frame
// title bar. A dedicated key; off restores the stock title.
inline const String OPT_MERGE20_TITLE_PROGRESS {_T("Merge20/TitleProgress"s)};
// Merge20 (Panel P4, design section 12.7): the file-list panel
// state saved and restored with the frame. Four dedicated keys:
// the search string (P-R4, deferred from P2), the selected
// action-category filter tab (P-R10, deferred from P2), the
// folded directories (P-R5, deferred from P2) and the slim flag
// (design section 12.4: file name + review state only). The
// folder-list slim key OPT_MERGE20_SLIM is NOT reused: it drives
// the folder compare list (D9), and sharing it would couple the
// two lists (the same reason P0 gave OPT_MERGE20_FILELIST_VISIBLE
// its own key instead of reusing OPT_MERGE20_DOCK_HIDDEN, see
// MERGE20_NOTES.md section 38). The panel display toggle and the
// width are already persisted (P0: OPT_MERGE20_FILELIST_VISIBLE
// and the bar's SaveState/LoadState), so no key is added for them.
inline const String OPT_MERGE20_FILELIST_SEARCH {_T("Merge20/FileListSearch"s)};
inline const String OPT_MERGE20_FILELIST_TAB {_T("Merge20/FileListTab"s)};
inline const String OPT_MERGE20_FILELIST_COLLAPSED {_T("Merge20/FileListCollapsed"s)};
inline const String OPT_MERGE20_FILELIST_SLIM {_T("Merge20/FileListSlim"s)};
// Merge20 (Panel P5f, D-10): the file-list panel column widths,
// saved and restored with the frame (design section 12.7). One
// space-separated string (the folder list's OPT_DIRVIEW_COLUMN_
// WIDTHS shape), nine widths in display order; empty means the
// defaults (SetupColumns). The slim widths are NOT folded into
// this key: while slim is on, the control saves the remembered
// full widths instead (the folder list's D9 guard).
inline const String OPT_MERGE20_FILELIST_COLUMN_WIDTHS {_T("Merge20/FileListColumnWidths"s)};
// Merge20 (best-workflow B3): the panel risk filter (-1 = all risks,
// otherwise static_cast<int>(RiskLevel) of the selected combo item).
// A dedicated key (the panel filter is panel-only: the folder list
// is not filtered, and the H-FILTER deck has no risk dimension, so
// no existing key is reused).
inline const String OPT_MERGE20_FILELIST_RISK_FILTER {_T("Merge20/FileListRiskFilter"s)};
inline const String OPT_MERGE20_FOCUS_DOCK_HEIGHT {_T("Merge20/FocusDockHeight"s)};
inline const String OPT_MERGE20_GREP_HISTORY {_T("Merge20/GrepHistory"s)};

// Merge20 (W1, D1.5; S0-F1 adds version 2): version of the saved
// folder-compare column layout. 0 = before the Merge20 columns
// existed (or never migrated); 1 = the five default-visible
// Merge20 columns have been appended to a pre-existing layout
// once; 2 = the excluded-lines column has been appended as well
// (see DirViewColItems::MigrateMerge20Columns).
inline const String OPT_MERGE20_COLUMN_LAYOUT_VERSION {_T("Merge20/ColumnLayoutVersion"s)};

// Merge20 (Phase 4 D10, design sections 3.11 and 5.2/D10, spec
// section 7): simple-compare threshold for the S4 stage-2 bulk
// classification. When the trimmed-middle n*m of a file pair
// exceeds this, the bulk differ falls back to a positional
// alignment (HTML `lcs`, n*m > 2200000) and the file is marked
// simpleCompare (shown as [Simple] in the list). 0 disables the
// fallback (the LCS table always runs). The range caps the LCS
// table at 10M cells (about 40 MB).
inline const String OPT_MERGE20_SIMPLE_THRESHOLD {_T("Merge20/SimpleThreshold"s)};

/// Substitution Filters
inline const String OPT_SUBSTITUTION_FILTERS_ENABLED {_T("Settings/SubstitutionFiltersEnabled"s)};

// Archive support
inline const String OPT_ARCHIVE_ENABLE {_T("Merge7z/Enable"s)};
inline const String OPT_ARCHIVE_PROBETYPE {_T("Merge7z/ProbeSignature"s)};
inline const String OPT_ARCHIVE_FILTER_INDEX {_T("Merge7z/FilterIndex"s)};

// Patch Creator
inline const String OPT_PATCHCREATOR_PATCH_STYLE {_T("PatchCreator/PatchStyle"s)};
inline const String OPT_PATCHCREATOR_CONTEXT_LINES {_T("PatchCreator/ContextLines"s)};
inline const String OPT_PATCHCREATOR_OPEN_TO_EDITOR {_T("PatchCreator/OpenToEditor"s)};
inline const String OPT_PATCHCREATOR_INCLUDE_CMD_LINE {_T("PatchCreator/IncludeCmdLine"s)};
inline const String OPT_PATCHCREATOR_COPY_TO_CLIPBOARD {_T("PatchCreator/CopyToClipboard"s)};

// Plugins
inline const String OPT_PLUGINS_ENABLED {_T("Settings/PluginsEnabled"s)};
inline const String OPT_PLUGINS_CUSTOM_SETTINGS_LIST {_T("Settings/PluginsCustomSettingsList"s)};
inline const String OPT_PLUGINS_UNPACKER_MODE {_T("Settings/UnpackerMode"s)};
inline const String OPT_PLUGINS_PREDIFFER_MODE {_T("Settings/PredifferMode"s)};
inline const String OPT_PLUGINS_UNPACK_DONT_CHECK_EXTENSION {_T("Plugins/UnpackDontCheckExtension"s)};
inline const String OPT_PLUGINS_OPEN_IN_SAME_FRAME_TYPE {_T("Plugins/OpenInSameFrameType"s)};

// Startup options
inline const String OPT_SHOW_SELECT_FILES_AT_STARTUP {_T("Settings/ShowFileDialog"s)};

// MDI Tab Bar
inline const String OPT_TABBAR_ON_TITLEBAR {_T("Settings/TabBarOnTitleBar"s)};
inline const String OPT_TABBAR_AUTO_MAXWIDTH {_T("Settings/TabBarAutoMaxWidth"s)};

// MRU
inline const String OPT_MRU_MAX {_T("Settings/MRUMax"s)};
// Open view: the recent comparison list is expanded (collapsed by default)
inline const String OPT_SHOW_RECENT_COMPARES {_T("Settings/ShowRecentCompares"s)};

// Experimentals
inline const String OPT_MOUSE_HOOK_ENABLED {_T("Settings/MouseHookEnabled"s)};

// Font options
inline const String OPT_FONT_FILECMP {_T("Font/"s)};
inline const String OPT_FONT_DIRCMP {_T("FontDirCompare/"s)};

inline const String OPT_FONT_USECUSTOM {_T("Specified"s)};
inline const String OPT_FONT_POINTSIZE {_T("PointSize"s)};
inline const String OPT_FONT_HEIGHT {_T("Height"s)};
inline const String OPT_FONT_ESCAPEMENT {_T("Escapement"s)};
inline const String OPT_FONT_ORIENTATION {_T("Orientation"s)};
inline const String OPT_FONT_WEIGHT {_T("Weight"s)};
inline const String OPT_FONT_ITALIC {_T("Italic"s)};
inline const String OPT_FONT_UNDERLINE {_T("Underline"s)};
inline const String OPT_FONT_STRIKEOUT {_T("StrikeOut"s)};
inline const String OPT_FONT_CHARSET {_T("CharSet"s)};
inline const String OPT_FONT_OUTPRECISION {_T("OutPrecision"s)};
inline const String OPT_FONT_CLIPPRECISION {_T("ClipPrecision"s)};
inline const String OPT_FONT_QUALITY {_T("Quality"s)};
inline const String OPT_FONT_PITCHANDFAMILY {_T("PitchAndFamily"s)};
inline const String OPT_FONT_FACENAME {_T("FaceName"s)};
