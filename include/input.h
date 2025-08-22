/**
 * CD評価管理システム
 * @file input.h
 * @brief 入力検証と補助関数の宣言
 * @author ハリル・イブラヒム
 * @date 2025-08-22
 */

#ifndef INPUT_H
#define INPUT_H

#include "cd_manager.h"
#include <wchar.h>

/**
 * @brief 数値入力を処理し、検証する関数
 * @param max_option 最大選択肢
 * @return 有効な数値
 */
int get_valid_option_input(int max_option);

/**
 * @brief 有効な評価値（1-10）を取得します。
 * @return 1-10の範囲の評価値
 */
int get_valid_evaluation();

/**
 * @brief ユーザーからの入力を取得する関数
 * @param max_input_size 入力の最大サイズ
 * @return 入力された文字列のポインタ。メモリ割り当てに失敗した場合はNULLを返す。
 */
wchar_t *get_string_input(int max_input_size);

/**
 * @brief 文字列が全て空白文字かどうかを判定する関数
 * @param str 判定する文字列
 * @return 1: すべて空白, 0: 空白以外の文字を含む
 */
int is_all_whitespace(const wchar_t *str);

/**
 * @brief 文字列の先頭と末尾の空白を削除する関数
 * @param str 入力文字列
 */
void trim_whitespace(wchar_t *str);

/**
 * @brief アルバムインデックスを取得します。
 * @param manager CDマネージャポインタ
 * @return 有効なアルバムインデックス
 */
int get_album_index(CDManager *manager);

/**
 * @brief トラックインデックスを取得します。
 * @param manager CDマネージャポインタ
 * @param album_index アルバムインデックス
 * @return 有効なトラックインデックス
 */
int get_track_index(CDManager *manager, int album_index);

#endif // INPUT_H
