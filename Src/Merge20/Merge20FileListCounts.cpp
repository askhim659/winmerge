// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * @file  Merge20FileListCounts.cpp
 *
 * @brief Implementation of the panel count line numbers
 * (Panel P5e, D-2). See Merge20FileListCounts.h for the rules.
 *
 * This file stays ASCII: no Japanese literal is needed here (the
 * count text is composed by the control through _()).
 */
#include "pch.h"
#include "Merge20/Merge20FileListCounts.h"

Merge20FileListCounts Merge20CountFileListRows(
	const std::vector<Merge20FileListCountRow>& displayedRows,
	const std::vector<Merge20FileListCountRow>& allRows)
{
	Merge20FileListCounts counts;
	for (const Merge20FileListCountRow& row : displayedRows)
	{
		if (row.isDirectory)
			continue;
		++counts.displayed;
		if (row.includeInOutput)
			++counts.checked;
		if (row.reviewState == ReviewState::TODO)
			++counts.unreviewed;
	}
	for (const Merge20FileListCountRow& row : allRows)
	{
		if (row.isDirectory)
			continue;
		++counts.total;
	}
	return counts;
}
