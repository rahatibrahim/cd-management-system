/**
 * CD評価管理システム
 * @file csv_handler.c
 * @brief CSV ファイル操作機能の実装
 * @author ハリル・イブラヒム
 * @date 2025-08-22
 */

#include "../include/csv_handler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <locale.h>
#include <errno.h>

int save_to_csv(CDManager *manager, const char *filename)
{
    if (!manager || !filename)
    {
        printf("エラー: 無効なパラメータです。\n");
        return 0;
    }

    FILE *file = fopen(filename, "w");
    if (!file)
    {
        printf("エラー: ファイル '%s' を開けませんでした。\n", filename);
        return 0;
    }

    // CSVヘッダーを書き込み
    fprintf(file, "AlbumName,ArtistName,AlbumEvaluation,TrackNumber,TrackName,TrackEvaluation\n");

    char album_name_utf8[MAX_CSV_FIELD_LENGTH];
    char artist_name_utf8[MAX_CSV_FIELD_LENGTH];
    char track_name_utf8[MAX_CSV_FIELD_LENGTH];
    char escaped_album[MAX_CSV_FIELD_LENGTH * 2];
    char escaped_artist[MAX_CSV_FIELD_LENGTH * 2];
    char escaped_track[MAX_CSV_FIELD_LENGTH * 2];

    // 各アルバムを処理
    for (int i = 0; i < manager->album_count; i++)
    {
        Album *album = &manager->albums[i];
        
        // wchar_t を UTF-8 に変換
        if (!wchar_to_utf8(album->album_name, album_name_utf8, MAX_CSV_FIELD_LENGTH) ||
            !wchar_to_utf8(album->artist_name, artist_name_utf8, MAX_CSV_FIELD_LENGTH))
        {
            printf("警告: アルバム %d の文字変換に失敗しました。スキップします。\n", i + 1);
            continue;
        }

        // CSVフィールドをエスケープ
        escape_csv_field(album_name_utf8, escaped_album, sizeof(escaped_album));
        escape_csv_field(artist_name_utf8, escaped_artist, sizeof(escaped_artist));

        // アルバムに曲がない場合でもアルバム情報を保存
        if (album->track_count == 0)
        {
            fprintf(file, "%s,%s,%d,,,%d\n",
                    escaped_album,
                    escaped_artist,
                    album->album_evaluation,
                    0); // TrackEvaluationに0を設定（曲なしを表す）
        }
        else
        {
            // 各曲を処理
            for (int j = 0; j < album->track_count; j++)
            {
                Track *track = &album->tracks[j];
                
                // 曲名を UTF-8 に変換
                if (!wchar_to_utf8(track->track_name, track_name_utf8, MAX_CSV_FIELD_LENGTH))
                {
                    printf("警告: アルバム %d の曲 %d の文字変換に失敗しました。スキップします。\n", i + 1, j + 1);
                    continue;
                }

                // 曲名をエスケープ
                escape_csv_field(track_name_utf8, escaped_track, sizeof(escaped_track));

                // CSV行を書き込み
                fprintf(file, "%s,%s,%d,%d,%s,%d\n",
                        escaped_album,
                        escaped_artist,
                        album->album_evaluation,
                        track->track_number,
                        escaped_track,
                        track->track_evaluation);
            }
        }
    }

    fclose(file);
    printf("データが正常に保存されました: %s\n", filename);
    return 1;
}

int load_from_csv(CDManager *manager, const char *filename)
{
    if (!manager || !filename)
    {
        printf("エラー: 無効なパラメータです。\n");
        return 0;
    }

    FILE *file = fopen(filename, "r");
    if (!file)
    {
        printf("エラー: ファイル '%s' が見つかりませんでした。\n", filename);
        return 0;
    }

    char line[MAX_LINE_LENGTH];
    char *fields[6]; // 6つのフィールド
    int line_number = 0;
    int loaded_albums = 0;
    int loaded_tracks = 0;

    // ヘッダー行をスキップ
    if (fgets(line, sizeof(line), file))
    {
        line_number++;
    }

    wchar_t album_name_w[MAX_NAME_LENGTH];
    wchar_t artist_name_w[MAX_NAME_LENGTH];
    wchar_t track_name_w[MAX_NAME_LENGTH];

    while (fgets(line, sizeof(line), file))
    {
        line_number++;
        
        // 改行文字を除去
        line[strcspn(line, "\r\n")] = 0;
        
        if (strlen(line) == 0) continue; // 空行をスキップ

        // CSV行を解析
        int field_count = parse_csv_line(line, fields, 6);
        if (field_count < 6)
        {
            printf("警告: 行 %d - 不完全なデータです。スキップします。\n", line_number);
            continue;
        }

        // UTF-8 から wchar_t に変換
        if (!utf8_to_wchar(fields[0], album_name_w, MAX_NAME_LENGTH) ||
            !utf8_to_wchar(fields[1], artist_name_w, MAX_NAME_LENGTH))
        {
            printf("警告: 行 %d - 文字変換に失敗しました。スキップします。\n", line_number);
            continue;
        }

        int album_evaluation = atoi(fields[2]);
        int track_number = atoi(fields[3]);
        int track_evaluation = atoi(fields[5]);

        // 評価値の妥当性をチェック
        if (!is_valid_evaluation(album_evaluation))
        {
            printf("警告: 行 %d - 無効なアルバム評価 (%d)。スキップします。\n", line_number, album_evaluation);
            continue;
        }

        // アルバムが既に存在するかチェック
        int album_index = find_album_by_name_and_artist(manager, album_name_w, artist_name_w);
        
        if (album_index == -1)
        {
            // 新しいアルバムを追加
            if (add_album(manager, album_name_w, artist_name_w, album_evaluation))
            {
                album_index = manager->album_count - 1;
                loaded_albums++;
            }
            else
            {
                printf("警告: 行 %d - アルバムの追加に失敗しました。\n", line_number);
                continue;
            }
        }

        // 曲がある場合のみ曲を追加（track_number > 0 かつ track_evaluation > 0）
        if (track_number > 0 && track_evaluation > 0 && strlen(fields[4]) > 0)
        {
            if (!utf8_to_wchar(fields[4], track_name_w, MAX_NAME_LENGTH))
            {
                printf("警告: 行 %d - 曲名の文字変換に失敗しました。\n", line_number);
                continue;
            }

            if (!is_valid_evaluation(track_evaluation))
            {
                printf("警告: 行 %d - 無効な曲評価 (%d)。スキップします。\n", line_number, track_evaluation);
                continue;
            }

            if (add_track(manager, album_index, track_number, track_name_w, track_evaluation))
            {
                loaded_tracks++;
            }
            else
            {
                printf("Warning: Line %d - Failed to add track (possible duplicate track number).\n", line_number);
            }
        }
    }

    fclose(file);
    printf("データが正常に読み込まれました: %s\n", filename);
    printf("読み込み結果: %d アルバム, %d 曲\n", loaded_albums, loaded_tracks);
    return 1;
}

