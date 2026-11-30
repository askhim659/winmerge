// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * @file Merge20FileListRefresh_test.cpp
 *
 * @brief Merge20 (Panel P5b, bug 2 / B-3) unit tests for the
 * file-list panel refresh-step decision
 * (Merge20FileListRefreshDecidePlan).
 *
 * The decision pins the B-3 fix: a refresh that runs while the
 * panel bar is still hidden must still rebuild the data (the
 * row cache, the count line, the selection), and only the
 * layout waits for visibility. The attach-time refresh in
 * CMergeEditFrame::RefreshFileListPanel runs while the frame
 * may still be hidden, so the old early return left the list
 * empty after the bar was shown.
 *
 * What is NOT tested here: the on-screen rendering itself (the
 * panel bar and the list control). That stays real-machine
 * unverified, as for the other slices.
 *
 * This file stays ASCII: no Japanese text is needed here.
 */
#include "pch.h"
#include <gtest/gtest.h>
#include "Merge20/Merge20FileListRefresh.h"

TEST(Merge20FileListRefresh, HiddenStillRebuildsData)
{
	// The B-3 regression: hidden must not mean empty.
	const Merge20FileListRefreshPlan plan = Merge20FileListRefreshDecidePlan(false);
	EXPECT_TRUE(plan.rebuildData);
	EXPECT_FALSE(plan.applyLayout);
}

TEST(Merge20FileListRefresh, VisibleRebuildsAndLaysOut)
{
	const Merge20FileListRefreshPlan plan = Merge20FileListRefreshDecidePlan(true);
	EXPECT_TRUE(plan.rebuildData);
	EXPECT_TRUE(plan.applyLayout);
	EXPECT_TRUE(plan.updateHighRiskRemain);
}

// Merge20 (Panel P5f, D-4): a search-only refresh still rebuilds
// the rows, the count line and the selection (the displayed rows
// changed), but it must not recompute the B4 remainder: the
// search filter only hides rows, so the all-files B4 count cannot
// have changed, and the full DirDoc rescan must not run on every
// keystroke.
TEST(Merge20FileListRefresh, SearchSkipsHighRiskRemain)
{
	const Merge20FileListRefreshPlan plan = Merge20FileListRefreshDecidePlan(true, true);
	EXPECT_TRUE(plan.rebuildData);
	EXPECT_TRUE(plan.applyLayout);
	EXPECT_FALSE(plan.updateHighRiskRemain);
}

TEST(Merge20FileListRefresh, SearchWhileHiddenStillRebuildsData)
{
	const Merge20FileListRefreshPlan plan = Merge20FileListRefreshDecidePlan(false, true);
	EXPECT_TRUE(plan.rebuildData);
	EXPECT_FALSE(plan.applyLayout);
	EXPECT_FALSE(plan.updateHighRiskRemain);
}
