/* 
 * File:   SoundGenerator.h
 * Author: Kentaro
 *
 * マクドナルドの「ティロリ」サウンドを生成するプログラムのヘッダー ファイルです。
 * Copyright (C) 2026 Kentaro. All rights reserved.
 * 
 * Created on August 4, 2026, 11:10 PM
 */

#ifndef SOUNDGENERATOR_H
#define	SOUNDGENERATOR_H

#ifdef	__cplusplus
extern "C" {
#endif

    // 分周比
    enum Constants
    {
        SEQ_CLK_DIV = 7039, // 2 Hz
        SOUND_DIV_F = 20,   // 698 Hz
        SOUND_DIV_G = 18,   // 784 Hz
    };
    
    // 発音データを格納する構造体
    typedef struct tagNote
    {
        unsigned char OutFlag;
        unsigned short DivValue;
    } NOTE;

    void Initialize(void);
    void OnTimer(void);

#ifdef	__cplusplus
}
#endif

#endif	/* SOUNDGENERATOR_H */
