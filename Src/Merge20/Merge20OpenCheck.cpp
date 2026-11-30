// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * @file  Merge20OpenCheck.cpp
 *
 * @brief Implementation of the open-success check (Merge20 panel
 * bug 2, P5c).
 *
 * Pure module: no MFC, no `_()`, ASCII only.
 */
#include "pch.h"
#include "Merge20/Merge20OpenCheck.h"
#include "paths.h"

namespace Merge20OpenCheck
{
bool DocPathsMatchItem(const PathContext& docPaths, const PathContext& cmpPaths)
{
	if (docPaths.GetSize() != cmpPaths.GetSize())
		return false;
	for (int i = 0; i < cmpPaths.GetSize(); ++i)
	{
		const String docPath = docPaths[i];
		const String cmpPath = cmpPaths[i];
		if (docPath == cmpPath)
			continue;
		if (cmpPath == paths::NATIVE_NULL_DEVICE_NAME && docPath.empty())
			continue;
		return false;
	}
	return true;
}
} // namespace Merge20OpenCheck
