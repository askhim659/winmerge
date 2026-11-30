// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * @file  Merge20OpenCheck.h
 *
 * @brief Open-success check for the panel's move-to-file (Merge20
 * panel bug 2, P5c).
 *
 * Pure module (no MFC, no `_()`): the same code is compiled into
 * WinMergeU and into the GoogleTest runner.
 *
 * The panel's row click replaces the current file compare in place
 * (CDirDoc::Merge20MoveToFile). The old code closed the current
 * compare before opening the target, so a failed open left no
 * compare window at all. The fix opens the target first and only
 * closes the current compare once the open is proven: the proof
 * is that an open merge doc shows the target folder item, decided
 * by DocPathsMatchItem below (the pane-wise path rule formerly
 * inline in CDirDoc::Merge20DocMatchesItem).
 */
#pragma once

#include "PathContext.h"

namespace Merge20OpenCheck
{
/**
 * @brief True when the paths of an open merge doc show the folder
 * item whose compare paths are given. One pane matches when the
 * paths are equal, or when the compare path is the NUL device (a
 * side missing from the folder compare: CDiffContext::
 * GetComparePaths uses it) and the doc stores an empty path there
 * (CDirView::Open leaves the FileLocation unset for a missing
 * file). A single pane path identifies the item inside one folder
 * compare, but every pane is checked so a doc opened on its own
 * (or on renamed files) never matches by accident.
 */
bool DocPathsMatchItem(const PathContext& docPaths, const PathContext& cmpPaths);
} // namespace Merge20OpenCheck
