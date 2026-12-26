// legoapi/audio.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include "gameapi/edptl.h"
#include "legoapi/characters/core/players.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/text_tables.h"
#include "nu2api/numusic/numusic.h"
#include "nu2api/numusic/sfx.h"
#include "nu2api/nusound/nusound.h"
#include <string.h>
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" void (*ExtraDieSfxFn)(GAMEOBJECT *);
extern "C" {
    // FUNCTION: LEGOINDY 0x00594e70
    void GameAudio_PlaySfxById(i32 sfx_id, NUVEC *position, i32 flags, i32 volume) {
        if (flags != 0) {
            if (flags == 1 || flags == 3) {
                nusound_special_positions[1] = *position;
                PlaySfxById(sfx_id, &nusound_special_positions[1]);
            }
            if (flags == 2 || flags == 3) {
                nusound_special_positions[2] = *position;
                PlaySfxById(sfx_id, &nusound_special_positions[2]);
            }
        } else {
            PlaySfxById(sfx_id, position);
        }
    }

    // GLOBAL: LEGOINDY 0x00932e94
    f32 ActionMusicStickyTimeout[2] = {1.0f, 6.0f};

    // FUNCTION: LEGOINDY 0x00595000
    void GameAudio_SetActionMusicTimes(f32 initial_delay, f32 hold_time) {
        ActionMusicStickyTimeout[0] = initial_delay;
        ActionMusicStickyTimeout[1] = hold_time;
    }
}

// FUNCTION: LEGOINDY 0x00595020
void legoSetMusicVolume(f32 volume) {
    music_man.SetClassVolume(0x23, volume);
}

// FUNCTION: LEGOINDY 0x00595040
void legoSetCutVolume(f32 volume) {
    music_man.SetClassVolume(0x10, volume);
}

// FUNCTION: LEGOINDY 0x00595060
f32 GameGetMusicVolume(OPTIONSSAVE *options) {
    f32 volume = (f32)options->music_volume / 10.0;
    return (f32)(volume * ((f64)options->master_volume / 10.0));
}

// FUNCTION: LEGOINDY 0x00595110
f32 GameSetSoundVolume(OPTIONSSAVE *options) {
    f32 volume = (f32)options->sound_volume / 10.0;
    f32 cut_volume;
    volume = (f32)(volume * ((f64)options->master_volume / 10.0));
    SetSoundVolume(volume);
    cut_volume = 0.85f * (f64)options->master_volume / 10.0;
    music_man.SetClassVolume(0x10, cut_volume);
    return volume;
}

extern "C" {
    // FUNCTION: LEGOINDY 0x00595360
    void LevChatterSfx(char *name, NUVEC *position) {
        if (TerrainChatterWait <= 0.0f && qrand() < 0x400) {
            PlaySfx(name, position);
            TerrainChatterWait = (f32)(qrand() * (1.0f / 65535.0f) * 2.0 + NuTimeBarColumnStep);
        }
    }
}
extern "C" {}
extern "C" {
    // FUNCTION: LEGOINDY 0x00595dd0
    void AddLevelSfxFromName(char *name, i32 *ids, i32 *count, i32 capacity) {
        i32 id;
        i32 i;
        if (ids == NULL || count == NULL || *count >= capacity) {
            return;
        }
        id = GetSfxId(name);
        if (id == -1) {
            return;
        }
        for (i = 0; i < *count; ++i) {
            if (ids[i] == id) {
                return;
            }
        }
        ids[*count] = id;
        ++*count;
    }
}
extern "C" { // GLOBAL: LEGOINDY 0x00a90350
    static i32 MusicPlrsUnderAttack = 0;
    // GLOBAL: LEGOINDY 0x00a90354
    i32 PlayersUnderAttack = 0;
    // GLOBAL: LEGOINDY 0x00a90358
    static PC_MUSIC_ACTION_PAIR *ActionPairTab = 0;
    // GLOBAL: LEGOINDY 0x00a9035c
    static f32 MusicSwapDelay = 0;
    // GLOBAL: LEGOINDY 0x00a90360
    static i32 MusicPlrsHoldAttack = 0;
    // GLOBAL: LEGOINDY 0x00a9036c
    static i32 MusicRestoreTrack = 0;
    // GLOBAL: LEGOINDY 0x00a906ec
    i32 RepeatSfxQueueHead = 0;
    // GLOBAL: LEGOINDY 0x00a906f0
    static i32 MusicFindCut = 0;
    // GLOBAL: LEGOINDY 0x00a906f8
    static i32 MusicSeekIndex = 0;
    // GLOBAL: LEGOINDY 0x00a906fc
    static i32 MusicActiveReset = 0;
    // GLOBAL: LEGOINDY 0x00a90700
    REPEAT_SFX_ENTRY RepeatSfxQueue[32] = {0};
    // GLOBAL: LEGOINDY 0x00a909cc
    static i16 *AmbientPairTab = 0;
    // GLOBAL: LEGOINDY 0x00a909e0
    static f32 sticky_attack_time = 0;
    // GLOBAL: LEGOINDY 0x00a909e8
    f32 TerrainChatterWait = 0;
}
extern "C" { // GLOBAL: LEGOINDY 0x00a909f8
    i32 BeenAttacked = 0;
    // GLOBAL: LEGOINDY 0x00a909fc
    static i32 MusicInside = 0;
} // GLOBAL: LEGOINDY 0x00a90a08
NuMusic music_man;

