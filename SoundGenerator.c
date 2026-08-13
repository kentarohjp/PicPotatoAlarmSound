/* 
 * File:   SoundGenerator.c
 * Author: Kentaro
 *
 * マクドナルドの「ティロリ」サウンドを生成するプログラムです。
 * Copyright (C) 2026 Kentaro. All rights reserved.
 * 
 * Created on August 4, 2026, 11:10 PM
 */

#include "SoundGenerator.h"
#include "mcc_generated_files/system/system.h"

static unsigned short s_oscCounter;
static unsigned short s_seqCounter;
static unsigned short s_divValue;
static unsigned char s_outFlag;
static unsigned char s_sequence;

// 発音パターン
static const NOTE s_notes[] =
{
    // 発音フラグ, 分周比
    { true, SOUND_DIV_G },  // ソ (G)
    { true, SOUND_DIV_F },  // ファ (F)
    { true, SOUND_DIV_G },  // ソ (G)
    { false, SOUND_DIV_G }  // 休符
};

// 初期化関数
void Initialize(void)
{
    s_outFlag = true;
    s_sequence = 0;
    s_oscCounter = 0;
    s_seqCounter = 0;
    s_divValue = SOUND_DIV_G;
    Timer0_OverflowCallbackRegister(OnTimer);   // コールバック関数の登録
}

// タイマー オーバーフロー コールバック関数
void OnTimer(void)
{
    s_oscCounter++;
    s_seqCounter++;
    
    // 発音用オシレーター
    if (s_oscCounter > s_divValue)
    {
        s_oscCounter = 0;
        if (s_outFlag)
        {
            SOUND_OUT_Toggle(); // 出力ピンを反転
        }
        else
        {
            SOUND_OUT_SetLow(); // 出力ピンを Low に設定
        }
    }
    
    // シーケンス制御
    if (s_seqCounter > SEQ_CLK_DIV)
    {
        s_seqCounter = 0;
        s_sequence++;
        if (s_sequence >= (sizeof(s_notes) / sizeof(s_notes[0])))
        {
            s_sequence = 0;
        }
        s_outFlag = s_notes[s_sequence].OutFlag;    // 発音フラグを設定
        s_divValue = s_notes[s_sequence].DivValue;  // 分周比を設定
    }
}
