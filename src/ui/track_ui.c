/**
 * CD評価管理システム
 * @file track_ui.c
 * @brief トラック関連UI機能の実装
 * @author ハリル・イブラヒム
 * @date 2025-08-22
 */

#include "../../include/track_ui.h"
#include "../../include/menu.h"
#include "../../include/input.h"
#include "../../include/common_ui.h"
#include "../../include/cd_manager.h"
#include <stdio.h>
#include <stdlib.h>

void track_management_menu(CDManager *manager)
{
    int choice;
    int running = 1;

    while (running)
    {
        display_track_menu();
        int total_options = 5;
        choice = get_valid_option_input(total_options);

        switch (choice)
        {
        case 1:
            add_track_ui(manager);
            break;
        case 2:
            display_tracks_ui(manager);
            break;
        case 3:
            modify_track_ui(manager);
            break;
        case 4:
            delete_track_ui(manager);
            break;
        case 5:
            running = 0;
            break;
        default:
            printf("\n有効な選択肢を選んでください。\n");
            pause_for_user();
        }
    }
}

void add_track_ui(CDManager *manager)
{
    clear_screen();
    printf("=== トラック追加 ===\n\n");

    if (get_album_count(manager) == 0)
    {
        printf("トラックを追加するアルバムがありません。まずアルバムを作成してください。\n");
        pause_for_user();
        return;
    }

    display_albums(manager);
    printf("\nトラックを追加するアルバム番号を選択してください: ");
    int album_index = get_album_index(manager);

    if (album_index < 0)
    {
        printf("無効なアルバム番号です。\n");
        pause_for_user();
        return;
    }

    wchar_t *track_name;
    int track_number, evaluation;

    printf("\nトラック番号: ");
    track_number = get_valid_option_input(MAX_TRACKS);
    do {
        printf("トラック名 (最大%d文字): ", MAX_NAME_LENGTH);
        track_name = get_string_input(MAX_NAME_LENGTH);
    } while (!track_name);
    evaluation = get_valid_evaluation();

    if (add_track(manager, album_index, track_number, track_name, evaluation))
    {
        printf("\nトラックが正常に追加されました！\n");
    }
    else
    {
        printf("\nトラックの追加に失敗しました。(同じトラック番号が存在するか、無効なデータです)\n");
    }

    free(track_name);
    pause_for_user();
}

void display_tracks_ui(CDManager *manager)
{
    clear_screen();
    printf("=== トラック閲覧 ===\n\n");

    if (get_album_count(manager) == 0)
    {
        printf("アルバムがありません。\n");
        pause_for_user();
        return;
    }

    display_albums(manager);
    printf("\nトラックを閲覧するアルバム番号を選択してください: ");
    int album_index = get_album_index(manager);

    if (album_index < 0)
    {
        printf("無効なアルバム番号です。\n");
        pause_for_user();
        return;
    }

    display_tracks(manager, album_index);
    pause_for_user();
}

void modify_track_ui(CDManager *manager)
{
    clear_screen();
    printf("=== トラック修正 ===\n\n");

    if (get_album_count(manager) == 0)
    {
        printf("アルバムがありません。\n");
        pause_for_user();
        return;
    }

    display_albums(manager);
    printf("\n修正するトラックが含まれるアルバム番号を選択してください: ");
    int album_index = get_album_index(manager);

    if (album_index < 0)
    {
        printf("無効なアルバム番号です。\n");
        pause_for_user();
        return;
    }

    if (get_track_count(manager, album_index) == 0)
    {
        printf("このアルバムにはトラックがありません。\n");
        pause_for_user();
        return;
    }

    display_tracks(manager, album_index);
    printf("\n修正するトラック番号を選択してください: ");
    int track_index = get_track_index(manager, album_index);

    if (track_index < 0)
    {
        printf("無効なトラック番号です。\n");
        pause_for_user();
        return;
    }

    wchar_t *track_name;
    int track_number, evaluation;

    printf("\n新しい情報を入力してください:\n");
    printf("トラック番号: ");
    track_number = get_valid_option_input(MAX_TRACKS);
    do {
        printf("トラック名 (最大%d文字): ", MAX_NAME_LENGTH);
        track_name = get_string_input(MAX_NAME_LENGTH);
    } while (!track_name);

    evaluation = get_valid_evaluation();

    if (modify_track(manager, album_index, track_index, track_number, track_name, evaluation))
    {
        printf("\nトラックが正常に修正されました！\n");
    }
    else
    {
        printf("\nトラックの修正に失敗しました。\n");
    }

    free(track_name);
    pause_for_user();
}

void delete_track_ui(CDManager *manager)
{
    clear_screen();
    printf("=== トラック削除 ===\n\n");

    if (get_album_count(manager) == 0)
    {
        printf("アルバムがありません。\n");
        pause_for_user();
        return;
    }

    display_albums(manager);
    printf("\n削除するトラックが含まれるアルバム番号を選択してください: ");
    int album_index = get_album_index(manager);

    if (album_index < 0)
    {
        printf("無効なアルバム番号です。\n");
        pause_for_user();
        return;
    }

    if (get_track_count(manager, album_index) == 0)
    {
        printf("このアルバムにはトラックがありません。\n");
        pause_for_user();
        return;
    }

    display_tracks(manager, album_index);
    printf("\n削除するトラック番号を選択してください: ");
    int track_index = get_track_index(manager, album_index);

    if (track_index < 0)
    {
        printf("無効なトラック番号です。\n");
        pause_for_user();
        return;
    }

    printf("\n本当に削除しますか？ (1:はい, 0:いいえ): ");
    int total_options = 2;
    int confirm = get_valid_option_input(total_options);

    if (confirm == 1)
    {
        if (delete_track(manager, album_index, track_index))
        {
            printf("\nトラックが正常に削除されました！\n");
        }
        else
        {
            printf("\nトラックの削除に失敗しました。\n");
        }
    }
    else
    {
        printf("\n削除をキャンセルしました。\n");
    }

    pause_for_user();
}
