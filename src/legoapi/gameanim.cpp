// legoapi/gameanim.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include <stdio.h>
#include <string.h>
#include "gamelib/util/Utilities.h"
#include "legoapi/menus/screens/gamestatus_lsw.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
// GLOBAL: LEGOINDY 0x00acc3a8
GAMEANIMPROGRESS gameanimsysprogress = {0};

// FUNCTION: LEGOINDY 0x005e3290
void GameAnimSys_AllocateLevelProgressData(VARIPTR *buf, VARIPTR *end, i32 capacity, i32 level_count) {
    i32 i;

    if (buf == NULL || end == NULL) {
        return;
    }
    gameanimsysprogress.count = level_count;
    gameanimsysprogress.entry_size = capacity;
    gameanimsysprogress.entries = (u8 **)GameBufferAlloc(buf, end, level_count * sizeof(u8 *));
    if (gameanimsysprogress.entries != NULL) {
        for (i = 0; i < level_count; ++i) {
            gameanimsysprogress.entries[i] = (u8 *)GameBufferAlloc(buf, end, capacity);
        }
    }
}

// FUNCTION: LEGOINDY 0x005e3360
u8 *GameAnimSys_GetProgressData(i32 index) {
    if (index < 0 || index >= gameanimsysprogress.count) {
        return NULL;
    }
    return gameanimsysprogress.entries[index];
}

// FUNCTION: LEGOINDY 0x005e3380
void GameAnimSys_ClearProgress(i32 index) {
    u8 *progress;
    i32 i;

    if (index < 0 || index >= gameanimsysprogress.count) {
        return;
    }
    progress = gameanimsysprogress.entries[index];
    for (i = 0; i < gameanimsysprogress.entry_size; ++i) {
        progress[i] = 0;
    }
}

// FUNCTION: LEGOINDY 0x005e3630
GAMEANIMOBJPOOL *GameAnimSet_CreateObjectPool(VARIPTR *buf, VARIPTR *end, i32 object_data_size, i32 capacity) {
    GAMEANIMOBJPOOL *pool = NULL;
    i32 i;

    if (capacity != 0) {
        pool = (GAMEANIMOBJPOOL *)GameBufferAlloc(buf, end, sizeof(GAMEANIMOBJPOOL));
        if (pool != NULL) {
            pool->object_data_size = (u16)object_data_size;
            pool->capacity = (u16)capacity;
            pool->objects = (GAMEANIMOBJ *)GameBufferAlloc(buf, end, (u16)capacity * sizeof(GAMEANIMOBJ));
            if (object_data_size != 0) {
                pool->object_data = GameBufferAlloc(buf, end, pool->object_data_size * pool->capacity);
            }
            for (i = 0; i < pool->capacity; ++i) {
                pool->objects[i].next = pool->free_objects;
                pool->free_objects = &pool->objects[i];
            }
        }
    }
    return pool;
}

// FUNCTION: LEGOINDY 0x005e4510
f32 GameAnimSet_GetAnimPos(GAMEANIMOBJ *object) {
    f32 position = 0.0f;

    if (object != NULL && object->instance_animation != NULL && object->animation != NULL) {
        if (object->start_frame == object->end_frame) {
            position = 1.0f;
        } else {
            position = (object->instance_animation->ltime - object->start_frame) / (object->end_frame - object->start_frame);
            if (position < 0.0f) {
                position = 0.0f;
            } else if (position > 1.0f) {
                position = 1.0f;
            }
        }
    }
    return position;
}

// FUNCTION: LEGOINDY 0x005e4590
void GameAnimSet_SetAnimPos(GAMEANIMOBJ *object, f32 position) {
    if (object == NULL || object->instance_animation == NULL || object->animation == NULL) {
        return;
    }
    if (position < 0.0f) {
        position = 0.0f;
    }
    if (position > 1.0f) {
        position = 1.0f;
    }
    object->instance_animation->ltime = (object->end_frame - object->start_frame) * position + object->start_frame;
}
