// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * @file  Merge20FolderImpact.h
 *
 * @brief Folder-level impact aggregation (Merge20 best-workflow
 * B6, pillar 3, gap analysis section 4.2 B6).
 *
 * B5 shows, for one judged diff, where its changed symbols are
 * used in other files. B6 rolls that up to the folder list: every
 * classified file gets one number, "this file's change may reach
 * this many places in other files", shown in the folder compare
 * list's Impact column (sortable, most-impacted first) and
 * computed in the background at S4 classification time.
 *
 * The aggregation reuses the B5 engine as-is (no accuracy work
 * here): the symbols are the S4 function names stored in
 * Merge20FileState::impactSymbols at classification time, the
 * search is the B5 text search (Merge20ImpactCollector, fed by
 * CMerge20ImpactSearch), and one file's search stops at the same
 * 80-hit cutoff (Merge20ImpactMaxHits). The roll-up below only
 * counts: hits in the finished result, and how many distinct
 * other files they fall in.
 *
 * Precision limit (gap analysis pillar 3 (c), an acceptance
 * condition of B6): this is C++-less text search, not reference
 * analysis. A hit means "the symbol text occurs on this line",
 * which can be a false positive (a comment, a different symbol
 * with the same name) and can miss uses (a use spelled
 * differently). The number is therefore "places where the change
 * may reach", and the display must say so: the column
 * description, and the cell tooltip in the folder list, carry
 * the B5 estimate note (Merge20ImpactEstimateNoteMsgId), never a
 * claim of exact references.
 *
 * Scope: 2-way folder compares only. The symbols come from the
 * S4 classification, and Merge20ClassifyOneDiffResult (like the
 * file classification) is 2-way-only: a 3-way file has no
 * impactSymbols, so it never gets a number and the column stays
 * blank for it. The Impact column itself exists only in the
 * 2-way column table (DirViewColItems.cpp f_cols).
 *
 * Pure module (no MFC, no `_()`): the same code is compiled into
 * WinMergeU and into the GoogleTest runner. The background
 * orchestration (one B5 search per file, chained on a worker
 * thread) lives in Merge20FolderImpactSearch; the column
 * getter/sort live in DirViewColItems.cpp.
 */
#pragma once

#include <limits>
#include <vector>
#include "Merge20/Merge20Impact.h"
#include "Merge20Types.h"

/** @brief Merge20FileState::impactHits value while no impact search has finished for the file. */
constexpr int Merge20FolderImpactNotComputed = -1;

/**
 * @brief Folder-level roll-up of one file's finished impact search.
 * hitCount is capped at Merge20ImpactMaxHits (80) by the B5
 * collector; filesAffected counts distinct other files, so a
 * file used 80 times in one other file reads "80 in 1 file".
 */
struct Merge20FolderImpactSummary
{
	int hitCount = 0; /**< Uses found in other files (0 when the search ran and found nothing). */
	int filesAffected = 0; /**< Distinct other files with at least one use. */
	bool limitReached = false; /**< True when the 80-hit cutoff stopped the scan (the counts may be incomplete). */
};

/**
 * @brief Roll one finished B5 result up to folder level.
 * @param [in] result Finished impact search of one file.
 * @return hitCount = result.hits size, filesAffected = distinct
 *         hit relPaths (case-insensitive, Windows paths),
 *         limitReached passed through.
 */
Merge20FolderImpactSummary Merge20FolderImpactSummarizeResult(const Merge20ImpactResult& result);

/**
 * @brief Whether the file has symbols to aggregate at all.
 * @param [in] state Per-file state (sidecar map).
 * @return True when the file is classified and S4 extracted at
 *         least one symbol for it. Unclassified files, files
 *         whose diff named no symbol, and 3-way files (no
 *         classification) all return false, so they never start
 *         a search and their column stays blank.
 */
bool Merge20FolderImpactHasSymbols(const Merge20FileState& state);

/**
 * @brief Whether the file still needs its impact computed.
 * @param [in] state Per-file state (sidecar map).
 * @return HasSymbols(state) and no finished search yet
 *         (impactHits is Merge20FolderImpactNotComputed) and no
 *         search currently running for it. A finished search is
 *         never recomputed by this check: re-classification
 *         resets impactHits to NotComputed first (CDiffContext::
 *         SetMerge20Classification), so a changed file is
 *         picked up again through the same rule.
 */
bool Merge20FolderImpactNeedsComputation(const Merge20FileState& state);

/**
 * @brief Ascending comparison of two per-file hit counts, for the
 * folder list's Impact column sort (DirViewColItems.cpp).
 * @param [in] lHits Left file's impactHits (-1 = not computed).
 * @param [in] rHits Right file's impactHits (-1 = not computed).
 * @return -1 / 0 / 1 in ascending order. A not-computed file
 *         sorts before every computed file in this ascending
 *         order on purpose: the column's default direction is
 *         descending (defSortUp false, most-impacted first), and
 *         the list flips the sign for descending, so not-computed
 *         files land last in the default view instead of first.
 *         Two not-computed files compare equal (the list's
 *         stable sort keeps their folder order).
 */
int Merge20FolderImpactCompare(int lHits, int rHits);
