/**
 * CD評価管理システム
 * @file track_ui.h
 * @brief トラック関連UI機能の宣言
 * @author ハリル・イブラヒム
 * @date 2025-08-22
 */

#ifndef TRACK_UI_H
#define TRACK_UI_H

#include "cd_manager.h"

/**
 * @brief トラック管理メニューを表示し、処理します。
 * @param manager CDマネージャポインタ
 */
void track_management_menu(CDManager *manager);

/**
 * @brief トラック追加のUIを処理します。
 * @param manager CDマネージャポインタ
 */
void add_track_ui(CDManager *manager);

/**
 * @brief トラック表示のUIを処理します。
 * @param manager CDマネージャポインタ
 */
void display_tracks_ui(CDManager *manager);

/**
 * @brief トラック修正のUIを処理します。
 * @param manager CDマネージャポインタ
 */
void modify_track_ui(CDManager *manager);

/**
 * @brief トラック削除のUIを処理します。
 * @param manager CDマネージャポインタ
 */
void delete_track_ui(CDManager *manager);

#endif // TRACK_UI_H
