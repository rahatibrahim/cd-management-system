/**
 * CD評価管理システム
 * @file ui.h
 * @brief ユーザーインターフェースのヘッダーファイル
 * @author あなたの名前
 * @date 2025-08-19
 */

#ifndef UI_H
#define UI_H

#include "cd_manager.h"

// メニュー表示関数
void display_main_menu();
void display_album_menu();
void display_track_menu();

// 入力検証関数
int get_valid_option_input(int max_option);
int get_valid_evaluation();
int get_album_index(CDManager *manager);
int get_track_index(CDManager *manager, int album_index);
wchar_t *get_string_input(int max_input_size);
int is_all_whitespace(const wchar_t *str);
void trim_whitespace(wchar_t *str);
void pause_for_user();
void clear_input_buffer();
void pause_for_user();

// アルバム管理UI
void album_management_menu(CDManager *manager);
void add_album_ui(CDManager *manager);
void display_albums_ui(CDManager *manager);
void modify_album_ui(CDManager *manager);
void delete_album_ui(CDManager *manager);

// トラック管理UI
void track_management_menu(CDManager *manager);
void add_track_ui(CDManager *manager);
void display_tracks_ui(CDManager *manager);
void modify_track_ui(CDManager *manager);
void delete_track_ui(CDManager *manager);

#endif
