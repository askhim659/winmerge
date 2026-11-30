// SPDX-License-Identifier: GPL-2.0-or-later
/**
 * @file  Merge20FileListHierarchy.h
 *
 * @brief Hierarchy display helpers for the persistent file-list
 * panel (Panel P5d, design section 12.3/12.7).
 *
 * Merge20 (Panel P5d): the panel showed a flat list - file names
 * only, no indent - so a subfolder's files were indistinguishable
 * from root files except for the fold marker and the row order.
 * This pure module owns the hierarchy decoration of the file-name
 * column text and the fold-marker hit test, so both can be
 * unit-tested without MFC. The control
 * (CMerge20FileListCtrl) builds each row's display name through
 * Merge20BuildFileListDisplayName() and decides a single click on
 * the fold marker through Merge20IsFoldMarkerHit().
 *
 * Rules:
 * - Indent: two spaces per depth level (DIFFITEM::GetDepth();
 *   files directly under the root are 0), before the fold marker,
 *   so deeper rows sit further right like a tree.
 * - Fold marker: directory rows with children carry U+25BE
 *   (unfolded) or U+25B8 (folded) plus a space, after the indent.
 * - Folder mark: every directory row ends with "/", so a
 *   childless directory (which has no fold marker) is still
 *   recognisable as a folder.
 * - The base name itself is untouched (the S6 wrapper value), and
 *   the [Simple] badge stays the control's job (it needs _()).
 *
 * This file stays ASCII and free of MFC and of the translation
 * macro _(): the same code is compiled into WinMergeU and into
 * the GoogleTest runner (Merge20FileListFilter.h precedent).
 */
#pragma once

#include "UnicodeString.h"

/** @brief Indent spaces per depth level in the file-name column
 * (P5d). Two spaces keep a 3-level tree inside the 180px file-name
 * column while staying visible at the default font. */
constexpr int kMerge20FileListIndentSpacesPerDepth = 2;

/**
 * @brief Build the file-name column text for one panel row.
 * @param [in] depth DIFFITEM::GetDepth() (0 at the root; negative
 *             values are treated as 0).
 * @param [in] isDirectory True for directory rows.
 * @param [in] hasChildren True when the directory can be folded
 *             (DIFFITEM::HasChildren()).
 * @param [in] collapsed True when the directory is folded.
 * @param [in] baseName File or directory name (the S6 wrapper
 *             value, Merge20CsvGetFileNameText).
 * @return Indent + fold marker (directories with children only) +
 * base name + "/" (directories only).
 */
String Merge20BuildFileListDisplayName(int depth, bool isDirectory, bool hasChildren, bool collapsed, const String& baseName);

/**
 * @brief True when a click hits the fold marker of a directory row.
 * @param [in] clickX Click x in the list control's client
 *             coordinates (NM_CLICK ptAction.x).
 * @param [in] labelLeft Left edge of the file-name cell's text
 *             (GetSubItemRect with LVIR_LABEL).
 * @param [in] indentWidthPx Pixel width of the indent prefix,
 *             measured by the caller with the list font.
 * @param [in] markerWidthPx Pixel width of the fold marker plus
 *             its trailing space, measured by the caller with the
 *             list font.
 * @return True when clickX falls inside
 * [labelLeft + indentWidthPx, labelLeft + indentWidthPx +
 * markerWidthPx).
 */
bool Merge20IsFoldMarkerHit(int clickX, int labelLeft, int indentWidthPx, int markerWidthPx);
