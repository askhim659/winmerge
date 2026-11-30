// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * @file Merge20OpenCheck_test.cpp
 *
 * @brief Merge20 (panel bug 2, P5c) unit tests for the open-success
 * check: an open merge doc shows a folder item when every pane
 * path matches, with the NUL-device rule for a missing side.
 *
 * The check is what lets CDirDoc::Merge20MoveToFile close the
 * current compare only after the replacement is proven open: the
 * open-first order is only safe when this predicate cannot mistake
 * another doc (or a failed load, which leaves no doc) for the
 * target.
 *
 * This file is ASCII; the pure module is MFC-free, so these tests
 * run in the UnitTests runner on CI.
 */
#include "pch.h"
#include <gtest/gtest.h>
#include "Merge20/Merge20OpenCheck.h"
#include "paths.h"

TEST(Merge20OpenCheck, ExactTwoPaneMatch)
{
	const PathContext doc(_T("C:\\old\\a.txt"), _T("C:\\new\\a.txt"));
	const PathContext cmp(_T("C:\\old\\a.txt"), _T("C:\\new\\a.txt"));
	EXPECT_TRUE(Merge20OpenCheck::DocPathsMatchItem(doc, cmp));
}

TEST(Merge20OpenCheck, MissingSideMatchesNulDevice)
{
	// Old-only file: the compare path is the NUL device on the new
	// side, and the doc stores an empty path there.
	const PathContext doc(_T("C:\\old\\a.txt"), _T(""));
	const PathContext cmp(_T("C:\\old\\a.txt"), paths::NATIVE_NULL_DEVICE_NAME);
	EXPECT_TRUE(Merge20OpenCheck::DocPathsMatchItem(doc, cmp));
}

TEST(Merge20OpenCheck, MissingSideNeedsEmptyDocPath)
{
	// The NUL-device rule only excuses an empty doc path: a doc
	// showing a real file on that side is a different file.
	const PathContext doc(_T("C:\\old\\a.txt"), _T("C:\\new\\b.txt"));
	const PathContext cmp(_T("C:\\old\\a.txt"), paths::NATIVE_NULL_DEVICE_NAME);
	EXPECT_FALSE(Merge20OpenCheck::DocPathsMatchItem(doc, cmp));
}

TEST(Merge20OpenCheck, DifferentFileDoesNotMatch)
{
	const PathContext doc(_T("C:\\old\\a.txt"), _T("C:\\new\\a.txt"));
	const PathContext cmp(_T("C:\\old\\b.txt"), _T("C:\\new\\b.txt"));
	EXPECT_FALSE(Merge20OpenCheck::DocPathsMatchItem(doc, cmp));
}

TEST(Merge20OpenCheck, OnePaneDifferentDoesNotMatch)
{
	// A single pane path identifies the item, but every pane is
	// checked so a doc opened on its own never matches by accident.
	const PathContext doc(_T("C:\\old\\a.txt"), _T("C:\\new\\a.txt"));
	const PathContext cmp(_T("C:\\old\\a.txt"), _T("C:\\new\\other.txt"));
	EXPECT_FALSE(Merge20OpenCheck::DocPathsMatchItem(doc, cmp));
}

TEST(Merge20OpenCheck, SwappedPanesDoNotMatch)
{
	const PathContext doc(_T("C:\\old\\a.txt"), _T("C:\\new\\a.txt"));
	const PathContext cmp(_T("C:\\new\\a.txt"), _T("C:\\old\\a.txt"));
	EXPECT_FALSE(Merge20OpenCheck::DocPathsMatchItem(doc, cmp));
}

TEST(Merge20OpenCheck, PaneCountMismatchDoesNotMatch)
{
	const PathContext doc(_T("C:\\old\\a.txt"));
	const PathContext cmp(_T("C:\\old\\a.txt"), _T("C:\\new\\a.txt"));
	EXPECT_FALSE(Merge20OpenCheck::DocPathsMatchItem(doc, cmp));
}
