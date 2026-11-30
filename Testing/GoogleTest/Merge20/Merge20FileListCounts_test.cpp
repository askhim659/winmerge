// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * @file Merge20FileListCounts_test.cpp
 *
 * @brief Merge20 (Panel P5e, D-2) unit tests for the panel count
 * line numbers (Merge20CountFileListRows, design section 12.3
 * P-R6): displayed / checked / unreviewed count over the
 * displayed rows, total over the whole compare. Directory rows
 * are skipped in both lists.
 *
 * This file is ASCII; the module is MFC-free, so these tests run
 * in the UnitTests runner on CI.
 */
#include "pch.h"
#include <gtest/gtest.h>
#include "Merge20/Merge20FileListCounts.h"

namespace
{
	Merge20FileListCountRow FileRow(bool includeInOutput,
		ReviewState reviewState = ReviewState::TODO)
	{
		Merge20FileListCountRow row;
		row.isDirectory = false;
		row.includeInOutput = includeInOutput;
		row.reviewState = reviewState;
		return row;
	}

	Merge20FileListCountRow DirRow()
	{
		Merge20FileListCountRow row;
		row.isDirectory = true;
		return row;
	}
}

TEST(Merge20FileListCounts, NoFilterDisplayedEqualsTotal)
{
	// No filter: every file is displayed, so displayed == total.
	const std::vector<Merge20FileListCountRow> all =
	{
		FileRow(true, ReviewState::DONE),
		FileRow(false, ReviewState::TODO),
		FileRow(true, ReviewState::TODO),
	};
	const Merge20FileListCounts counts = Merge20CountFileListRows(all, all);
	EXPECT_EQ(counts.displayed, 3);
	EXPECT_EQ(counts.total, 3);
	EXPECT_EQ(counts.checked, 2);
	EXPECT_EQ(counts.unreviewed, 2);
}

TEST(Merge20FileListCounts, FilteredDisplayedBelowTotal)
{
	// A tab hides one file: displayed drops, total stays, and
	// checked / unreviewed count within the displayed rows only.
	const std::vector<Merge20FileListCountRow> all =
	{
		FileRow(true, ReviewState::DONE),
		FileRow(true, ReviewState::TODO),
		FileRow(false, ReviewState::HOLD),
	};
	const std::vector<Merge20FileListCountRow> displayed =
	{
		FileRow(true, ReviewState::DONE),
		FileRow(true, ReviewState::TODO),
	};
	const Merge20FileListCounts counts = Merge20CountFileListRows(displayed, all);
	EXPECT_EQ(counts.displayed, 2);
	EXPECT_EQ(counts.total, 3);
	EXPECT_EQ(counts.checked, 2);
	EXPECT_EQ(counts.unreviewed, 1);
}

TEST(Merge20FileListCounts, DirectoriesSkippedInBothLists)
{
	// Directory rows have no output flag: they count in neither
	// list, so a compare of two files under one folder counts 2.
	const std::vector<Merge20FileListCountRow> all =
	{
		DirRow(),
		FileRow(true, ReviewState::TODO),
		FileRow(false, ReviewState::DONE),
	};
	const std::vector<Merge20FileListCountRow> displayed =
	{
		DirRow(),
		FileRow(true, ReviewState::TODO),
	};
	const Merge20FileListCounts counts = Merge20CountFileListRows(displayed, all);
	EXPECT_EQ(counts.displayed, 1);
	EXPECT_EQ(counts.total, 2);
	EXPECT_EQ(counts.checked, 1);
	EXPECT_EQ(counts.unreviewed, 1);
}

TEST(Merge20FileListCounts, EmptyCompareCountsZero)
{
	// No rows at all: every number is 0 (the bar hides the line
	// without a folder document, so this is the empty-compare
	// shape only).
	const Merge20FileListCounts counts = Merge20CountFileListRows({}, {});
	EXPECT_EQ(counts.displayed, 0);
	EXPECT_EQ(counts.total, 0);
	EXPECT_EQ(counts.checked, 0);
	EXPECT_EQ(counts.unreviewed, 0);
}

TEST(Merge20FileListCounts, AllFilteredOutKeepsTotal)
{
	// Every file hidden by the filter: displayed is 0, but the
	// total still shows the size of the compare.
	const std::vector<Merge20FileListCountRow> all =
	{
		FileRow(true, ReviewState::TODO),
		FileRow(false, ReviewState::DONE),
	};
	const Merge20FileListCounts counts = Merge20CountFileListRows({}, all);
	EXPECT_EQ(counts.displayed, 0);
	EXPECT_EQ(counts.total, 2);
	EXPECT_EQ(counts.checked, 0);
	EXPECT_EQ(counts.unreviewed, 0);
}
