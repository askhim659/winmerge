/**
 * @file  Merge20Types.h
 *
 * @brief Shared types for the Merge20 fork (folder compare workflow state).
 *
 * Merge20 (S1, design sections 2.2 and 2.4): review state, action category,
 * risk level and the per-file work state. This header is UI-independent so
 * that later slices (classification, batch approve, CSV, session save) can
 * reuse it without pulling in MFC headers. Display strings for these values
 * live at the call sites via _() so that this file stays ASCII-only.
 */
#pragma once

#include <vector>
#include "UnicodeString.h"

/** @brief Review state of one file (HTML tool REV, spec section 4(b)). */
enum class ReviewState
{
	TODO = 0, /**< Not reviewed yet (initial state of every file) */
	DONE,     /**< Done: safe-merge target */
	HOLD,     /**< On hold */
	SPECIAL,  /**< Needs manual work */
	KEEP      /**< Keep as is */
};

/** @brief Action category (HTML tool ALL_AC, design section 3.1). */
enum class ActionCategory
{
	MERGE_CLEAN_OLD,    /**< Merge needed (missing in new) */
	REVIEW_MIXED,       /**< Review (missing + changed) */
	REVIEW_MOD_ONLY,    /**< Review (modified only) */
	NO_MERGE_NEW_ADD,   /**< New additions only */
	COPY_OLD_FILE,      /**< Old-only file */
	SKIP_NEW_FILE,      /**< New-only file */
	NO_ACTION_IDENTICAL /**< Identical */
};

/** @brief Risk level (design section 3.1). */
enum class RiskLevel
{
	NONE = 0,
	MEDIUM,
	HIGH
};

/**
 * @brief One per-diff judgment in a merge result pane (S8).
 *
 * A snapshot of one MergeResultSegment (see MergeResultPane.h) plus the
 * diff-range identity it belongs to. `state` is the ResultSegmentState
 * ordinal (Common=0, Auto=1, Chosen=2, Unresolved=3, Conflict=4,
 * Edited=5); `op` is the OP_TYPE of the diff range (see DiffList.h).
 * The begin/end line numbers are the real (non-ghost) line numbers of
 * the diff range, used on restore to tell a changed diff from the one
 * that was judged (spec section 6.1). Stored as plain ints so this
 * header stays free of MergeDoc headers.
 */
struct Merge20DiffJudgment
{
	int diffIdx = -1; /**< Index in the diff list */
	int op = 0;       /**< OP_TYPE of the diff range */
	int begin[3] = { -1, -1, -1 }; /**< First real line of the range, per pane */
	int end[3] = { -1, -1, -1 };   /**< Last real line of the range, per pane */
	int state = 0;    /**< ResultSegmentState ordinal */
	std::vector<int> srcPanes; /**< Chosen source panes (0/1/2), in order; empty when unresolved */
	int conclusion = 0; /**< Merge20DiffConclusion ordinal (best-workflow B1): 0 = Undecided, 1 = UseOld, 2 = UseNew, 3 = UseBoth, 4 = Reject, 5 = Keep. Stored separately from state/srcPanes because Keep leaves the segment untouched and Reject on a changed block leaves the conflict display, so the conclusion cannot be derived from the segment alone. */
};

/**
 * @brief Whether two per-diff judgments hold the same snapshot
 * (P5e, D-5): the stash (CDiffContext::SetMerge20DiffJudgments)
 * notifies the file-list panel only when the stored judgments
 * actually changed, so a steady-state stash during a panel
 * refresh cannot re-trigger a refresh. Field-by-field: the
 * begin / end arrays compare element-wise, srcPanes by vector
 * equality.
 */
inline bool Merge20DiffJudgmentEquals(const Merge20DiffJudgment& a, const Merge20DiffJudgment& b)
{
	if (a.diffIdx != b.diffIdx || a.op != b.op || a.state != b.state ||
		a.conclusion != b.conclusion || a.srcPanes != b.srcPanes)
		return false;
	for (int i = 0; i < 3; ++i)
	{
		if (a.begin[i] != b.begin[i] || a.end[i] != b.end[i])
			return false;
	}
	return true;
}

