/**
 * CD評価管理システム
 * @file cd_manager.c
 * @brief CD評価管理システムの実装
 * @author ハリル・イブラヒム
 * @date 2025-08-15
 */

#include "../include/cd_manager.h"

CDManager *init_cd_manager()
{
    CDManager *manager = (CDManager *)malloc(sizeof(CDManager));
    if (!manager)
    {
        return NULL;
    }

    manager->album_capacity = ALBUM_CAPACITY;
    manager->albums = (Album *)malloc(sizeof(Album) * manager->album_capacity);
    if (!manager->albums)
    {
        free(manager);
        return NULL;
    }

    manager->album_count = 0;
    return manager;
}

void free_cd_manager(CDManager *manager)
{
    if (manager)
    {
        if (manager->albums)
        {
            free(manager->albums);
        }
        free(manager);
    }
}

int add_album(CDManager *manager, const wchar_t *album_name, const wchar_t *artist_name, int evaluation)
{
    if (!manager || !album_name || !artist_name || !is_valid_evaluation(evaluation))
    {
        return 0; // 失敗
    }

    // 重複チェック
    if (find_album_by_name_and_artist(manager, album_name, artist_name) != -1)
    {
        return 0; // 同名のアルバムが既に存在
    }

    // 容量を拡張する必要があるかチェック
    if (manager->album_count >= manager->album_capacity)
    {
        printf("これ以上アルバムを追加できません（最大%d件まで）。\n", ALBUM_CAPACITY);
        return 0;
    }

    // 新しいアルバムを追加
    wcscpy(manager->albums[manager->album_count].album_name, album_name);
    wcscpy(manager->albums[manager->album_count].artist_name, artist_name);
    manager->albums[manager->album_count].album_evaluation = evaluation;
    manager->albums[manager->album_count].track_count = 0;

    manager->album_count++;
    return 1; // 成功
}

void display_albums(CDManager *manager)
{
    if (!manager || manager->album_count == 0)
    {
        printf("アルバムがありません。\n");
        return;
    }

    printf("--- アルバム ---\n");
    for (int i = 0; i < manager->album_count; i++)
    {
        printf("%d. %ls by %ls (評価: %d/10) - %d曲\n",
               i + 1,
               manager->albums[i].album_name,
               manager->albums[i].artist_name,
               manager->albums[i].album_evaluation,
               manager->albums[i].track_count);
    }
}

int add_track(CDManager *manager, int album_index, int track_number, const wchar_t *track_name, int evaluation)
{
    if (!manager || album_index < 0 || album_index >= manager->album_count || !track_name || !is_valid_evaluation(evaluation))
    {
        return 0; // 無効なパラメータ
    }

    Album *album = &manager->albums[album_index];
    if (album->track_count >= MAX_TRACKS)
    {
        return 0; // アルバムが満杯
    }

    // 同じトラック番号の重複チェック
    for (int i = 0; i < album->track_count; i++)
    {
        if (album->tracks[i].track_number == track_number)
        {
            return 0; // 同じトラック番号が既に存在
        }
    }

    // Find the correct position to insert (keep sorted by track_number)
    int insert_pos = album->track_count;
    for (int i = 0; i < album->track_count; i++)
    {
        if (album->tracks[i].track_number > track_number)
        {
            insert_pos = i;
            break;
        }
    }

    // Shift tracks to make room
    for (int i = album->track_count; i > insert_pos; i--)
    {
        album->tracks[i] = album->tracks[i - 1];
    }

    // トラックを追加
    album->tracks[insert_pos].track_number = track_number;
    wcscpy(album->tracks[insert_pos].track_name, track_name);
    album->tracks[insert_pos].track_evaluation = evaluation;

    album->track_count++;
    return 1; // 成功
}

void display_tracks(CDManager *manager, int album_index)
{
    if (!manager || album_index < 0 || album_index >= manager->album_count)
    {
        printf("無効なアルバム選択です。\n");
        return;
    }

    Album *album = &manager->albums[album_index];
    if (album->track_count == 0)
    {
        printf("このアルバムにトラックがありません。\n");
        return;
    }

    printf("\n=== '%ls' のトラック ===\n", album->album_name);
    for (int i = 0; i < album->track_count; i++)
    {
        printf("%d. 【トラック %d】: %ls (評価: %d/10)\n",
               i + 1,
               album->tracks[i].track_number,
               album->tracks[i].track_name,
               album->tracks[i].track_evaluation);
    }
}