// FUNCTION: LEGOINDY 0x00595f40
static void RepeatSfxClear(REPEAT_SFX_ENTRY *entry) {
    memset(entry, 0, sizeof(REPEAT_SFX_ENTRY));
    entry->state = 0;
}

// FUNCTION: LEGOINDY 0x00595f60
extern "C" void ResetRepeatSfx(void) {
    i32 i;
    memset(RepeatSfxQueue, 0, sizeof(RepeatSfxQueue));
    RepeatSfxQueueHead = 0;
    for (i = 0; i < 32; ++i) {
        RepeatSfxQueue[0].sfx_id = -1;
    }
}

// FUNCTION: LEGOINDY 0x00595fa0
void PlayRepeatSfx(char *name, i32 sfx_id, f32 start_delay, char play_count, f32 repeat_delay, NUVEC *position) {
    if (play_count == 1 && start_delay == 0.0f) {
        if (sfx_id != -1) {
            PlaySfxById(sfx_id, position);
        } else {
            PlaySfx(name, position);
        }
        return;
    }

    if (start_delay > 0.0f) {
        RepeatSfxQueue[RepeatSfxQueueHead].state = 1;
    } else {
        RepeatSfxQueue[RepeatSfxQueueHead].state = 2;
    }

    if (sfx_id == -1) {
        sfx_id = GetSfxId(name);
    }
    RepeatSfxQueue[RepeatSfxQueueHead].sfx_id = (i16)sfx_id;
    RepeatSfxQueue[RepeatSfxQueueHead].start_delay = start_delay;
    RepeatSfxQueue[RepeatSfxQueueHead].play_count = play_count;
    RepeatSfxQueue[RepeatSfxQueueHead].repeat_delay = repeat_delay;
    RepeatSfxQueue[RepeatSfxQueueHead].position = position;
    RepeatSfxQueueHead = (RepeatSfxQueueHead + 1) & 0x1f;
}

// FUNCTION: LEGOINDY 0x00596080
void UpdateRepeatSfx(void) {
    REPEAT_SFX_ENTRY *entry = RepeatSfxQueue;
    i32 index;
    for (index = 0; index < 32; ++index, ++entry) {
        switch (entry->state) {
            case 1:
                if (entry->start_delay > 0.0f) {
                    entry->start_delay -= FRAMETIME;
                } else {
                    entry->state = 2;
                }
                break;
            case 3:
                if (entry->start_delay > 0.0f) {
                    entry->start_delay -= FRAMETIME;
                } else {
                    entry->state = 2;
                }
                break;
            case 2:
                PlaySfxById(entry->sfx_id, entry->position);
                --entry->play_count;
                if (entry->play_count > 0) {
                    entry->start_delay = entry->repeat_delay;
                    entry->state = 3;
                } else {
                    RepeatSfxClear(entry);
                }
                break;
        }
    }
}

