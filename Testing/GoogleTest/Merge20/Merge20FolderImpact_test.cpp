// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * @file Merge20FolderImpact_test.cpp
 *
 * @brief Merge20 (best-workflow B6) unit tests for the
 * folder-level impact aggregation.
 *
 * What is fixed here: the roll-up of a finished B5 result (hit
 * count, distinct other files, limit flag); the symbol gate (only
 * classified files with S4 symbols aggregate); the still-to-
 * compute gate (a finished search is not recomputed, a running
 * one is not started twice); and the column sort order (more
 * hits first in the default descending view, not-computed files
 * last). The background chaining (Merge20FolderImpactSearch)
 * adds no counting logic of its own: it feeds finished B5
 * results to the roll-up tested here, so these tests also fix
 * the worker's counting behaviour.
 *
 * This file is ASCII; the pure module is MFC-free, so these tests
 * run in the UnitTests runner on CI.
 */
#include "pch.h"
#include <gtest/gtest.h>
#include "Merge20/Merge20FolderImpact.h"

namespace
{

	Merge20ImpactHit Hit(const wchar_t* relPath)
	{
		Merge20ImpactHit hit;
		hit.symbol = L"calcTax";
		hit.relPath = relPath;
		hit.pane = 1;
		hit.line = 0;
		return hit;
	}

	Merge20ImpactResult ResultWithHits(std::vector<Merge20ImpactHit> hits, bool limitReached = false)
	{
		Merge20ImpactResult result;
		result.symbols = { L"calcTax" };
		result.hits = std::move(hits);
		result.limitReached = limitReached;
		return result;
	}

	Merge20FileState ClassifiedWithSymbols()
	{
		Merge20FileState state;
		state.classified = true;
		state.impactSymbols = { L"calcTax" };
		return state;
	}

} // namespace

TEST(Merge20FolderImpact, SummarizeCountsHitsAndDistinctFiles)
{
	const Merge20FolderImpactSummary summary = Merge20FolderImpactSummarizeResult(
		ResultWithHits({ Hit(L"sub\\a.cpp"), Hit(L"sub\\a.cpp"), Hit(L"sub\\b.cpp") }));
	EXPECT_EQ(summary.hitCount, 3);
	EXPECT_EQ(summary.filesAffected, 2);
	EXPECT_FALSE(summary.limitReached);
}

TEST(Merge20FolderImpact, SummarizeDistinctFilesIgnoresCase)
{
	// Same file spelled with different case is one affected file.
	const Merge20FolderImpactSummary summary = Merge20FolderImpactSummarizeResult(
		ResultWithHits({ Hit(L"Sub\\A.cpp"), Hit(L"sub\\a.cpp") }));
	EXPECT_EQ(summary.hitCount, 2);
	EXPECT_EQ(summary.filesAffected, 1);
}

TEST(Merge20FolderImpact, SummarizeEmptyResultIsZero)
{
	const Merge20FolderImpactSummary summary = Merge20FolderImpactSummarizeResult(ResultWithHits({}));
	EXPECT_EQ(summary.hitCount, 0);
	EXPECT_EQ(summary.filesAffected, 0);
	EXPECT_FALSE(summary.limitReached);
}

TEST(Merge20FolderImpact, SummarizePassesLimitReachedThrough)
{
	const Merge20FolderImpactSummary summary = Merge20FolderImpactSummarizeResult(
		ResultWithHits({ Hit(L"sub\\a.cpp") }, true));
	EXPECT_TRUE(summary.limitReached);
}

TEST(Merge20FolderImpact, HasSymbolsNeedsClassifiedFileWithSymbols)
{
	EXPECT_TRUE(Merge20FolderImpactHasSymbols(ClassifiedWithSymbols()));
	Merge20FileState unclassified;
	unclassified.impactSymbols = { L"calcTax" };
	EXPECT_FALSE(Merge20FolderImpactHasSymbols(unclassified));
	Merge20FileState noSymbols;
	noSymbols.classified = true;
	EXPECT_FALSE(Merge20FolderImpactHasSymbols(noSymbols));
}

TEST(Merge20FolderImpact, NeedsComputationForUncomputedClassifiedFile)
{
	EXPECT_TRUE(Merge20FolderImpactNeedsComputation(ClassifiedWithSymbols()));
}

TEST(Merge20FolderImpact, NeedsComputationFalseWhenComputed)
{
	Merge20FileState state = ClassifiedWithSymbols();
	state.impactHits = 0;
	EXPECT_FALSE(Merge20FolderImpactNeedsComputation(state));
}

TEST(Merge20FolderImpact, NeedsComputationFalseWhenComputing)
{
	Merge20FileState state = ClassifiedWithSymbols();
	state.impactComputing = true;
	EXPECT_FALSE(Merge20FolderImpactNeedsComputation(state));
}

TEST(Merge20FolderImpact, NeedsComputationFalseWithoutSymbols)
{
	Merge20FileState state;
	state.classified = true;
	EXPECT_FALSE(Merge20FolderImpactNeedsComputation(state));
}

TEST(Merge20FolderImpact, CompareAscendingByHitCount)
{
	EXPECT_LT(Merge20FolderImpactCompare(0, 3), 0);
	EXPECT_GT(Merge20FolderImpactCompare(3, 0), 0);
	EXPECT_EQ(Merge20FolderImpactCompare(2, 2), 0);
}

TEST(Merge20FolderImpact, CompareNotComputedSortsBeforeComputedAscending)
{
	// Ascending first: the column's default is descending, so the
	// list's sign flip puts not-computed files last there.
	EXPECT_LT(Merge20FolderImpactCompare(-1, 0), 0);
	EXPECT_GT(Merge20FolderImpactCompare(0, -1), 0);
	EXPECT_EQ(Merge20FolderImpactCompare(-1, -1), 0);
}
