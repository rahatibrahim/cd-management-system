/**
 * CD評価管理システム
 * @file input.c
 * @brief 入力検証と補助関数の実装
 * @author ハリル・イブラヒム
 * @date 2025-08-22
 */

#include "../../include/input.h"
#include "../../include/common_ui.h"
#include "../../include/cd_manager.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <wctype.h>

int get_valid_option_input(int max_option)
{
    const int max_digit = 5;
    char input[max_digit + 2];
    const int empty_input = 0;
    const int err_input = -1;

    while (1)
    {
        if (scanf("%8[^\n]", input) != 1)
        {
            clear_input_buffer();
            return empty_input;
        }
        clear_input_buffer();

        int i = 0;
        int isValid = 1;
        int digitCount = 0;

        i = 0;
        while (input[i] != '\0')
        {
            if (input[i] >= '0' && input[i] <= '9')
            {
                digitCount++;
                if (digitCount > max_digit)
                {
                    isValid = 0;
                    break;
                }
            }
            else
            {
                isValid = 0;
                break;
            }
            i++;
        }

        if (!isValid || atoi(input) > max_option)
        {
            return err_input;
        }

        return atoi(input);
    }
}

int get_valid_evaluation()
{
    int evaluation;
    do
    {
        printf("評価を入力してください (1-10): ");

        int max_score = 10;
        evaluation = get_valid_option_input(max_score);

        if (!is_valid_evaluation(evaluation))
        {
            printf("\n評価は1から10の間で入力してください。\n");
        }
    } while (!is_valid_evaluation(evaluation));

    return evaluation;
}

wchar_t *get_string_input(int max_input_size)
{
    wchar_t *input = malloc((max_input_size + 2) * sizeof(wchar_t));
    if (input == NULL)
    {
        printf("メモリ割り当てに失敗しました\n");
        return NULL;
    }

    if (!fgetws(input, max_input_size + 2, stdin))
    {
        free(input);
        return NULL;
    }

    size_t len = wcslen(input);
    if (len > 0 && input[len - 1] == L'\n')
    {
        input[len - 1] = L'\0';
    }
    else
    {
        /* 入力が長すぎてバッファに残っている場合はクリア */
        wint_t ch;
        while ((ch = getwchar()) != L'\n' && ch != WEOF)
        {
        }

        printf("\n入力が長すぎます。(最大%d文字まで)\n", max_input_size);
        free(input);
        return NULL;
    }

    if (input[0] == L'\0')
    {
        return input;
    }

    trim_whitespace(input);
    if (is_all_whitespace(input))
    {
        printf("\n文字列を入力してください。\n");
        free(input);
        return NULL;
    }

    return input;
}

int is_all_whitespace(const wchar_t *str)
{
    while (*str)
    {
        if (!iswspace(*str))
            return 0;
        str++;
    }
    return 1;
}

void trim_whitespace(wchar_t *str)
{
    /* 先頭の空白を削除 */
    wchar_t *start = str;
    while (*start && iswspace(*start))
    {
        start++;
    }

    /* 文字列の先頭に移動 */
    if (start != str)
    {
        wchar_t *dst = str;
        while (*start)
        {
            *dst++ = *start++;
        }
        *dst = L'\0';
    }

    /* 末尾の空白を削除 */
    size_t len = wcslen(str);
    while (len > 0 && iswspace(str[len - 1]))
    {
        str[--len] = L'\0';
    }
}

int get_album_index(CDManager *manager)
{
    int album_count = get_album_count(manager);
    int album_index = get_valid_option_input(album_count) - 1;

    return album_index;
}

int get_track_index(CDManager *manager, int album_index)
{
    int track_count = get_track_count(manager, album_index);
    int track_index = get_valid_option_input(track_count) - 1;

    return track_index;
}
