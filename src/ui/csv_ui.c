/**
 * CD評価管理システム
 * @file csv_ui.c
 * @brief CSV関連UI機能の実装
 * @author ハリル・イブラヒム
 * @date 2025-08-22
 */

#include "../../include/csv_ui.h"
#include "../../include/csv_handler.h"
#include "../../include/common_ui.h"
#include "../../include/input.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <wchar.h>

void save_data_ui(CDManager *manager)
{
    clear_screen();
    printf("=== データ保存 ===\n\n");

    if (get_album_count(manager) == 0)
    {
        printf("保存するデータがありません。\n");
        pause_for_user();
        return;
    }

    printf("現在のデータ:\n");
    printf("- アルバム数: %d\n", get_album_count(manager));
    
    int total_tracks = 0;
    for (int i = 0; i < get_album_count(manager); i++)
    {
        total_tracks += get_track_count(manager, i);
    }
    printf("- 総曲数: %d\n\n", total_tracks);

    printf("保存先を選択してください:\n");
    printf("1. デフォルトファイル (%s)\n", CSV_FILE_PATH);
    printf("2. カスタムファイル名を入力\n");
    printf("3. キャンセル\n");
    printf("選択してください: ");

    int total_options = 3;
    int choice = get_valid_option_input(total_options);

    char filename[256];
    strcpy(filename, CSV_FILE_PATH); // デフォルト

    switch (choice)
    {
    case 1:
        // デフォルトファイルパスを使用
        break;
    case 2:
        printf("\nファイル名を入力してください (拡張子.csvを含む): ");
        
        // get_string_inputを使用してファイル名を取得
        wchar_t *filename_input = get_string_input(200);
        if (!filename_input)
        {
            printf("操作をキャンセルしました。\n");
            pause_for_user();
            return;
        }
        
        // dataフォルダのパスを追加してfilenameに直接格納
        snprintf(filename, sizeof(filename), "data/%ls", filename_input);
        
        free(filename_input);
        break;
    case 3:
        printf("操作をキャンセルしました。\n");
        pause_for_user();
        return;
    default:
        printf("無効な選択です。\n");
        pause_for_user();
        return;
    }

    printf("\nデータを '%s' に保存しています...\n", filename);
    
    if (save_to_csv(manager, filename))
    {
        printf("データの保存が完了しました！\n");
    }
    else
    {
        printf("データの保存に失敗しました。\n");
    }

    pause_for_user();
}

void load_data_ui(CDManager *manager)
{
    clear_screen();
    printf("=== データ読み込み ===\n\n");

    printf("現在のデータ:\n");
    printf("- アルバム数: %d\n", get_album_count(manager));
    
    int total_tracks = 0;
    for (int i = 0; i < get_album_count(manager); i++)
    {
        total_tracks += get_track_count(manager, i);
    }
    printf("- 総曲数: %d\n\n", total_tracks);

    if (get_album_count(manager) > 0)
    {
        printf("警告: 既にデータが存在します。\n");
        printf("読み込み操作により、重複するデータは追加されません。\n");
        printf("続行しますか？ (1:はい, その他:いいえ): ");
        
        int total_options = 2;
        int confirm = get_valid_option_input(total_options);
        
        if (confirm != 1)
        {
            printf("操作をキャンセルしました。\n");
            pause_for_user();
            return;
        }
    }

    printf("\n読み込み元を選択してください:\n");
    printf("1. デフォルトファイル (%s)\n", CSV_FILE_PATH);
    printf("2. カスタムファイル名を入力\n");
    printf("3. キャンセル\n");
    printf("選択してください: ");

    int total_options = 3;
    int choice = get_valid_option_input(total_options);

    char filename[256];
    strcpy(filename, CSV_FILE_PATH); // デフォルト

    switch (choice)
    {
    case 1:
        // デフォルトファイルパスを使用
        break;
    case 2:
        printf("\nファイル名を入力してください (拡張子.csvを含む): ");
        
        // get_string_inputを使用してファイル名を取得
        wchar_t *filename_input = get_string_input(200);
        if (!filename_input)
        {
            printf("操作をキャンセルしました。\n");
            pause_for_user();
            return;
        }
        
        // dataフォルダのパスを追加してfilenameに直接格納
        snprintf(filename, sizeof(filename), "data/%ls", filename_input);
        
        free(filename_input);
        break;
    case 3:
        printf("操作をキャンセルしました。\n");
        pause_for_user();
        return;
    default:
        printf("無効な選択です。\n");
        pause_for_user();
        return;
    }

    printf("\n'%s' からデータを読み込んでいます...\n", filename);
    
    if (load_from_csv(manager, filename))
    {
        printf("データの読み込みが完了しました！\n");
    }
    else
    {
        printf("データの読み込みに失敗しました。\n");
    }

    pause_for_user();
}
