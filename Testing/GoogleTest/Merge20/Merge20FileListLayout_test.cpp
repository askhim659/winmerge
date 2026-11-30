// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * @file Merge20FileListLayout_test.cpp
 *
 * @brief Merge20 (Panel P5f, audit D-8 and D-11) unit tests for
 * the narrow-width layout decisions
 * (Merge20FileListLayoutButtons /
 * Merge20FileListSearchLabelWidth / Merge20FileListTabRowCount).
 *
 * The expected values are the ground truth from the audit: the
 * four button widths are 110 / 90 / 110 / 90 with a 4px gap
 * (412px in one row), the search label is 160px at the 480px
 * default width, and the eight filter tabs do not fit in one row
 * at 480px.
 *
 * What is NOT tested here: the on-screen rendering itself (the
 * panel bar and the tab control). That stays real-machine
 * unverified, as for the other slices.
 *
 * This file stays ASCII; the module is MFC-free, so these tests
 * run in the UnitTests runner on CI.
 */
#include "pch.h"
#include <gtest/gtest.h>
#include "Merge20/Merge20FileListLayout.h"

namespace
{
	// The four button widths of the panel button row, in display
	// order: batch check, expand all, collapse all, slim view.
	const std::vector<int> ButtonWidths = { 110, 90, 110, 90 };
	const int ButtonGap = 4;
} // namespace

TEST(Merge20FileListLayout, ButtonsFitInOneRowAtDefaultWidth)
{
	// 480px default width: 110 + 4 + 90 + 4 + 110 + 4 + 90 = 412,
	// so all four buttons stay on row 0, exactly as before.
	const Merge20FileListButtonLayout layout =
		Merge20FileListLayoutButtons(480, ButtonWidths, ButtonGap);
	ASSERT_EQ(layout.buttons.size(), ButtonWidths.size());
	EXPECT_EQ(layout.rows, 1);
	EXPECT_EQ(layout.buttons[0].x, 0);
	EXPECT_EQ(layout.buttons[0].row, 0);
	EXPECT_EQ(layout.buttons[1].x, 114);
	EXPECT_EQ(layout.buttons[1].row, 0);
	EXPECT_EQ(layout.buttons[2].x, 208);
	EXPECT_EQ(layout.buttons[2].row, 0);
	EXPECT_EQ(layout.buttons[3].x, 322);
	EXPECT_EQ(layout.buttons[3].row, 0);
}

TEST(Merge20FileListLayout, ButtonsFitExactlyAt412)
{
	// Exactly 412px: the row still holds all four buttons.
	const Merge20FileListButtonLayout layout =
		Merge20FileListLayoutButtons(412, ButtonWidths, ButtonGap);
	EXPECT_EQ(layout.rows, 1);
}

TEST(Merge20FileListLayout, ButtonsWrapAt280)
{
	// The audit's 280px case: batch + expand fit on row 0
	// (110 + 4 + 90 = 204), collapse (204 + 4 + 110 = 318 > 280)
	// wraps to row 1, and slim joins it there (110 + 4 + 90 =
	// 204). Nothing is clipped away.
	const Merge20FileListButtonLayout layout =
		Merge20FileListLayoutButtons(280, ButtonWidths, ButtonGap);
	ASSERT_EQ(layout.buttons.size(), ButtonWidths.size());
	EXPECT_EQ(layout.rows, 2);
	EXPECT_EQ(layout.buttons[0].x, 0);
	EXPECT_EQ(layout.buttons[0].row, 0);
	EXPECT_EQ(layout.buttons[1].x, 114);
	EXPECT_EQ(layout.buttons[1].row, 0);
	EXPECT_EQ(layout.buttons[2].x, 0);
	EXPECT_EQ(layout.buttons[2].row, 1);
	EXPECT_EQ(layout.buttons[3].x, 114);
	EXPECT_EQ(layout.buttons[3].row, 1);
}

TEST(Merge20FileListLayout, ButtonsWrapOnePerRowAtMinimumWidth)
{
	// The audit's 160px minimum width: no two buttons share a
	// row (110 + 4 + 90 = 204 > 160), so each button gets its own
	// row, and all four stay reachable.
	const Merge20FileListButtonLayout layout =
		Merge20FileListLayoutButtons(160, ButtonWidths, ButtonGap);
	ASSERT_EQ(layout.buttons.size(), ButtonWidths.size());
	EXPECT_EQ(layout.rows, 4);
	for (size_t i = 0; i < layout.buttons.size(); ++i)
	{
		EXPECT_EQ(layout.buttons[i].x, 0) << "button " << i;
		EXPECT_EQ(layout.buttons[i].row, static_cast<int>(i)) << "button " << i;
	}
}

TEST(Merge20FileListLayout, FirstButtonNeverWraps)
{
	// A single button wider than the bar stays on row 0,
	// clipped but reachable, instead of vanishing.
	const Merge20FileListButtonLayout layout =
		Merge20FileListLayoutButtons(100, { 200 }, ButtonGap);
	ASSERT_EQ(layout.buttons.size(), 1u);
	EXPECT_EQ(layout.rows, 1);
	EXPECT_EQ(layout.buttons[0].x, 0);
	EXPECT_EQ(layout.buttons[0].row, 0);
}

TEST(Merge20FileListLayout, NoButtonsNoRows)
{
	const Merge20FileListButtonLayout layout =
		Merge20FileListLayoutButtons(480, {}, ButtonGap);
	EXPECT_TRUE(layout.buttons.empty());
	EXPECT_EQ(layout.rows, 0);
}

TEST(Merge20FileListLayout, SearchLabelKeeps160AtDefaultWidth)
{
	EXPECT_EQ(Merge20FileListSearchLabelWidth(480), 160);
	EXPECT_EQ(Merge20FileListSearchLabelWidth(800), 160);
}

TEST(Merge20FileListLayout, SearchLabelShrinksWithWidth)
{
	// A third of the width, capped at 160: at 280px the label is
	// 93px (edit 183px), at the 160px minimum it is 53px (edit
	// 103px) instead of the old 0px edit.
	EXPECT_EQ(Merge20FileListSearchLabelWidth(280), 93);
	EXPECT_EQ(Merge20FileListSearchLabelWidth(160), 53);
}

TEST(Merge20FileListLayout, SearchLabelZeroWithoutWidth)
{
	EXPECT_EQ(Merge20FileListSearchLabelWidth(0), 0);
	EXPECT_EQ(Merge20FileListSearchLabelWidth(-10), 0);
}

TEST(Merge20FileListLayout, TabRowCountCountsDistinctTops)
{
	EXPECT_EQ(Merge20FileListTabRowCount({}), 0);
	EXPECT_EQ(Merge20FileListTabRowCount({ 0 }), 1);
	EXPECT_EQ(Merge20FileListTabRowCount({ 0, 0, 0 }), 1);
	EXPECT_EQ(Merge20FileListTabRowCount({ 0, 26, 0, 26 }), 2);
	EXPECT_EQ(Merge20FileListTabRowCount({ 0, 26, 52 }), 3);
	// Tops in any order: the count is the distinct rows, not the
	// runs.
	EXPECT_EQ(Merge20FileListTabRowCount({ 26, 0, 26, 0 }), 2);
}
