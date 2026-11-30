// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * @file  Merge20FileListFilter.cpp
 *
 * @brief Implementation of the file-list panel visibility decision
 * (Panel P2, design section 12.7). See Merge20FileListFilter.h for
 * the rules.
 *
 * The decision is one forward pass plus a directory fix-up:
 * - The forward pass walks the depth-first rows, tracking the
 *   directory ancestors on a stack (a row belongs to the
 *   directories on the stack) and the depth below which a
 *   collapsed directory hides its descendants. A visible file
 *   marks every ancestor directory as "has a visible file"; a
 *   file that matches the filters (ignoring collapse) marks
 *   them as "has a matching file" too.
 * - A directory row is then visible when it matched the search
 *   itself, or when it has a visible file descendant. Without a
 *   search string only the matching-file test applies, so a
 *   folder whose files are all filtered out by the tabs hides
 *   (P5e, D-1); the match ignores collapse, so a folded folder
 *   stays as the container of its matching files. The stack
 *   marks ancestors transitively, so a folder whose only visible
 *   file sits two levels down stays visible too.
 *
 * This file stays ASCII: no Japanese literal is needed here (all
 * user-visible strings are composed by the bar through _()).
 */
#include "pch.h"
#include "Merge20/Merge20FileListFilter.h"

std::vector<bool> Merge20ComputeFileListVisibility(
	const std::vector<Merge20FileListFilterRow>& rows,
	const String& searchText,
	int actionFilter,
	int riskFilter)
{
	// Search definition (HTML tool qFile): trim, lower-case,
	// substring over the whole relative path.
	const String query = strutils::makelower(strutils::trim_ws(searchText));
	const bool searching = !query.empty();
	const size_t n = rows.size();
	std::vector<bool> visible(n, false);
	std::vector<bool> hiddenByCollapse(n, false);
	std::vector<bool> dirHasVisibleFile(n, false);
	// A descendant file that matches the search / tab / risk
	// filters, ignoring collapse (P5e, D-1): a folded folder
	// stays visible as the container of the matching files
	// inside it, and so do its ancestors, even though the files
	// themselves are hidden by the fold.
	std::vector<bool> dirHasMatchingFile(n, false);
	// Indices of the ancestor directory rows of the row being
	// visited (depth-first order, so ancestors are exactly the
	// directories still on the stack).
	std::vector<size_t> dirStack;
	// Depth of the collapsed directory whose descendants are
	// currently hidden (-1 when none). Only one can be active:
	// a collapsed directory is only recorded when its own row is
	// visible, and its subtree ends exactly when a row of equal
	// or smaller depth appears.
	int hiddenBelowDepth = -1;
	for (size_t i = 0; i < n; ++i)
	{
		const Merge20FileListFilterRow& row = rows[i];
		// Leaving the subtree of the collapsed directory.
		if (hiddenBelowDepth >= 0 && row.depth <= hiddenBelowDepth)
			hiddenBelowDepth = -1;
		const bool hidden = !searching && hiddenBelowDepth >= 0 && row.depth > hiddenBelowDepth;
		hiddenByCollapse[i] = hidden;
		// Pop directories that are not ancestors of this row
		// (a row at the same depth is a sibling, not a child).
		while (!dirStack.empty() && rows[dirStack.back()].depth >= row.depth)
			dirStack.pop_back();
		const bool searchMatch = query.empty() ||
			strutils::makelower(row.relPath).find(query) != String::npos;
		if (row.isDirectory)
		{
			// Directory rows match on the search text only (they
			// have no action category); whether they stay visible
			// also depends on visible descendants (fixed up below).
			if (!hidden)
			{
				visible[i] = searchMatch;
				if (row.collapsed && !searching)
					hiddenBelowDepth = row.depth;
			}
			dirStack.push_back(i);
		}
		else
		{
			const bool actionMatch = (actionFilter < 0) ||
				(row.classified && static_cast<int>(row.action) == actionFilter);
			const bool riskMatch = (riskFilter < 0) ||
				(row.classified && static_cast<int>(row.risk) == riskFilter);
			// match ignores collapse: the folder-visibility
			// decision below needs it even for files a folded
			// ancestor hides.
			const bool match = searchMatch && actionMatch && riskMatch;
			const bool show = match && !hidden;
			visible[i] = show;
			if (match)
			{
				for (size_t d : dirStack)
					dirHasMatchingFile[d] = true;
			}
			if (show)
			{
				for (size_t d : dirStack)
					dirHasVisibleFile[d] = true;
			}
		}
	}
	// Directory rows (P5e, D-1): a folder never matches a tab
	// by itself (it has no category or risk), so without a
	// search string it stays only as the container of files the
	// current filters would show. The match ignores collapse,
	// so a folded folder stays -- and so do its ancestors, which
	// are the path to it -- even though its files are hidden by
	// the fold; a folder whose files are all filtered out by the
	// tabs, and a folder with no files at all, hides. While
	// searching, a folder that matches the search text itself
	// stays as well (it is a search hit, not a tab match). A row
	// hidden by a collapsed ancestor never gains visibility
	// here: no matching file can sit below it (those rows are
	// hidden too).
	for (size_t i = 0; i < n; ++i)
	{
		if (!rows[i].isDirectory || hiddenByCollapse[i])
			continue;
		if (searching)
			visible[i] = visible[i] || dirHasVisibleFile[i];
		else
			visible[i] = dirHasMatchingFile[i];
	}
	return visible;
}

String Merge20JoinCollapsedPaths(const std::set<String>& paths)
{
	String text;
	for (const String& path : paths)
	{
		if (!text.empty())
			text += L'\n';
		text += path;
	}
	return text;
}

std::set<String> Merge20SplitCollapsedPaths(const String& text)
{
	std::set<String> paths;
	size_t start = 0;
	while (start <= text.size())
	{
		const size_t nl = text.find(L'\n', start);
		const String piece = text.substr(start,
			nl == String::npos ? String::npos : nl - start);
		if (!piece.empty())
			paths.insert(piece);
		if (nl == String::npos)
			break;
		start = nl + 1;
	}
	return paths;
}

bool Merge20FileListIsFilterActive(const String& searchText, int actionFilter, int riskFilter)
{
	return !strutils::trim_ws(searchText).empty() || actionFilter >= 0 || riskFilter >= 0;
}

String Merge20JoinColumnWidths(const std::vector<int>& widths)
{
	String text;
	for (const int width : widths)
	{
		if (!text.empty())
			text += _T(' ');
		text += strutils::to_str(width);
	}
	return text;
}

std::vector<int> Merge20SplitColumnWidths(const String& text)
{
	std::vector<int> widths;
	std::basic_istringstream<tchar_t> ss(text);
	int width = 0;
	while (ss >> width)
		widths.push_back(width);
	return widths;
}
