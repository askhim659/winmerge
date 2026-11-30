// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * @file  Merge20FileListRefresh.h
 *
 * @brief Refresh-step decision for the file-list panel bar
 * (Merge20 Panel P5b, bug 2 / B-3).
 *
 * Pure module (no MFC, no `_()`): the panel bar
 * (CMerge20FileListBar::Refresh) asks this on every refresh
 * which steps run, and this module answers. The same code is
 * compiled into WinMergeU and into the GoogleTest runner.
 *
 * The decision (stated here so the bar, the tests and the PR
 * description can never disagree; investigation-bug2 B-3):
 * - the data rebuild always runs, visible or not: the row cache
 *   (m_rows, SetItemCount), the count line text and the
 *   current-file selection. A refresh that ran while the bar was
 *   still hidden used to return early, so the rows stayed empty
 *   (the old "No folder comparison" state) even after the bar
 *   was shown: the attach-time refresh in
 *   CMergeEditFrame::RefreshFileListPanel runs while the frame
 *   may still be hidden, during activation.
 * - the layout steps run only while the bar is visible: showing
 *   or hiding the child controls (search row, filter tabs,
 *   buttons, count line, list, empty label) and LayoutChildren.
 *   They are pointless while hidden, and LayoutChildren on a
 *   hidden bar would lay out against a zero-size client area.
 *   The next visible refresh applies them; showing the bar goes
 *   through OnBarCheck, which refreshes again.
 */
#pragma once

/**
 * @brief The outcome of one refresh-step decision (P5b).
 */
struct Merge20FileListRefreshPlan
{
	bool rebuildData = false; /**< Rebuild the rows, the count text and the selection. Always true. */
	bool applyLayout = false; /**< Show/hide the child controls and lay them out. True exactly while the bar is visible. */
};

/**
 * @brief Decide which refresh steps run.
 * @param [in] barVisible Whether the panel bar is currently visible (CWnd::IsWindowVisible).
 * @return The refresh plan; rebuildData is always true.
 */
Merge20FileListRefreshPlan Merge20FileListRefreshDecidePlan(bool barVisible);
