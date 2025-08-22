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
    printf("2. トラック管理\n");
    printf("3. 終了\n");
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
    printf("=== トラック管理 ===\n");
    printf("1. トラック追加\n");
    printf("2. トラック閲覧\n");
    printf("3. トラック修正\n");
    printf("4. トラック削除\n");
    printf("5. メインメニューに戻る\n");
    printf("選択してください: ");
}
