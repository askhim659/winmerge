// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * @file  Merge20FolderImpact.cpp
 *
 * @brief Implementation of the folder-level impact aggregation
 * (Merge20 best-workflow B6).
 *
 * Only counting lives here: the roll-up of a finished B5 result
 * (hits, distinct files), the "does this file have symbols"
 * gate, the "does it still need computing" gate, and the column
 * sort comparison. The search itself is B5's (Merge20Impact
 * collector + CMerge20ImpactSearch), the per-file state lives in
 * Merge20FileState, and the background chaining lives in
 * Merge20FolderImpactSearch.
 *
 * This file stays ASCII: no Japanese literal is needed here (the
 * column header, description and tooltip are rendered through
 * `_()` by the folder list).
 */
#include "pch.h"
#include <algorithm>
#include <cwctype>
#include <set>
#include "Merge20/Merge20FolderImpact.h"

namespace
{

/** @brief Lower-case one path for the distinct-file count (Windows paths are case-insensitive). */
String LowerPath(const String& path)
{
	String lowered = path;
	for (size_t i = 0; i < lowered.size(); ++i)
		lowered[i] = std::towlower(lowered[i]);
	return lowered;
}

} // namespace

Merge20FolderImpactSummary Merge20FolderImpactSummarizeResult(const Merge20ImpactResult& result)
{
	Merge20FolderImpactSummary summary;
	summary.hitCount = static_cast<int>(result.hits.size());
	std::set<String> files;
	for (const Merge20ImpactHit& hit : result.hits)
		files.insert(LowerPath(hit.relPath));
	summary.filesAffected = static_cast<int>(files.size());
	summary.limitReached = result.limitReached;
	return summary;
}

bool Merge20FolderImpactHasSymbols(const Merge20FileState& state)
{
	return state.classified && !state.impactSymbols.empty();
}

bool Merge20FolderImpactNeedsComputation(const Merge20FileState& state)
{
	return Merge20FolderImpactHasSymbols(state) &&
		state.impactHits == Merge20FolderImpactNotComputed && !state.impactComputing;
}

int Merge20FolderImpactCompare(int lHits, int rHits)
{
	// Not-computed sorts before computed in ascending order (see
	// the header): the column's default is descending, so the
	// list's sign flip puts not-computed files last there.
	const int l = lHits < 0 ? (std::numeric_limits<int>::min)() : lHits;
	const int r = rHits < 0 ? (std::numeric_limits<int>::min)() : rHits;
	if (l == r)
		return 0;
	return l < r ? -1 : 1;
}
