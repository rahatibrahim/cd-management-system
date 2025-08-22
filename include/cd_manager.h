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
#define MAX_TRACKS 20

// 曲構造体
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
    int track_count; // アルバム内の曲数
} Album;

// グローバルデータ管理
typedef struct
{
    Album *albums;
    int album_count;
    int album_capacity;
} CDManager;

// 関数宣言

/**
 * @brief CDマネージャを初期化します。
 * @return 初期化されたCDマネージャのポインタ。メモリ割り当てに失敗した場合はNULL
 */
CDManager *init_cd_manager();

/**
 * @brief CDマネージャのメモリを解放します。
 * @param manager 解放するCDマネージャのポインタ
 */
void free_cd_manager(CDManager *manager);

// アルバム操作

/**
 * @brief 新しいアルバムを追加します。
 * @param manager CDマネージャのポインタ
 * @param album_name アルバム名
 * @param artist_name アーティスト名
 * @param evaluation アルバムの評価（1-10）
 * @return 成功時1、失敗時0
 */
int add_album(CDManager *manager, const wchar_t *album_name, const wchar_t *artist_name, int evaluation);

/**
 * @brief 指定されたインデックスのアルバムを削除します。
 * @param manager CDマネージャのポインタ
 * @param album_index 削除するアルバムのインデックス
 * @return 成功時1、失敗時0
 */
int delete_album(CDManager *manager, int album_index);

/**
 * @brief 指定されたアルバムの情報を修正します。
 * @param manager CDマネージャのポインタ
 * @param album_index 修正するアルバムのインデックス
 * @param album_name 新しいアルバム名
 * @param artist_name 新しいアーティスト名
 * @param evaluation 新しいアルバムの評価（1-10）
 * @return 成功時1、失敗時0
 */
int modify_album(CDManager *manager, int album_index, const wchar_t *album_name, const wchar_t *artist_name, int evaluation);

/**
 * @brief 全てのアルバムを表示します。
 * @param manager CDマネージャのポインタ
 */
void display_albums(CDManager *manager);

// 曲操作

/**
 * @brief 指定されたアルバムに新しい曲を追加します。
 * @param manager CDマネージャのポインタ
 * @param album_index 曲を追加するアルバムのインデックス
 * @param track_number 曲番号
 * @param track_name 曲名
 * @param evaluation 曲の評価（1-10）
 * @return 成功時1、失敗時0
 */
int add_track(CDManager *manager, int album_index, int track_number, const wchar_t *track_name, int evaluation);

/**
 * @brief 指定された曲を削除します。
 * @param manager CDマネージャのポインタ
 * @param album_index アルバムのインデックス
 * @param track_index 削除する曲のインデックス
 * @return 成功時1、失敗時0
 */
int delete_track(CDManager *manager, int album_index, int track_index);

/**
 * @brief 指定された曲の情報を修正します。
 * @param manager CDマネージャのポインタ
 * @param album_index アルバムのインデックス
 * @param track_index 修正する曲のインデックス
 * @param track_number 新しい曲番号
 * @param track_name 新しい曲名
 * @param evaluation 新しい曲の評価（1-10）
 * @return 成功時1、失敗時0
 */
int modify_track(CDManager *manager, int album_index, int track_index, int track_number, const wchar_t *track_name, int evaluation);

/**
 * @brief 指定されたアルバムの全ての曲を表示します。
 * @param manager CDマネージャのポインタ
 * @param album_index 表示するアルバムのインデックス
 */
void display_tracks(CDManager *manager, int album_index);

// ユーティリティ関数

/**
 * @brief 評価値が有効な範囲（1-10）内かどうかを判定します。
 * @param evaluation 判定する評価値
 * @return 有効な場合1、無効な場合0
 */
int is_valid_evaluation(int evaluation);

/**
 * @brief 指定された名前のアルバムを検索します。
 * @param manager CDマネージャのポインタ
 * @param album_name 検索するアルバム名
 * @param artist_name 検索するアーティスト名
 * @return アルバムが見つかった場合そのインデックス、見つからない場合-1
 */
int find_album_by_name_and_artist(CDManager *manager, const wchar_t *album_name, const wchar_t *artist_name);

/**
 * @brief 現在登録されているアルバム数を取得します。
 * @param manager CDマネージャのポインタ
 * @return アルバム数
 */
int get_album_count(CDManager *manager);

/**
 * @brief 指定されたアルバムの曲数を取得します。
 * @param manager CDマネージャのポインタ
 * @param album_index アルバムのインデックス
 * @return 曲数
 */
int get_track_count(CDManager *manager, int album_index);

#endif
