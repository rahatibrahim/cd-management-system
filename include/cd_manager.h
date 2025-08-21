/**
 * CD評価管理システム
 * @file cd_manager.h
 * @brief CD評価管理システムのヘッダーファイル
 * @author ハリル・イブラヒム
 * @date 2025-08-15
 */

#ifndef CD_MANAGER_H
#define CD_MANAGER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 25
#define ALBUM_CAPACITY 10
#define MAX_TRACKS 50

// トラック構造体
typedef struct
{
    int track_number;
    wchar_t track_name[MAX_NAME_LENGTH];
    int track_evaluation; // 評価 (例: 1-10)
} Track;

// アルバム構造体
typedef struct
{
    wchar_t album_name[MAX_NAME_LENGTH];
    wchar_t artist_name[MAX_NAME_LENGTH];
    int album_evaluation; // 評価 (例: 1-10)
    Track tracks[MAX_TRACKS];
    int track_count; // アルバム内のトラック数
} Album;

// グローバルデータ管理
typedef struct
{
    Album *albums;
    int album_count;
    int album_capacity;
} CDManager;

// 関数宣言
CDManager *init_cd_manager();
void free_cd_manager(CDManager *manager);

// アルバム操作
int add_album(CDManager *manager, const wchar_t *album_name, const wchar_t *artist_name, int evaluation);
int delete_album(CDManager *manager, int album_index);
int modify_album(CDManager *manager, int album_index, const wchar_t *album_name, const wchar_t *artist_name, int evaluation);
void display_albums(CDManager *manager);

// トラック操作
int add_track(CDManager *manager, int album_index, int track_number, const wchar_t *track_name, int evaluation);
int delete_track(CDManager *manager, int album_index, int track_index);
int modify_track(CDManager *manager, int album_index, int track_index, int track_number, const wchar_t *track_name, int evaluation);
void display_tracks(CDManager *manager, int album_index);

// ユーティリティ関数
int is_valid_evaluation(int evaluation);
int find_album_by_name(CDManager *manager, const wchar_t *album_name);
int get_album_count(CDManager *manager);
int get_track_count(CDManager *manager, int album_index);

#endif