// FUNCTION: LEGOINDY 0x00596110
extern "C" void SetSoundFadeDist(WORLDINFO *world, OPTIONSSAVE *options) {
    options->sound_volume = 8;
    options->music_volume = 6;
    if (SetSoundFadeDistCallBackFn == NULL || SetSoundFadeDistCallBackFn(world) == 0) {
        if (VehicleArea != 0) {
            nusound_fade_start = 10.0f;
            nusound_fade_end = 80.0f;
        } else {
            nusound_fade_start = 2.0f;
            nusound_fade_end = 15.0f;
        }
    }
    GameSetSoundVolume(options);
    GameSetMusicVolume(options);
}

extern "C" {
    // FUNCTION: LEGOINDY 0x00596180
    void NewAreaMusicChanges(void) {
        BeenAttacked = 0;
    }

    // FUNCTION: LEGOINDY 0x00596190
    i32 ActionFromQuiet(i32 quiet_index) {
        i32 index;
        if (quiet_index == -1) {
            return -1;
        }
        for (index = 0; ActionPairTab[index].quiet_id != -1; ++index) {
            if (ActionPairTab[index].quiet_id == quiet_index) {
                return ActionPairTab[index].action_id;
            }
        }
        return -1;
    }

    // FUNCTION: LEGOINDY 0x005961f0
    i32 AmbientFromQuiet(i32 quiet_index) {
        i32 pair_index;

        if (quiet_index == -1) {
            return -1;
        }

        for (pair_index = 0; AmbientPairTab[pair_index * 2] != -1; pair_index++) {
            if (AmbientPairTab[pair_index * 2] == quiet_index) {
                return AmbientPairTab[pair_index * 2 + 1];
            }
        }
        return -1;
    }
}

// FUNCTION: LEGOINDY 0x00596240
extern "C" nusound_filename_info_s *ConfigureMusic(char *ignored_file, VARIPTR *cursor, VARIPTR *end) {
    nusound_filename_info_s *files;
    VARIPTR buffer;
    music_man.Initialise("audio\\music.cfg", NULL, cursor, *end);
    music_man.GetSoundFiles(&files, NULL);
    SfxMusicExtension = ".mib";
    buffer.addr = (cursor->addr + 3) & ~3u;
    *buffer.i32_ptr = 0;
    buffer.addr += offsetof(MUSIC_PAIR_ARENA, action_first);
    *buffer.i16_ptr = -1;
    ActionPairTab = (PC_MUSIC_ACTION_PAIR *)buffer.void_ptr;
    buffer.addr += offsetof(MUSIC_PAIR_ARENA, ambient_first) - offsetof(MUSIC_PAIR_ARENA, action_first);
    *buffer.i16_ptr = -1;
    AmbientPairTab = buffer.i16_ptr;
    buffer.addr += sizeof(MUSIC_PAIR_ARENA) - offsetof(MUSIC_PAIR_ARENA, ambient_first);
    *cursor = buffer;
    return files;
}

extern "C" { // GLOBAL: LEGOINDY 0x00932ebc
    static i32 CurrentMusicPair_Quiet = -1;
}

// FUNCTION: LEGOINDY 0x00596400
extern "C" i32 fun_00548c30() {
    return 0;
}

extern "C" { // GLOBAL: LEGOINDY 0x00932eb4
    static i32 MusicActive = -1;
    // GLOBAL: LEGOINDY 0x00932eb8
    static i32 MusicOnFlag = 1;
}

// FUNCTION: LEGOINDY 0x00596660
extern "C" void MusicClearAll() {
    MusicPlrsUnderAttack = 0;
    MusicActiveReset = 0;
    MusicActive = -1;
    sticky_attack_time = 0.0f;
    MusicSwapDelay = 0.0f;
    MusicSeekIndex = 0;
    PlayersUnderAttack = 0;
    MusicInside = 0;
    MusicFindCut = 0;
    MusicRestoreTrack = 0;
    MusicOnFlag = 1;
    MusicPlrsHoldAttack = 0;
    CurrentMusicPair_Quiet = -1;
}

extern "C" {}
