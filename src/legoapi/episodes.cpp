// legoapi/episodes.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/world/levels/episode.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {}

extern "C" {
    EPISODEDATA *EDataList = 0;
    i32 EPISODECOUNT = 0;
}

i32 Episode_ContainsArea(i32 area_id, i32 *area_index) {
    i32 i;
    i32 j;
    for (i = 0; i < EPISODECOUNT; ++i) {
        EPISODEDATA *episode = &EDataList[i];
        for (j = 0; j < episode->area_count; ++j) {
            if (episode->area_ids[j] == area_id) {
                if (area_index != NULL) {
                    *area_index = j;
                }
                return i;
            }
        }
    }
    if (area_index != NULL) {
        *area_index = -1;
    }
    return -1;
}

struct Unk0061fcd0Obj {
    char pad0[4];
    i16 ids[10];
    u8 count;
};

struct Unk00648d80Area {
    u8 gap0[0x40 - 0x0];
    char name[0x20];
    i16 levels[14];
    u32 flags;
    u8 index;
    u8 level_count;
    u8 pad82[0x88 - 0x82];
    u16 time_trial_time;
    u8 pad8a[0xac - 0x8a];
};

typedef struct AREADATA_s {
    u8 pad0[0x7c - 0x0];
    u32 flags; // 0x7c
    u8 index;  // 0x80
    u8 pad81[0xb8 - 0x81];
} AREADATA;

extern "C" AREADATA_s *ADataList;

// from lb1 gameapi/unk_00648950.cpp
i32 FUN_0061fcd0(Unk0061fcd0Obj *o, u32 mask, u32 value) {
    i32 i;
    for (i = 0; i < o->count; i++) {
        Unk00648d80Area *a = &((Unk00648d80Area *)ADataList)[o->ids[i]];
        if ((a->flags & mask) == value) {
            return a->index;
        }
    }
    return -1;
}

extern "C" {}

extern "C" i32 Episode_FindByArea(i32 area) {
    for (i32 episode = 0; episode < EPISODECOUNT; ++episode) {
        for (i32 i = 0; i < EDataList[episode].area_count; ++i) {
            if (EDataList[episode].area_ids[i] == area) {
                return episode;
            }
        }
    }
    return -1;
}

extern "C" {}
