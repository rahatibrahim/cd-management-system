/**
 * CD評価管理システム
 * @file main.c
 * @brief CD評価管理システムのメイン実行ファイル
 * @author ハリル・イブラヒム
 * @date 2025-08-15
 */

#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "include/cd_manager.h"
#include "include/ui.h"

/**
 * @brief メイン関数 - プログラムのエントリーポイント
 * @return プログラムの終了ステータス
 */
int main()
{
    // ロケールを設定して日本語文字を正しく処理
    setlocale(LC_ALL, "");
    
    CDManager *manager = init_cd_manager();
    if (!manager)
    {
        printf("エラー: CDマネージャの初期化に失敗しました\n");
        return 1;
    }

    int choice;
    int running = 1;

    system("cls"); // 起動時に画面をクリア
    printf("CD評価管理システムへようこそ！\n");

    while (running)
    {
        display_main_menu();
        int total_options = 5;
        choice = get_valid_option_input(total_options);

        switch (choice)
        {
        case 1:
            album_management_menu(manager);
            break;
        case 2:
            track_management_menu(manager);
            break;
        case 3:
            save_data_ui(manager);
            break;
        case 4:
            load_data_ui(manager);
            break;
        case 5:
            printf("さようなら！\n");
            running = 0;
            break;
        default:
            printf("\n有効な選択肢を選んでください。\n");
            pause_for_user();
        }
    }

    free_cd_manager(manager);
    return 0;
}