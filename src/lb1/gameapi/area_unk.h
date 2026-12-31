#pragma once

#include "lb1/nu2api/nucore/common.h"

typedef struct AREADATA_s {
    char dir[0x40];           // 0x00
    char file[0x20];          // 0x40
    i16 levels[0xe];          // 0x60, level ids into LDataList
    u32 flags;                // 0x7c, bit 0x40: keep area models in cutscenes
    u8 index;                 // 0x80
    u8 level_count;           // 0x81
    u8 pad82[0x88 - 0x82];    // 0x82
    u16 challenge_trial_time; // 0x88
    u8 episode_index;         // 0x8a, set by InitGameAfterConfig
    u8 area_index;            // 0x8b, its place in that episode
    u8 pad8c[0x8e - 0x8c];    // 0x8c
    i16 minikit_id;           // 0x8e
    i32 true_hero_targets[2]; // 0x90, indexed by FreePlay (TrueHeroBarActive)
    u8 pad98[0xac - 0x98];    // 0x98
} AREADATA;
