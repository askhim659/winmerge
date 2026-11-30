// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * @file  Merge20FileListSelect.cpp
 *
 * @brief Implementation of the P5f selection-scroll decision
 * (audit D-7). See Merge20FileListSelect.h for the rule.
 *
 * This file stays ASCII: no Japanese literal is needed here (all
 * user-visible strings are composed by the bar through _()).
 */
#include "pch.h"
#include "Merge20/Merge20FileListSelect.h"

bool Merge20FileListSelectNeedsEnsureVisible(const String& selectedRelPath, const String& targetRelPath)
{
	if (targetRelPath.empty())
		return false;
	return targetRelPath != selectedRelPath;
}
