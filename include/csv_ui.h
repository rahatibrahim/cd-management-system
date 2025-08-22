/**
 * CD評価管理システム
 * @file csv_ui.h
 * @brief CSV関連UI機能の宣言
 * @author ハリル・イブラヒム
 * @date 2025-08-22
 */

#ifndef CSV_UI_H
#define CSV_UI_H

#include "cd_manager.h"

/**
 * @brief データ保存のUI処理を行います。
 * @param manager CDマネージャのポインタ
 */
void save_data_ui(CDManager *manager);

/**
 * @brief データ読み込みのUI処理を行います。
 * @param manager CDマネージャのポインタ
 */
void load_data_ui(CDManager *manager);

#endif // CSV_UI_H
