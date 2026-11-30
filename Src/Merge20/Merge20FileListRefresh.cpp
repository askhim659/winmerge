// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * @file  Merge20FileListRefresh.cpp
 *
 * @brief Implementation of the P5b refresh-step decision.
 *
 * One rule, no special cases: the data rebuild never depends
 * on visibility, the layout does. A hidden bar still rebuilds
 * its rows, so the first refresh after the panel attaches (while
 * the frame may still be hidden) already fills the list; when
 * the bar is shown, only the layout is left to apply.
 *
 * This file stays ASCII: no Japanese literal is needed here (the
 * panel texts are composed by the bar through `_()`).
 */
#include "pch.h"
#include "Merge20/Merge20FileListRefresh.h"

Merge20FileListRefreshPlan Merge20FileListRefreshDecidePlan(bool barVisible, bool searchChanged /*= false*/)
{
	Merge20FileListRefreshPlan plan;
	plan.rebuildData = true;
	plan.applyLayout = barVisible;
	// Merge20 (Panel P5f, D-4): a search-only refresh rebuilds the
	// rows, the count line and the selection, but skips the B4
	// remainder recompute. The B4 count walks every DIFFITEM
	// (CDirDoc::GetMerge20CloseWarnCounts), while the search filter
	// only hides rows: it cannot change the all-files count, so
	// rescanning it on every keystroke is pure cost.
	plan.updateHighRiskRemain = !searchChanged;
	return plan;
}
