// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * @file Merge20FileListSelect_test.cpp
 *
 * @brief Merge20 (Panel P5f, audit D-7) unit tests for the
 * selection-scroll decision
 * (Merge20FileListSelectNeedsEnsureVisible).
 *
 * The decision pins the D-7 fix: re-selecting the file the
 * compare window already shows must not scroll the panel back
 * to it on every Refresh(), while a selection that genuinely
 * changes (a file move, an activation on another file, or a
 * first selection) still scrolls into view.
 *
 * What is NOT tested here: the on-screen scrolling itself (the
 * list control). That stays real-machine unverified, as for the
 * other slices.
 *
 * This file stays ASCII; the module is MFC-free, so these tests
 * run in the UnitTests runner on CI.
 */
#include "pch.h"
#include <gtest/gtest.h>
#include "Merge20/Merge20FileListSelect.h"

TEST(Merge20FileListSelect, SameFileDoesNotScroll)
{
	// The D-7 regression: Refresh() re-selects the file already
	// shown, and the panel must not yank the scroll back to it.
	EXPECT_FALSE(Merge20FileListSelectNeedsEnsureVisible(_T("a.txt"), _T("a.txt")));
}

TEST(Merge20FileListSelect, DifferentFileScrolls)
{
	// A file move or an activation on another file: the selection
	// genuinely changes, so the new file scrolls into view.
	EXPECT_TRUE(Merge20FileListSelectNeedsEnsureVisible(_T("a.txt"), _T("b.txt")));
}

TEST(Merge20FileListSelect, FirstSelectionScrolls)
{
	// Nothing selected yet: the first selection scrolls into view.
	EXPECT_TRUE(Merge20FileListSelectNeedsEnsureVisible(_T(""), _T("a.txt")));
}

TEST(Merge20FileListSelect, ClearingSelectionNeverScrolls)
{
	// A filtered-out or removed file clears the selection: there
	// is no row to scroll to.
	EXPECT_FALSE(Merge20FileListSelectNeedsEnsureVisible(_T("a.txt"), _T("")));
	EXPECT_FALSE(Merge20FileListSelectNeedsEnsureVisible(_T(""), _T("")));
}
