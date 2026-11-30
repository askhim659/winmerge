// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * @file  Merge20FileListLayout.h
 *
 * @brief Narrow-width layout decisions for the persistent
 * file-list panel (Panel P5f, audit D-8 and D-11).
 *
 * Pure module (no MFC, no `_()`): the panel bar
 * (CMerge20FileListBar::LayoutChildren) asks this how the button
 * row, the search label and the filter-tab rows lay out at the
 * bar's current width, and this module answers. The same code is
 * compiled into WinMergeU and into the GoogleTest runner.
 *
 * The decisions (stated here so the bar, the tests and the PR
 * description can never disagree):
 * - Button row (D-8): the four buttons (batch check, expand all,
 *   collapse all, slim view) are 412px wide in one row, so at
 *   280px "Collapse all" and "Slim view" were clipped out of
 *   reach. The buttons now wrap to a second row when the next
 *   button would overflow the client width; the first button
 *   always stays on row 0, even when it alone is wider than the
 *   bar (clipped, but reachable). At the 480px default width the
 *   layout is unchanged (one row).
 * - Search label (D-8): the fixed 160px label left a 0px edit at
 *   the 160px minimum width. The label now takes a third of the
 *   client width, capped at 160px, so the edit keeps room at
 *   every width.
 * - Filter-tab rows (D-11): the eight action-category tabs do not
 *   fit in one row at the 480px default width. The tabs are
 *   multi-line (TCS_MULTILINE) and the row height follows the
 *   rows the tabs actually use: the distinct tops of the tab
 *   item rects, counted here. The bar measures the rects after
 *   placing the control with a provisional height.
 *
 * This file stays ASCII and free of MFC and of the translation
 * macro _(): the same code is compiled into WinMergeU and into
 * the GoogleTest runner (Merge20FileListFilter.h precedent).
 */
#pragma once

#include <vector>

/** @brief Widest the search label ever gets (P2): at the 480px
 * default width the label keeps its 160px, and the edit fills
 * the rest. */
constexpr int kMerge20FileListSearchLabelMaxWidth = 160;

/** @brief One button's place in the button row (P5f, D-8). */
struct Merge20FileListButtonPlacement
{
	int x = 0; /**< Left offset from the row's left edge. */
	int row = 0; /**< Zero-based row (0 = the only row at full width). */
};

/** @brief The button row layout (P5f, D-8): one placement per
 * button, in order, plus the row count. */
struct Merge20FileListButtonLayout
{
	std::vector<Merge20FileListButtonPlacement> buttons; /**< One per input width, in the same order. */
	int rows = 0; /**< Rows used (0 when there are no buttons). */
};

/**
 * @brief Lay the button row out, wrapping when the next button
 * would overflow.
 * @param [in] clientWidth Client width of the bar (the row's
 *             available width).
 * @param [in] widths Button widths, in display order.
 * @param [in] gap Gap between two buttons on the same row.
 * @return One placement per button, in order, and the row count.
 *         The first button always stays on row 0; a button wraps
 *         to a new row exactly when it would overflow the row it
 *         would otherwise join.
 */
Merge20FileListButtonLayout Merge20FileListLayoutButtons(int clientWidth,
	const std::vector<int>& widths, int gap);

/**
 * @brief Width of the search label at this bar width (P5f, D-8).
 * @param [in] clientWidth Client width of the bar.
 * @return A third of the client width, capped at
 *         kMerge20FileListSearchLabelMaxWidth; 0 when the bar has
 *         no width.
 */
int Merge20FileListSearchLabelWidth(int clientWidth);

/**
 * @brief Rows the filter tabs use (P5f, D-11), from the tops of
 * their item rects.
 * @param [in] itemTops Top of every tab item rect, in tab order
 *             (CTabCtrl::GetItemRect).
 * @return The number of distinct tops (0 when there are no tabs).
 */
int Merge20FileListTabRowCount(const std::vector<int>& itemTops);
