// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * @file  Merge20FileListHierarchy.cpp
 *
 * @brief Implementation of the file-list panel hierarchy display
 * helpers (Panel P5d, design section 12.3/12.7). See
 * Merge20FileListHierarchy.h for the rules.
 *
 * This file stays ASCII: no Japanese literal is needed here (all
 * user-visible strings are composed by the control through _()).
 * The fold markers are U+25BE / U+25B8 written as escapes, as in
 * CMerge20FileListCtrl::Refresh().
 */
#include "pch.h"
#include "Merge20/Merge20FileListHierarchy.h"

String Merge20BuildFileListDisplayName(int depth, bool isDirectory, bool hasChildren, bool collapsed, const String& baseName)
{
	String display;
	if (depth > 0)
		display.append(static_cast<size_t>(depth) * kMerge20FileListIndentSpacesPerDepth, _T(' '));
	if (isDirectory && hasChildren)
		display += collapsed ? _T("\x25B8 ") : _T("\x25BE ");
	display += baseName;
	if (isDirectory)
		display += _T("/");
	return display;
}

bool Merge20IsFoldMarkerHit(int clickX, int labelLeft, int indentWidthPx, int markerWidthPx)
{
	const int markerLeft = labelLeft + indentWidthPx;
	return clickX >= markerLeft && clickX < markerLeft + markerWidthPx;
}