int wchar_to_utf8(const wchar_t *wstr, char *utf8_str, size_t max_length)
{
    if (!wstr || !utf8_str || max_length == 0)
    {
        return 0;
    }

    size_t converted = wcstombs(utf8_str, wstr, max_length - 1);
    if (converted == (size_t)-1)
    {
        utf8_str[0] = '\0';
        return 0;
    }
    
    utf8_str[converted] = '\0';
    return 1;
}

int utf8_to_wchar(const char *utf8_str, wchar_t *wstr, size_t max_length)
{
    if (!utf8_str || !wstr || max_length == 0)
    {
        return 0;
    }

    size_t converted = mbstowcs(wstr, utf8_str, max_length - 1);
    if (converted == (size_t)-1)
    {
        wstr[0] = L'\0';
        return 0;
    }
    
    wstr[converted] = L'\0';
    return 1;
}

void escape_csv_field(const char *input, char *output, size_t max_length)
{
    if (!input || !output || max_length < 3)
    {
        if (output && max_length > 0) output[0] = '\0';
        return;
    }

    size_t input_len = strlen(input);
    int needs_quotes = 0;
    
    // カンマ、ダブルクォート、改行がある場合はクォートが必要
    for (size_t i = 0; i < input_len; i++)
    {
        if (input[i] == ',' || input[i] == '"' || input[i] == '\n' || input[i] == '\r')
        {
            needs_quotes = 1;
            break;
        }
    }

    if (!needs_quotes)
    {
        // クォート不要の場合はそのままコピー
        strncpy(output, input, max_length - 1);
        output[max_length - 1] = '\0';
        return;
    }

    // クォートが必要な場合
    size_t out_pos = 0;
    
    // 開始クォート
    if (out_pos < max_length - 1)
    {
        output[out_pos++] = '"';
    }

    // 内容をコピー（ダブルクォートをエスケープ）
    for (size_t i = 0; i < input_len && out_pos < max_length - 2; i++)
    {
        if (input[i] == '"')
        {
            // ダブルクォートを二重化
            if (out_pos < max_length - 3)
            {
                output[out_pos++] = '"';
                output[out_pos++] = '"';
            }
        }
        else
        {
            output[out_pos++] = input[i];
        }
    }

    // 終了クォート
    if (out_pos < max_length - 1)
    {
        output[out_pos++] = '"';
    }

    output[out_pos] = '\0';
}

int parse_csv_line(char *line, char **fields, int max_fields)
{
    if (!line || !fields || max_fields <= 0)
    {
        return 0;
    }

    int field_count = 0;
    char *pos = line;
    
    while (*pos && field_count < max_fields)
    {
        fields[field_count] = pos;
        
        if (*pos == '"')
        {
            // クォートされたフィールドの処理
            pos++; // 開始クォートをスキップ
            fields[field_count] = pos; // 実際のデータの開始位置
            
            while (*pos)
            {
                if (*pos == '"')
                {
                    if (*(pos + 1) == '"')
                    {
                        // エスケープされたクォート（""）の処理
                        memmove(pos, pos + 1, strlen(pos + 1) + 1);
                        pos++;
                    }
                    else
                    {
                        // 終了クォート
                        *pos = '\0';
                        pos++;
                        break;
                    }
                }
                else
                {
                    pos++;
                }
            }
            
            // カンマを探す
            if (*pos == ',')
            {
                pos++;
            }
        }
        else
        {
            // 通常のフィールドの処理
            while (*pos && *pos != ',')
            {
                pos++;
            }
            
            if (*pos == ',')
            {
                *pos = '\0';
                pos++;
            }
        }
        
        field_count++;
    }
    
    return field_count;
}
