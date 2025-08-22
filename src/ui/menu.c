/**
 * CD評価管理システム
 * @file menu.c
 * @brief メニュー表示機能の実装
 * @author ハリル・イブラヒム
 * @date 2025-08-22
 */

#include "../../include/menu.h"
#include "../../include/common_ui.h"
#include <stdio.h>

void display_main_menu()
{
    clear_screen();
    printf("=== CD評価管理システム ===\n");
    printf("1. アルバム管理\n");
    printf("2. 曲管理\n");
    printf("3. データ保存\n");
    printf("4. データ読み込み\n");
    printf("5. 終了\n");
    printf("選択してください: ");
}

void display_album_menu()
{
    clear_screen();
    printf("=== アルバム管理 ===\n");
    printf("1. アルバム追加\n");
    printf("2. アルバム閲覧\n");
    printf("3. アルバム修正\n");
    printf("4. アルバム削除\n");
    printf("5. メインメニューに戻る\n");
    printf("選択してください: ");
}

void display_track_menu()
{
    clear_screen();
    printf("=== 曲管理 ===\n");
    printf("1. 曲追加\n");
    printf("2. 曲閲覧\n");
    printf("3. 曲修正\n");
    printf("4. 曲削除\n");
    printf("5. メインメニューに戻る\n");
    printf("選択してください: ");
}
