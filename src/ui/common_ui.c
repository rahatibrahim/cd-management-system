/**
 * CD評価管理システム
 * @file common_ui.c
 * @brief 共通UI機能の実装
 * @author ハリル・イブラヒム
 * @date 2025-08-22
 */

#include "../../include/common_ui.h"
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

// 入力バッファをクリア
void clear_input_buffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

// ユーザーの入力を待つ
void pause_for_user()
{
    printf("\nEnterキーを押してください...");
    while (_getch() != '\r')
        ; // '\r'はEnterキーです
}

// 画面をクリア
void clear_screen()
{
    system("cls");
}
