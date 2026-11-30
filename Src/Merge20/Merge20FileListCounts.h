// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * @file  Merge20FileListCounts.h
 *
 * @brief Count line numbers for the persistent file-list panel
 * (Panel P5e, D-2, design section 12.3 P-R6).
 *
 * Pure module (no MFC, no `_()`): the panel's count line shows
 * the displayed files against the whole compare ("N displayed
 * (of M total)"), while the B4 remainder line (Merge20FileListBar)
 * counts over the whole compare. The two denominators differ by
 * design -- the count line is filtered, B4 is not -- so the
 * numbers must come from one place each, and the count line must
 * carry both its own numerator and denominator. This module owns
 * the counting; the control (CMerge20FileListCtrl) formats the
 * text through `_()` from the result.
 *
 * Rules:
 * - displayed: file rows in the displayed (filtered) list.
 *   Directory rows have no output flag and are not counted.
 * - total: file rows in the whole compare (the unfiltered list),
 *   directories excluded the same way.
 * - checked / unreviewed: counted within the displayed rows
 *   only (the S3 rule: checked = output flag on, unreviewed =
 *   review state TODO), so they always add up against the
 *   displayed number, never against the total.
 *
 * This file stays ASCII and free of MFC and of the translation
 * macro _(): the same code is compiled into WinMergeU and into
 * the GoogleTest runner (Merge20Classify.h precedent).
 */
#pragma once

#include <vector>
#include "Merge20/Merge20Types.h"

/** @brief One panel row, reduced to what the count line needs. */
struct Merge20FileListCountRow
{
	bool isDirectory = false; /**< Directory rows have no output flag and are not counted */
	bool includeInOutput = false; /**< Counted as checked (S3 rule) */
	ReviewState reviewState = ReviewState::TODO; /**< TODO counts as unreviewed */
};

/** @brief The four numbers of the panel count line (P5e, D-2). */
struct Merge20FileListCounts
{
	int displayed = 0; /**< Displayed file rows (after search / tab / collapse) */
	int total = 0; /**< File rows in the whole compare (before filtering) */
	int checked = 0; /**< Displayed files with the output flag on */
	int unreviewed = 0; /**< Displayed files with review state TODO */
};

/**
 * @brief Count the panel count line numbers.
 * @param [in] displayedRows Displayed rows, in compare order
 *             (CMerge20FileListCtrl::m_rows).
 * @param [in] allRows All rows, in compare order, before search /
 *             tab / collapse (CMerge20FileListCtrl::m_allRows).
 * @return displayed / checked / unreviewed over displayedRows,
 *         total over allRows; directory rows skipped in both.
 */
Merge20FileListCounts Merge20CountFileListRows(
	const std::vector<Merge20FileListCountRow>& displayedRows,
	const std::vector<Merge20FileListCountRow>& allRows);
