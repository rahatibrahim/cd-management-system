/**
 * CD評価管理システム
 * @file csv_handler.h
 * @brief CSV ファイル操作機能の宣言
 * @author ハリル・イブラヒム
 * @date 2025-08-22
 */

#ifndef CSV_HANDLER_H
#define CSV_HANDLER_H

#include "cd_manager.h"

// CSV ファイルのデフォルトパス
#define CSV_FILE_PATH "data/cd_data.csv"
#define MAX_FILENAME_LENGTH 50
#define MAX_LINE_LENGTH 1024
#define MAX_CSV_FIELD_LENGTH 256

/**
 * @brief CDManagerのデータをCSVファイルに保存します。
 * @param manager CDマネージャのポインタ
 * @param filename 保存先のCSVファイルパス
 * @return 成功時1、失敗時0
 */
int save_to_csv(CDManager *manager, const char *filename);

/**
 * @brief CSVファイルからデータを読み込み、CDManagerに追加します。
 * @param manager CDマネージャのポインタ
 * @param filename 読み込み元のCSVファイルパス
 * @return 成功時1、失敗時0
 */
int load_from_csv(CDManager *manager, const char *filename);

/**
 * @brief wchar_t文字列をUTF-8文字列に変換します。
 * @param wstr 変換するwchar_t文字列
 * @param utf8_str 変換結果を格納するバッファ
 * @param max_length バッファの最大長
 * @return 成功時1、失敗時0
 */
int wchar_to_utf8(const wchar_t *wstr, char *utf8_str, size_t max_length);

/**
 * @brief UTF-8文字列をwchar_t文字列に変換します。
 * @param utf8_str 変換するUTF-8文字列
 * @param wstr 変換結果を格納するバッファ
 * @param max_length バッファの最大長
 * @return 成功時1、失敗時0
 */
int utf8_to_wchar(const char *utf8_str, wchar_t *wstr, size_t max_length);

/**
 * @brief CSVフィールドの特殊文字をエスケープします。
 * @param input 入力文字列
 * @param output 出力バッファ
 * @param max_length 出力バッファの最大長
 */
void escape_csv_field(const char *input, char *output, size_t max_length);

/**
 * @brief CSV行をフィールドに分割します。
 * @param line CSV行
 * @param fields フィールド配列
 * @param max_fields 最大フィールド数
 * @return 分割されたフィールド数
 */
int parse_csv_line(char *line, char **fields, int max_fields);

#endif // CSV_HANDLER_H
