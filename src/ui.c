/**
 * CD評価管理システム
 * @file ui.c
 * @brief ユーザーインターフェースの実装
 * @author あなたの名前
 * @date 2025-08-19
 */

#include "../include/ui.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <wchar.h>

// メニュー表示関数

/**
 * @brief メインメニューを表示します。
 */
void display_main_menu()
{
    system("cls");
    printf("=== CD評価管理システム ===\n");
    printf("1. アルバム管理\n");
    printf("2. トラック管理\n");
    printf("3. 終了\n");
    printf("選択してください: ");
}

/**
 * @brief アルバム管理メニューを表示します。
 */
void display_album_menu()
{
    system("cls");
    printf("=== アルバム管理 ===\n");
    printf("1. アルバム追加\n");
    printf("2. アルバム表\示\n");
    printf("3. アルバム修正\n");
    printf("4. アルバム削除\n");
    printf("5. メインメニューに戻る\n");
    printf("選択してください: ");
}

/**
 * @brief トラック管理メニューを表示します。
 */
void display_track_menu()
{
    system("cls");
    printf("=== トラック管理 ===\n");
    printf("1. トラック追加\n");
    printf("2. トラック表\示\n");
    printf("3. トラック修正\n");
    printf("4. トラック削除\n");
    printf("5. メインメニューに戻る\n");
    printf("選択してください: ");
}

// 入力検証と補助関数

/**
 * @brief 数値入力を処理し、検証する関数
 * @param max_option 最大選択肢
 * @return 有効な数値
 */
int get_valid_option_input(int max_option)
{
    const int max_digit = 5;
    char input[max_digit + 2];
    while (1)
    {
        if (scanf("%8[^\n]", input) != 1)
        {
            clear_input_buffer();
            return -1;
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
            return -1;
        }

        return atoi(input);
    }
}

/**
 * @brief 有効な評価値（1-10）を取得します。
 * @return 1-10の範囲の評価値
 */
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

/**
 * @brief ユーザーからの入力を取得する関数
 * @param max_input_size 入力の最大サイズ
 * @return 入力された文字列のポインタ。メモリ割り当てに失敗した場合はNULLを返す。
 */
wchar_t *get_string_input(int max_input_size)
{
    wchar_t *input = malloc((max_input_size + 2) * sizeof(wchar_t)); // +3は'\n'とオーバーフローチェック用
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

    trim_whitespace(input);

    if (is_all_whitespace(input) || input[0] == L'\0')
    {
        printf("\n文字列を入力してください。\n");
        free(input);
        return NULL;
    }

    return input;
}

/*
 * @brief 文字列が全て空白文字かどうかを判定する関数
 * @param str 判定する文字列
 * @return 1: すべて空白, 0: 空白以外の文字を含む
 */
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

/*
 * @brief 文字列の先頭と末尾の空白を削除する関数
 * @param str 入力文字列
 */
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

/**
 * @brief アルバムインデックスを取得します。
 * @param manager CDマネージャポインタ
 * @return 有効なアルバムインデックス
 */
int get_album_index(CDManager *manager)
{
    int album_count = get_album_count(manager);
    int album_index = get_valid_option_input(album_count) - 1;

    return album_index;
}

/**
 * @brief トラックインデックスを取得します。
 * @param manager CDマネージャポインタ
 * @param album_index アルバムインデックス
 * @return 有効なトラックインデックス
 */
int get_track_index(CDManager *manager, int album_index)
{
    int track_count = get_track_count(manager, album_index);
    int track_index = get_valid_option_input(track_count) - 1;

    return track_index;
}

/**
 * @brief 入力バッファをクリアします。
 */
void clear_input_buffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

/**
 * @brief ユーザーの入力を待ちます。
 */
void pause_for_user()
{
    printf("\nEnterキーを押してください...");
    while (_getch() != '\r')
        ; // '\r'はEnterキーです
}

// アルバム管理UI関数

/**
 * @brief アルバム管理メニューを表示し、処理します。
 * @param manager CDマネージャポインタ
 */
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

/**
 * @brief アルバム追加のUIを処理します。
 * @param manager CDマネージャポインタ
 */
void add_album_ui(CDManager *manager)
{
    wchar_t *album_name, *artist_name;
    int evaluation;

    system("cls");
    printf("=== アルバム追加 ===\n\n");

    do{
        printf("アルバム名 (最大%d文字): ", MAX_NAME_LENGTH);
        album_name = get_string_input(MAX_NAME_LENGTH);
    } while (!album_name);

    do{
        printf("アーティスト名 (最大%d文字): ", MAX_NAME_LENGTH);
        artist_name = get_string_input(MAX_NAME_LENGTH);
    } while (!artist_name);

    evaluation = get_valid_evaluation();

    if (add_album(manager, album_name, artist_name, evaluation))
    {
        printf("\nアルバムが正常に追加されました！\n");
    }
    else
    {
        printf("\nアルバムの追加に失敗しました。(同名のアルバムが存在するか、無効なデータです)\n");
    }

    free(album_name);
    free(artist_name);
    pause_for_user();
}

/**
 * @brief アルバム表示のUIを処理します。
 * @param manager CDマネージャポインタ
 */
void display_albums_ui(CDManager *manager)
{
    system("cls");
    display_albums(manager);
    pause_for_user();
}

/**
 * @brief アルバム修正のUIを処理します。
 * @param manager CDマネージャポインタ
 */
void modify_album_ui(CDManager *manager)
{
    system("cls");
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
    do {
        printf("アルバム名 (最大%d文字): ", MAX_NAME_LENGTH);
        album_name = get_string_input(MAX_NAME_LENGTH);
    } while (!album_name);

    do {
        printf("アーティスト名 (最大%d文字): ", MAX_NAME_LENGTH);
        artist_name = get_string_input(MAX_NAME_LENGTH);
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

/**
 * @brief アルバム削除のUIを処理します。
 * @param manager CDマネージャポインタ
 */
void delete_album_ui(CDManager *manager)
{
    system("cls");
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

    printf("\n本当に削除しますか？ (1:はい, 0:いいえ): ");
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

// トラック管理UI関数

/**
 * @brief トラック管理メニューを表示し、処理します。
 * @param manager CDマネージャポインタ
 */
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

/**
 * @brief トラック追加のUIを処理します。
 * @param manager CDマネージャポインタ
 */
void add_track_ui(CDManager *manager)
{
    system("cls");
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

/**
 * @brief トラック表示のUIを処理します。
 * @param manager CDマネージャポインタ
 */
void display_tracks_ui(CDManager *manager)
{
    system("cls");
    printf("=== トラック表\示 ===\n\n");

    if (get_album_count(manager) == 0)
    {
        printf("アルバムがありません。\n");
        pause_for_user();
        return;
    }

    display_albums(manager);
    printf("\nトラックを表\示するアルバム番号を選択してください: ");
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

/**
 * @brief トラック修正のUIを処理します。
 * @param manager CDマネージャポインタ
 */
void modify_track_ui(CDManager *manager)
{
    system("cls");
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

/**
 * @brief トラック削除のUIを処理します。
 * @param manager CDマネージャポインタ
 */
void delete_track_ui(CDManager *manager)
{
    system("cls");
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
