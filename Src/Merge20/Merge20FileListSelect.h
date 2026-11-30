// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * @file  Merge20FileListSelect.h
 *
 * @brief Selection-scroll decision for the persistent file-list
 * panel (Panel P5f, audit D-7).
 *
 * Pure module (no MFC, no `_()`): the list control
 * (CMerge20FileListCtrl::SelectRowByRelPath) asks this whether
 * re-selecting a row should scroll it into view, and this module
 * answers. The same code is compiled into WinMergeU and into the
 * GoogleTest runner.
 *
 * The decision (stated here so the control, the tests and the PR
 * description can never disagree; audit D-7): the selection is
 * re-applied by relative path after every Refresh(), so the panel
 * selection follows file moves in the compare window. Scrolling
 * into view is needed exactly when the selected file changes:
 * when the row is already the selected file, scrolling would yank
 * the view back to it on every Refresh() (a notification, a
 * search keystroke, a frame activation), even though the user
 * deliberately scrolled elsewhere. A selection that changes (a
 * file move, an activation on another file, or a first selection
 * after none) still scrolls into view; clearing the selection
 * (a filtered-out or removed file) never scrolls.
 *
 * This file stays ASCII and free of MFC and of the translation
 * macro _(): the same code is compiled into WinMergeU and into
 * the GoogleTest runner (Merge20FileListFilter.h precedent).
 */
#pragma once

#include "UnicodeString.h"

/**
 * @brief True when re-selecting a row should scroll it into view.
 * @param [in] selectedRelPath Relative path of the row the list
 *             currently has selected (empty when nothing is
 *             selected).
 * @param [in] targetRelPath Relative path of the row about to be
 *             selected (empty when the selection is being cleared:
 *             never scrolls).
 * @return True exactly when the target is a file and differs from
 *         the currently selected file.
 */
bool Merge20FileListSelectNeedsEnsureVisible(const String& selectedRelPath, const String& targetRelPath);
