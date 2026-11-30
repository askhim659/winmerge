// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * @file Merge20FileListHierarchy_test.cpp
 *
 * @brief Merge20 (Panel P5d) unit tests for the file-list panel
 * hierarchy display (Merge20BuildFileListDisplayName and
 * Merge20IsFoldMarkerHit, design section 12.3/12.7): depth indent,
 * fold markers on directories with children, the "/" folder mark
 * on every directory row (including childless ones), and the
 * single-click fold-marker hit test.
 *
 * This file is ASCII; the module is MFC-free, so these tests run
 * in the UnitTests runner on CI.
 */
#include "pch.h"
#include <gtest/gtest.h>
#include "Merge20/Merge20FileListHierarchy.h"

TEST(Merge20FileListHierarchy, RootFileHasNoIndent)
{
	EXPECT_EQ(Merge20BuildFileListDisplayName(0, false, false, false, L"a.txt"), L"a.txt");
}

TEST(Merge20FileListHierarchy, NestedFileIsIndentedTwoSpacesPerDepth)
{
	EXPECT_EQ(Merge20BuildFileListDisplayName(1, false, false, false, L"a.txt"), L"  a.txt");
	EXPECT_EQ(Merge20BuildFileListDisplayName(3, false, false, false, L"a.txt"), L"      a.txt");
}

TEST(Merge20FileListHierarchy, NegativeDepthIsTreatedAsRoot)
{
	EXPECT_EQ(Merge20BuildFileListDisplayName(-1, false, false, false, L"a.txt"), L"a.txt");
}

TEST(Merge20FileListHierarchy, DirectoryWithChildrenShowsFoldMarker)
{
	EXPECT_EQ(Merge20BuildFileListDisplayName(0, true, true, false, L"sub"), L"\x25BE sub/");
	EXPECT_EQ(Merge20BuildFileListDisplayName(0, true, true, true, L"sub"), L"\x25B8 sub/");
}

TEST(Merge20FileListHierarchy, DirectoryWithChildrenIsIndentedBeforeMarker)
{
	EXPECT_EQ(Merge20BuildFileListDisplayName(2, true, true, false, L"sub"), L"    \x25BE sub/");
}

TEST(Merge20FileListHierarchy, ChildlessDirectoryGetsSlashMarkOnly)
{
	EXPECT_EQ(Merge20BuildFileListDisplayName(1, true, false, false, L"empty"), L"  empty/");
}

TEST(Merge20FileListHierarchy, FileNeverGetsSlashMark)
{
	EXPECT_EQ(Merge20BuildFileListDisplayName(2, false, false, false, L"a.txt"), L"    a.txt");
}

TEST(Merge20FileListHierarchy, MarkerHitInsideMarkerZone)
{
	// Label starts at 48, indent is 8px, marker is 12px wide:
	// the marker zone is [56, 68).
	EXPECT_TRUE(Merge20IsFoldMarkerHit(56, 48, 8, 12));
	EXPECT_TRUE(Merge20IsFoldMarkerHit(67, 48, 8, 12));
}

TEST(Merge20FileListHierarchy, MarkerHitMissesOutsideMarkerZone)
{
	EXPECT_FALSE(Merge20IsFoldMarkerHit(55, 48, 8, 12));
	EXPECT_FALSE(Merge20IsFoldMarkerHit(68, 48, 8, 12));
	EXPECT_FALSE(Merge20IsFoldMarkerHit(40, 48, 8, 12));
}

TEST(Merge20FileListHierarchy, MarkerHitAtRootHasNoIndent)
{
	EXPECT_TRUE(Merge20IsFoldMarkerHit(48, 48, 0, 12));
	EXPECT_FALSE(Merge20IsFoldMarkerHit(60, 48, 0, 12));
}
