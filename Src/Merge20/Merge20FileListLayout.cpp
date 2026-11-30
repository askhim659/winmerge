// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * @file  Merge20FileListLayout.cpp
 *
 * @brief Implementation of the P5f narrow-width layout decisions
 * (audit D-8 and D-11). See Merge20FileListLayout.h for the rules.
 *
 * This file stays ASCII: no Japanese literal is needed here (all
 * user-visible strings are composed by the bar through _()).
 */
#include "pch.h"
#include "Merge20/Merge20FileListLayout.h"

#include <algorithm>

Merge20FileListButtonLayout Merge20FileListLayoutButtons(int clientWidth,
	const std::vector<int>& widths, int gap)
{
	Merge20FileListButtonLayout layout;
	if (widths.empty())
		return layout;
	int x = 0;
	int row = 0;
	for (size_t i = 0; i < widths.size(); ++i)
	{
		// Wrap exactly when this button would overflow the row it
		// would otherwise join. The first button never wraps: at
		// a width below one button it is clipped, but it stays
		// reachable on row 0 instead of vanishing.
		if (i > 0 && x + widths[i] > clientWidth)
		{
			++row;
			x = 0;
		}
		Merge20FileListButtonPlacement place;
		place.x = x;
		place.row = row;
		layout.buttons.push_back(place);
		x += widths[i] + gap;
	}
	layout.rows = row + 1;
	return layout;
}

int Merge20FileListSearchLabelWidth(int clientWidth)
{
	if (clientWidth <= 0)
		return 0;
	const int third = clientWidth / 3;
	return (std::min)(third, kMerge20FileListSearchLabelMaxWidth);
}

int Merge20FileListTabRowCount(const std::vector<int>& itemTops)
{
	std::vector<int> seen;
	for (const int top : itemTops)
	{
		if (std::find(seen.begin(), seen.end(), top) == seen.end())
			seen.push_back(top);
	}
	return static_cast<int>(seen.size());
}
