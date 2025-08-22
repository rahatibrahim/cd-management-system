/**
 * CD評価管理システム
 * @file album_ui.h
 * @brief アルバム関連UI機能の宣言
 * @author ハリル・イブラヒム
 * @date 2025-08-22
 */

#ifndef ALBUM_UI_H
#define ALBUM_UI_H

#include "cd_manager.h"

/**
 * @brief アルバム管理メニューを表示し、処理します。
 * @param manager CDマネージャポインタ
 */
void album_management_menu(CDManager *manager);

/**
 * @brief アルバム追加のUIを処理します。
 * @param manager CDマネージャポインタ
 */
void add_album_ui(CDManager *manager);

/**
 * @brief アルバム表示のUIを処理します。
 * @param manager CDマネージャポインタ
 */
void display_albums_ui(CDManager *manager);

/**
 * @brief アルバム修正のUIを処理します。
 * @param manager CDマネージャポインタ
 */
void modify_album_ui(CDManager *manager);

/**
 * @brief アルバム削除のUIを処理します。
 * @param manager CDマネージャポインタ
 */
void delete_album_ui(CDManager *manager);

#endif // ALBUM_UI_H