/**
 * @brief One split diff group (D5, design sections 3.8 and 4.2 layer 3).
 *
 * The original diff range a split replaced, plus the number of
 * per-row hunks it became. Stored as plain ints (like
 * Merge20DiffJudgment) so this header stays free of MergeDoc
 * headers and the session JSON module can read and write it. The
 * first per-row hunk keeps the group's real-line starts and
 * apparent start, so the group is found again without an index
 * (indices shift when another group is split or regrouped).
 */
struct Merge20SplitGroup
{
	int op = 0;       /**< OP_TYPE of the original diff range */
	int begin[3] = { -1, -1, -1 }; /**< First real line of the original range, per pane */
	int end[3] = { -1, -1, -1 };   /**< Last real line of the original range, per pane */
	int dbegin = 0;   /**< First apparent (ghost-inclusive) line of the original range */
	int dend = 0;     /**< Last apparent line of the original range */
	int blank[3] = { -1, -1, -1 }; /**< First ghost line per pane (-1 when none) */
	int rows = 0;     /**< Per-row hunks the group was split into (>= 2) */
};

/**
 * @brief Per-file work state kept outside DIFFITEM (design section 2.4).
 *
 * DIFFITEM must not hold GUI work state (see the comment in DiffItem.h),
 * so this struct lives in a sidecar map keyed by relative path
 * (DIFFITEM::getItemRelativePath()). Only `review` is used by S1; the
 * other fields are filled in by later slices (S2: includeInOutput,
 * S4: classified/action/risk/counts/summary, S6/S8: memo, S8:
 * diffJudgments).
 */
struct Merge20FileState
{
	ReviewState review = ReviewState::TODO;
	bool includeInOutput = true; /**< Output checkbox. Initial value depends on the existence category (design section 3.2); S2 sets it. */
	bool classified = false; /**< True once S4 classification ran for this file (file opened in a merge doc). Unopened files show "Not calculated" in the list. */
	ActionCategory action = ActionCategory::NO_ACTION_IDENTICAL;
	RiskLevel risk = RiskLevel::NONE;
	int nMissing = 0;  /**< Missing-in-new (deleted) lines */
	int nModified = 0; /**< Changed lines */
	int nAdded = 0;    /**< Newly added lines */
	int nExcluded = 0; /**< Excluded lines */
	bool simpleCompare = false; /**< True when a simplified fallback compare was used */
	String summary;    /**< Rule-based summary text */
	std::vector<String> impactSymbols; /**< B6: S4-extracted function names (at most 5) changed by this file; the symbols the folder-impact aggregation searches for in other files. Empty for unclassified files, files whose diff named no symbol, and 3-way files (the classification is 2-way-only). Filled at classification time (Merge20ClassifyDoc); not session-persisted, so a restored session re-computes them on the next classification. */
	int impactHits = -1; /**< B6: uses of impactSymbols found in other files (-1 = not computed yet, else 0..80, the B5 per-file cap). Reset to -1 by every re-classification, so a changed file is aggregated again. */
	int impactFiles = 0; /**< B6: distinct other files with at least one use. */
	bool impactComputing = false; /**< B6: an impact search is currently running for this file (the column shows an ellipsis while true). */
	bool impactLimitReached = false; /**< B6: the 80-hit cutoff stopped the search (the counts may be incomplete). */
	String memo;       /**< Audit memo */
	std::vector<Merge20DiffJudgment> diffJudgments; /**< Per-diff judgments of the merge result pane (S8). Empty when the file was never judged in a merge session, or when its merge doc was never opened. */
	std::vector<Merge20SplitGroup> splitGroups; /**< Split diff groups of the merge result pane (D5). Empty when no diff of the file was split. A changed file resets these with the judgments (spec section 6.1). */
	String leftEncoding;  /**< Left-side encoding, for display */
	String rightEncoding; /**< Right-side encoding, for display */
};
