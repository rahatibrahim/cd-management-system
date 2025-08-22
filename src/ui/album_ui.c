/**
 * CD評価管理システム
 * @file album_ui.c
 * @brief アルバム関連UI機能の実装
 * @author ハリル・イブラヒム
 * @date 2025-08-22
 */

#include "../../include/album_ui.h"
#include "../../include/menu.h"
#include "../../include/input.h"
#include "../../include/common_ui.h"
#include "../../include/cd_manager.h"
#include <stdio.h>
#include <stdlib.h>

void album_management_menu(CDManager *manager)
{
    int choice;
    int running = 1;

    while (running)
    {
        display_album_menu();
        int total_options = 5;
        choice = get_valid_option_input(total_options);

        switch (choice)
        {
        case 1:
            add_album_ui(manager);
            break;
        case 2:
            display_albums_ui(manager);
            break;
        case 3:
            modify_album_ui(manager);
            break;
        case 4:
            delete_album_ui(manager);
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

void add_album_ui(CDManager *manager)
{
    wchar_t *album_name, *artist_name;
    int evaluation;

    clear_screen();
    printf("=== アルバム追加 ===\n\n");

    do
    {
        printf("アルバム名 (最大%d文字): ", MAX_NAME_LENGTH);
        album_name = get_string_input(MAX_NAME_LENGTH);

        if (album_name && album_name[0] == L'\0')
        {
            printf("\n操作をキャンセルしました。\n");
            free(album_name);
            pause_for_user();
            return;
        }
    } while (!album_name);

    do
    {
        printf("アーティスト名 (最大%d文字): ", MAX_NAME_LENGTH);
        artist_name = get_string_input(MAX_NAME_LENGTH);

        if (artist_name && artist_name[0] == L'\0')
        {
            printf("\n操作をキャンセルしました。\n");
            free(artist_name);
            pause_for_user();
            return;
        }
    } while (!artist_name);

    evaluation = get_valid_evaluation();

    if (add_album(manager, album_name, artist_name, evaluation))
    {
        printf("\nアルバムが正常に追加されました！\n");
    }
    else
    {
        printf("\nアルバムの追加に失敗しました。(同名かつ同アーティストのアルバムが存在するか、無効なデータです)\n");
    }

    free(album_name);
    free(artist_name);
    pause_for_user();
}

void display_albums_ui(CDManager *manager)
{
    clear_screen();
    printf("=== アルバム閲覧 ===\n\n");
    display_albums(manager);
    pause_for_user();
}

void modify_album_ui(CDManager *manager)
{
    clear_screen();
    printf("=== アルバム修正 ===\n\n");

    if (get_album_count(manager) == 0)
    {
        printf("修正するアルバムがありません。\n");
        pause_for_user();
        return;
    }

    display_albums(manager);
    printf("\n修正するアルバム番号を選択してください: ");
    int album_index = get_album_index(manager);

    if (album_index < 0)
    {
        printf("無効なアルバム番号です。\n");
        pause_for_user();
        return;
    }

    wchar_t *album_name, *artist_name;
    int evaluation;

    printf("\n新しい情報を入力してください:\n");
    do
    {
        printf("アルバム名 (最大%d文字): ", MAX_NAME_LENGTH);
        album_name = get_string_input(MAX_NAME_LENGTH);

        if (album_name && album_name[0] == L'\0')
        {
            printf("\n操作をキャンセルしました。\n");
            free(album_name);
            pause_for_user();
            return;
        }
    } while (!album_name);

    do
    {
        printf("アーティスト名 (最大%d文字): ", MAX_NAME_LENGTH);
        artist_name = get_string_input(MAX_NAME_LENGTH);

        if (artist_name && artist_name[0] == L'\0')
        {
            printf("\n操作をキャンセルしました。\n");
            free(artist_name);
            pause_for_user();
            return;
        }
    } while (!artist_name);

    evaluation = get_valid_evaluation();

    if (modify_album(manager, album_index, album_name, artist_name, evaluation))
    {
        printf("\nアルバムが正常に修正されました！\n");
    }
    else
    {
        printf("\nアルバムの修正に失敗しました。\n");
    }

    free(album_name);
    free(artist_name);
    pause_for_user();
}

void delete_album_ui(CDManager *manager)
{
    clear_screen();
    printf("=== アルバム削除 ===\n\n");

    if (get_album_count(manager) == 0)
    {
        printf("削除するアルバムがありません。\n");
        pause_for_user();
        return;
    }

    display_albums(manager);
    printf("\n削除するアルバム番号を選択してください: ");
    int album_index = get_album_index(manager);

    if (album_index < 0)
    {
        printf("無効なアルバム番号です。\n");
        pause_for_user();
        return;
    }

    printf("\n本当に削除しますか？ (1:はい, その他:いいえ): ");
    int total_options = 2;
    int confirm = get_valid_option_input(total_options);

    if (confirm == 1)
    {
        if (delete_album(manager, album_index))
        {
            printf("\nアルバムが正常に削除されました！\n");
        }
        else
        {
            printf("\nアルバムの削除に失敗しました。\n");
        }
    }
    else
    {
        printf("\n削除をキャンセルしました。\n");
    }

    pause_for_user();
}