// プレースホルダー実装（修正・削除機能）

int delete_album(CDManager *manager, int album_index)
{
    if (!manager || album_index < 0 || album_index >= manager->album_count)
    {
        return 0; // 無効なパラメータ
    }

    // アルバムを配列から削除（後ろの要素を前に移動）
    for (int i = album_index; i < manager->album_count - 1; i++)
    {
        manager->albums[i] = manager->albums[i + 1];
    }

    manager->album_count--;
    return 1; // 成功
}

int modify_album(CDManager *manager, int album_index, const wchar_t *album_name, const wchar_t *artist_name, int evaluation)
{
    if (!manager || album_index < 0 || album_index >= manager->album_count || !album_name || !artist_name || !is_valid_evaluation(evaluation))
    {
        return 0; // 無効なパラメータ
    }

    // 他のアルバムと名前が重複していないかチェック（自分自身は除く）
    int existing_index = find_album_by_name_and_artist(manager, album_name, artist_name);
    if (existing_index != -1 && existing_index != album_index)
    {
        return 0; // 同名の他のアルバムが存在
    }

    // アルバム情報を更新
    wcscpy(manager->albums[album_index].album_name, album_name);
    wcscpy(manager->albums[album_index].artist_name, artist_name);
    manager->albums[album_index].album_evaluation = evaluation;

    return 1; // 成功
}

int delete_track(CDManager *manager, int album_index, int track_index)
{
    if (!manager || album_index < 0 || album_index >= manager->album_count)
    {
        return 0; // 無効なアルバムインデックス
    }

    Album *album = &manager->albums[album_index];
    if (track_index < 0 || track_index >= album->track_count)
    {
        return 0; // 無効なトラックインデックス
    }

    // トラックを配列から削除（後ろの要素を前に移動）
    for (int i = track_index; i < album->track_count - 1; i++)
    {
        album->tracks[i] = album->tracks[i + 1];
    }

    album->track_count--;
    return 1; // 成功
}

int modify_track(CDManager *manager, int album_index, int track_index, int track_number, const wchar_t *track_name, int evaluation)
{
    if (!manager || album_index < 0 || album_index >= manager->album_count || !track_name || !is_valid_evaluation(evaluation))
    {
        return 0; // 無効なパラメータ
    }

    Album *album = &manager->albums[album_index];
    if (track_index < 0 || track_index >= album->track_count)
    {
        return 0; // 無効なトラックインデックス
    }

    // 他のトラックと番号が重複していないかチェック（自分自身は除く）
    for (int i = 0; i < album->track_count; i++)
    {
        if (i != track_index && album->tracks[i].track_number == track_number)
        {
            return 0; // 同じトラック番号が他のトラックに存在
        }
    }

    // トラック情報を更新
    album->tracks[track_index].track_number = track_number;
    wcscpy(album->tracks[track_index].track_name, track_name);
    album->tracks[track_index].track_evaluation = evaluation;

    return 1; // 成功
}

// ユーティリティ関数の実装

int is_valid_evaluation(int evaluation)
{
    return (evaluation >= 1 && evaluation <= 10);
}

int find_album_by_name_and_artist(CDManager *manager, const wchar_t *album_name, const wchar_t *artist_name)
{
    if (!manager || !album_name || !artist_name)
        return -1;

    for (int i = 0; i < manager->album_count; i++)
    {
        if (wcsicmp(manager->albums[i].album_name, album_name) == 0 &&
            wcsicmp(manager->albums[i].artist_name, artist_name) == 0)
        {
            return i;
        }
    }
    return -1;
}

int get_album_count(CDManager *manager)
{
    if (!manager)
    {
        return 0;
    }
    return manager->album_count;
}

int get_track_count(CDManager *manager, int album_index)
{
    if (!manager || album_index < 0 || album_index >= manager->album_count)
    {
        return 0;
    }
    return manager->albums[album_index].track_count;
}
