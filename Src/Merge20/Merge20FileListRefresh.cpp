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

Merge20FileListRefreshPlan Merge20FileListRefreshDecidePlan(bool barVisible)
{
	Merge20FileListRefreshPlan plan;
	plan.rebuildData = true;
	plan.applyLayout = barVisible;
	return plan;
}
