// legogame/creature.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "gameapi/ai/aisys/gameaiscript.h"
#include "legoapi/actions/character/legoapi_tag.h"
#include "legoapi/ai/game/creature.h"
#include "legoapi/characters/core/charconfig.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/core/input/timer.h"
#include "legoapi/gizmo/object/gizmopickup.h"
#include "legoapi/gizmos/fx/gizmopickups.h"
#include "legoapi/gizmos/object/gizbuildits.h"
#include "legoapi/gizmos/transport/gizportal.h"
#include "legoapi/gizmos/traps/gizforce.h"
#include "legoapi/items/base/animpacket.h"
#include "legoapi/items/base/apiobject.h"
#include "legoapi/items/base/collection.h"
#include "legoapi/items/collect/batarang.h"
#include "legoapi/items/collect/minikits.h"
#include "legoapi/items/collect/shard.h"
#include "legoapi/items/collect/torpedo.h"
#include "legoapi/items/objects/game_obj.h"
#include "legoapi/items/objects/gameobjects.h"
#include "legoapi/gizmos/transport/teleport.h"
#include "legoapi/items/objects/grabber.h"
#include "legoapi/props/objects/legoapi_signal.h"
#include "legoapi/legoapi_types.h"
#include "legoapi/lib/camera.h"
#include "legoapi/lib/hub.h"
#include "legoapi/lib/text.h"
#include "legoapi/menus/core/panel.h"
#include "legoapi/menus/core/text.h"
#include "legoapi/menus/screens/customise.h"
#include "legoapi/menus/screens/shop.h"
#include "legoapi/misc/buffers.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/legoapi_status.h"
#include "legoapi/misc/supportall.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/props/doors/door.h"
#include "legoapi/props/objects/techno.h"
#include "legoapi/render/core/gameliball.h"
#include "legoapi/render/core/render.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/fx/edsplines.h"
#include "legoapi/render/fx/game_deb.h"
#include "legoapi/render/light/lighting.h"
#include "legoapi/render/light/shadow.h"
#include "legoapi/render/light/surfaces.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/area.h"
#include "legoapi/world/areas.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/episodeII.h"
#include "legoapi/world/levels/episodeIII.h"
#include "legoapi/world/levels/episodeV.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/mission.h"
#include "legoapi/world/world.h"
#include "legoapi/world/world_shared.h"
#include "legogame/batman_gameai.h"
#include "legogame/game.h"
#include "legogame/pcbatman.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nucamera.h"
#include "nu2api/nu3d/nugscn.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/NuMotionAccumFilter.h"
#include "nu2api/nucore/bgproc.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/nucore/nuhgobj.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nuang.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numath_includes.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/nuwin32/d3dCore.h"
#include "nu2api/nuwin32/pcapi.h"
#include <string.h>
#include "legoapi/actions/character/transform.h"
#include "legoapi/actions/movement/carrying.h"
#include "legoapi/characters/motion/camera.h"
#include "legoapi/gizmos/transport/grapples.h"

typedef struct SPECIAL_LAYER_s {
    i16 *character_id;
    const char *name;
    u32 mask;
} SPECIAL_LAYER;

// from lb1 legogame/unk_0041d1c0.cpp
i32 Unk0041a800(void) {
    return (*(i32 *)&characterbuffer_end) - (*(i32 *)&characterbuffer_base);
}

void DeactivateGameObject(GAMEOBJECT *object) {
    if (object == NULL) {
        return;
    }
    if (object->player.rider != NULL) {
        if ((object->flags_1f8 & 0x4000) != 0) {
            ReleaseTakeOver(object, 1);
        } else {
            KillGameObject(object->player.rider, KILL_REASON_REMOVED, 0);
        }
    }
    object->flags_1fc_word &= ~APIOBJECT_FLAG_CHARACTER;
    if (object->ai_packet.creature_index != AIPACKET_NO_CREATURE &&
        AIScriptSetBaseScriptStateByName(&object->ai_packet.script_processor, "InActive") != 0) {
        object->ai_packet.reset_mode = AIPACKET_RESET_INACTIVE;
        WORLD->ai_sys->creatures[object->ai_packet.creature_index].activation_type = 2;
    } else {
        object->ai_packet.reset_mode = AIPACKET_RESET_DISABLED;
    }
}

void DeactivateCharacter(char *name) {
    struct gameobject_s *object;
    if (Mission_Active(NULL) != NULL || name == NULL) {
        return;
    }
    object = GetNamedGameObject(WORLD->ai_sys, name);
    if (object != NULL && (FreePlay == 0 || object->creature)) {
        DeactivateGameObject(object);
    }
}

void SetGameObjectCharacterData(GAMEOBJECT *object) {
    CHARACTERDATA *data = object->character_data;
    object->origin_scale = data->model_scale;
    object->collision_radius_unscaled = data->collision_radius;
    object->character_bottom = data->bottom;
    object->character_top = data->top;
    ScaleGameObject(object);
}

struct GameObject_s {
    u8 pad0[0x1522 - 0x0];
    u8 hitpoints;  // 0x1522
    i8 current_hp; // 0x1523
    u8 pad1524[0x15b0 - 0x1524];
};

// from lb1 gameapi/unk_005c1280.cpp
void SetHitPoints(GameObject_s *obj, i32 hp) {
    obj->current_hp = (u8)hp;
    if ((i8)hp > (i32)(u32)obj->hitpoints) {
        obj->current_hp = obj->hitpoints;
    }
}

// from lb1 legogame/unk_0041d1c0.cpp
void FUN_0041b2c0(char *from, char *to) {
    *(u32 *)(to + 0x1114) = *(u32 *)(from + 0x1114);
    *(u32 *)(to + 0xb70) = *(u32 *)(from + 0xb70);
    *(u32 *)(to + 0xb74) = *(u32 *)(from + 0xb74);
    *(u32 *)(to + 0xb7c) = *(u32 *)(from + 0xb7c);
    *(u32 *)(to + 0x1130) = *(u32 *)(from + 0x1130);
    *(u32 *)(to + 0x1134) = *(u32 *)(from + 0x1134);
    *(u32 *)(to + 0x1118) = *(u32 *)(from + 0x1118);
    *(u8 *)(to + 0x1522) = *(u8 *)(from + 0x1522);
    *(u32 *)(to + 0x1328) = *(u32 *)(from + 0x1328);
    *(u32 *)(to + 0x1f8) = *(u32 *)(from + 0x1f8);
}

void ClearAICreatures() {
    i32 i;
    GAMEOBJECT *object = Obj;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
        if ((object->flags_1fc & APIOBJECT_FLAG_IN_USE) != 0 && object->creature) {
            FreeTorpedoPacket(&object->player.torpedo);
            RemoveGameObject(object, 1);
        }
    }
}

void StoreProgressAICharacter(LEVEL_PROGRESS *progress) {
    LEVEL_PROGRESS *saved = progress;
    GAMEOBJECT *object;
    i32 index;

    if (saved == NULL) {
        return;
    }
    object = Obj;
    saved->disabled_ai_object_mask[0] = 0;
    saved->disabled_ai_object_mask[1] = 0;
    for (index = 0; index < HIGHGAMEOBJECT; ++index, ++object) {
        if ((object->flags_1fc & APIOBJECT_FLAG_IN_USE) != 0 && object->creature &&
            object->ai_packet.reset_mode == AIPACKET_RESET_DISABLED) {
            u64 bit = (u64)1 << index;
            saved->disabled_ai_object_mask[0] |= (u32)bit;
            saved->disabled_ai_object_mask[1] |= (u32)(bit >> 32);
        }
    }
}

struct AIPATHCNX_s {                 // size 0x28
    u32 traversal_flags[2];          // 0x00
    u32 original_traversal_flags[2]; // 0x08
    u8 node_indices[2];              // 0x10
    i16 rotation;                    // 0x12
    u16 route_mask;                  // 0x14
    u8 open;                         // 0x16
    u8 last_search_checksum;         // 0x17
    f32 distance;                    // 0x18
    f32 horizontal_distance;         // 0x1c
    f32 max_horizontal_distance;     // 0x20
    u32 unknown_24;                  // 0x24
};

struct AIPATHNODE_s {            // size 0x5c
    char *name;                  // 0x00
    NUVEC position;              // 0x04
    f32 radius;                  // 0x10
    f32 radius_squared;          // 0x14
    f32 min_height;              // 0x18
    f32 min_height_offset;       // 0x1c
    f32 max_height;              // 0x20
    f32 max_height_offset;       // 0x24
    u8 connection_count;         // 0x28
    u8 flags;                    // 0x29
    u8 has_special;              // 0x2a
    u8 runtime_flags;            // 0x2b
    i16 path_flags;              // 0x2c
    u8 distance_cache_nodes[2];  // 0x2e
    u8 special_route_index;      // 0x30
    u8 pad_31[3];                // 0x31
    AIPATHCNX_s **connections;   // 0x34
    f32 distance_cache[2];       // 0x38
    nuhspecial_s special_handle; // 0x40
    NUVEC special_position;      // 0x4c
    u16 route_membership_mask;   // 0x58
    u16 route_boundary_mask;     // 0x5a
};

struct AIPATHROUTE_s {     // size 0x28
    char *name;            // 0x00
    u8 *node_routes;       // 0x04
    u8 *node_directions;   // 0x08
    u8 *exit_nodes;        // 0x0c
    u8 route_count;        // 0x10
    u8 exit_node_count;    // 0x11
    u8 pad_12[2];          // 0x12
    u8 **route_nodes;      // 0x14
    u32 character_mask[4]; // 0x18
};

// TCS layouts (saga-pc gameapi/ai/aisys/aisys.h), grown to LB1's sizes.
struct AIPATHNODELINK_s {    // size 0x4
    u8 node_index;           // 0x0
    u8 unknown_1;            // 0x1
    i16 special_route_index; // 0x2
};

struct AIPATH_s {                     // size 0xa8
    char name[0x10];                  // 0x00
    u8 node_count;                    // 0x10
    u8 flags;                         // 0x11
    u16 connection_count;             // 0x12
    u8 route_count;                   // 0x14
    u8 index;                         // 0x15
    u8 unknown_16[2];                 // 0x16
    u8 updated_node_bits[0x20];       // 0x18
    u8 previous_inside_node_bits[32]; // 0x38
    u8 inside_node_bits[0x20];        // 0x58
    u8 search_checksum;               // 0x78
    u8 search_reset_node;             // 0x79
    u8 special_route_count;           // 0x7a
    u8 unknown_7b;                    // 0x7b
    AIPATHNODE_s *nodes;              // 0x7c
    AIPATHCNX_s *connections;         // 0x80
    u8 **route_matrix;                // 0x84
    AIPATHROUTE_s *routes;            // 0x88
    AIPATHNODELINK_s *special_routes; // 0x8c
    NUVEC bounds_min;                 // 0x90
    NUVEC bounds_max;                 // 0x9c
};

struct AIPATHSPECIALROUTE_s { // size 0x8
    u8 path_count;            // 0x0
    u8 pad01[3];
    AIPATH_s **paths; // 0x4
};

struct AIPATHSYS_s {                      // size 0x10
    u8 path_count;                        // 0x00
    u8 pad01;                             // 0x01
    u16 special_route_count;              // 0x02
    AIPATH_s **paths;                     // 0x04
    AIPATH_s *active_path;                // 0x08
    AIPATHSPECIALROUTE_s *special_routes; // 0x0c
};

struct AICREATURE_s {
    u8 pad0[0xa8 - 0x0];
};

struct AILOCATOR_s {      // size 0x44
    char name[0x10];      // 0x00
    nuvec_s position;     // 0x10
    i32 rotation;         // 0x1c
    AIPATHINFO path_info; // 0x20
    i32 rotation_offset;  // 0x3c
    u8 pad40[4];          // 0x40
};

struct AILOCATORSET_s {
    u8 pad0[0x1c - 0x0];
};

struct AIAREA_s {
    u8 pad0[0x40 - 0x0];
};

struct Unk_AIPacketObj {
    GameObject_s *obj;            // 0x0
    struct AISCRIPTPROCESS_s *ai; // 0x4
    u8 pad8[0x25c - 0x8];
};

typedef Unk_AIPacketObj APIOBJECT_s;

struct AIROW_s {                  // size 0x38
    AIPATHINFO path_info;         // 0x00
    nuvec_s position;             // 0x1c
    i32 rotation;                 // 0x28
    AIPATHCNX_s *next_connection; // 0x2c
    u8 next_direction;            // 0x30
    u8 is_alive;                  // 0x31
    u8 pad32[2];

    union {
        u32 flags; // 0x34

        struct {
            u32 is_clockwise : 1;
            u32 is_turning : 1;
        };
    };
};

struct AIGROUP_s {       // size 0x144
    APIOBJECT_s *leader; // 0x000
    i16 rotation_speed;  // 0x004
    u8 row_count;        // 0x006
    u8 member_count;     // 0x007
    u8 count_across;     // 0x008
    u8 pad09[3];
    APIOBJECT_s *members[16]; // 0x00c
    i32 member_is_alive;      // 0x04c

    union {
        u32 flags; // 0x050

        struct {
            u32 flags_bits_0_1 : 2;
            u32 is_reversed : 1;
            u32 is_in_formation : 1;
            u32 is_row_turning : 1;
        };
    };

    AIROW_s rows[4]; // 0x054
    f32 radius;      // 0x134
    f32 x_spacing;   // 0x138
    f32 z_spacing;   // 0x13c
    f32 max_speed;   // 0x140
};

struct nugscn_s {
    u8 pad0[0x114 - 0x0];
};

struct AISYS_s {                  // size 0x16a4
    void *storage;                // 0x00
    VARIPTR storage_end;          // 0x04
    VARIPTR storage_cursor;       // 0x08
    i32 storage_size;             // 0x0c
    u8 pad10[0x21c - 0x10];       // 0x10
    AIPATHSYS_s *path_sys;        // 0x21c
    i32 creature_count;           // 0x220
    AICREATURE_s *creatures;      // 0x224
    NULISTHDR scripts;            // 0x228
    i32 locator_count;            // 0x230
    AILOCATOR_s *locators;        // 0x234
    i32 locator_set_count;        // 0x238
    AILOCATORSET_s *locator_sets; // 0x23c
    i32 area_count;               // 0x240
    AIAREA_s *areas;              // 0x244
    AIGROUP_s groups[16];         // 0x248
    i32 antinode_count;           // 0x1688
    AIANTINODE *antinodes;        // 0x168c
    u8 pad1690[0x1698 - 0x1690];
    APIOBJECT_s *player_1; // 0x1698
    APIOBJECT_s *player_2; // 0x169c
    nugscn_s *scene;       // 0x16a0
};

struct World0041e4f0 {
    u8 gap0[0x2bc4 - 0x0];
    void *ai;
};

struct AIPACKET_s {
    u8 pad0[0x200 - 0x0];
};

// from lb1 legogame/unk_0041d1c0.cpp
void FUN_0041b480(char *obj) {
    void **slot = (void **)(obj + 0x290);
    void *p = *slot;
    if (p != 0) {
        if (*(unsigned *)(obj + 0x1fc) & 0x1000) {
            AIScriptProcessorInit((AISYS *)(((World0041e4f0 *)WORLD)->ai), (AIPACKET *)slot, (AISCRIPTPROCESS *)slot, 0, 0, 0, 0,
                                  (AISCRIPT *)p, (AISTATE *)(*(int *)((char *)p + 0x3c)));
        } else {
            AIScriptProcessorInit((AISYS *)(((World0041e4f0 *)WORLD)->ai), (AIPACKET *)slot, (AISCRIPTPROCESS *)slot, 0, 0, "InActive", 0,
                                  (AISCRIPT *)p, 0);
        }
        *(int *)(obj + 0x2f4) = 0;
    }
}

void ResetCharacterIdle(GAMEOBJECT *object, i32 mode, i32 animation) {
    CHARACTERANIM_CONFIG *info;
    i32 minimum;
    i32 maximum;
    if (animation == ACTION_THROW_WAIT) {
        return;
    }
    object->idle_animation = (i16)animation;
    object->idle_animation_time = 0.0f;
    minimum = 0;
    if (object->character_model->action_animations[(i16)animation] != NULL) {
        info = object->character_model->animation_configs[(i16)animation];
        minimum = info->minimum_repetitions;
    }
    if (minimum > 0) {
        maximum = info->maximum_repetitions;
        if (maximum > minimum) {
            minimum += qrand() / (0xffff / (maximum - minimum) + 1);
        }
        object->idle_animation_limit =
            AnimDuration(object->id, object->idle_animation, 0.0f, 0.0f, 0) * (f64)minimum - animduration_blendouttime;
    } else {
        object->idle_animation_limit = (f32)((f64)qrand() * (f64)(1.0f / 65535.0f) * 7.0 + 8.0);
    }
    if (mode > 0) {
        object->idle_total_time = 0.0f;
        if (mode > 1) {
            object->previous_idle_animation = -1;
        }
    }
}

AREA_DATA *JEDI_ADATA = 0;
AREA_DATA *DOOKU_ADATA = 0;

i32 AnakinGreenSabre(GAMEOBJECT *object) {
    if (FreePlay == 0 && object->id == id_ANAKINPADAWAN && WORLD->area != NULL &&
        (WORLD->area == JEDI_ADATA || WORLD->area == DOOKU_ADATA)) {
        return 1;
    }
    return 0;
}

f32 ComplexShadowBase = 25.0f;

void ConfigureComplexShadow(GAMEOBJECT *object) {
    NUVEC direction;
    f32 distance;
    if (object != NULL) {
        direction.x = 65536.0f;
        direction.y = object->collision_position.y;
        direction.z = object->floor_height - 0.1f;
    } else {
        direction.x = 0.0f;
        direction.y = -ComplexShadowBase * 0.25;
        direction.z = 0.0f;
    }
    distance = VehicleArea != 0 ? 150.0f : 30.0f;
    NuRndrShadowDirCol(&direction, 0x17000000u, distance, distance);
}

GAMEOBJECT *GetOtherActivePlayer(GAMEOBJECT *object) {
    GAMEOBJECT *other;
    if (object == Player[0]) {
        other = Player[1];
    } else if (object == Player[1]) {
        other = Player[0];
    } else {
        return NULL;
    }
    if (other != NULL && (other->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        return other;
    }
    return NULL;
}

static SPECIAL_LAYER SpecialLayer[16] = {
    {&ID_DEFAULTCHARACTER_B, "magnetic_boots", 0},      {&ID_DEFAULTCHARACTER_B, "scuba_gear", 0},
    {&ID_DEFAULTCHARACTER_B, "hack_pack", 0},           {&ID_DEFAULTCHARACTER_B, "vacuum_gun", 0},
    {&ID_DEFAULTCHARACTER_B, "nextgen_limbs_green", 0}, {&ID_DEFAULTCHARACTER_B, "hires_limbs_green", 0},
    {&ID_DEFAULTCHARACTER_B, "lowres_limbs_green", 0},  {&ID_DEFAULTCHARACTER_B, "nextgen_limbs_white", 0},
    {&ID_DEFAULTCHARACTER_B, "hires_limbs_white", 0},   {&ID_DEFAULTCHARACTER_B, "lowres_limbs_white", 0},
    {&ID_DEFAULTCHARACTER_B, "nextgen_limbs_grey", 0},  {&ID_DEFAULTCHARACTER_B, "hires_limbs_grey", 0},
    {&ID_DEFAULTCHARACTER_B, "lowres_limbs_grey", 0},   {&ID_DEFAULTCHARACTER_B, "nextgen_limbs_blue", 0},
    {&ID_DEFAULTCHARACTER_B, "hires_limbs_blue", 0},    {&ID_DEFAULTCHARACTER_B, "lowres_limbs_blue", 0},
};

void FixUpLayers(void) {
    i32 model_index;
    i32 id;
    for (model_index = 0; model_index < apicharsys->loaded_model_count; ++model_index) {
        CHARACTER_MODEL_LAYERS *model = &apicharsys->models[model_index];
        PLAYERCHARACTERCONFIG *character = &GCDataList[model->model_id];
        i32 layer_index;
        for (layer_index = 0; layer_index < character->layer_count; ++layer_index) {
            character->layers[layer_index].hierarchy_layer_index =
                NuHGobjGetLayerIndex(character->layers[layer_index].name, model->hierarchy);
        }
    }

    for (model_index = 0; model_index < 16; ++model_index) {
        SpecialLayer[model_index].mask = 0;
        if (SpecialLayer[model_index].character_id != NULL) {
            id = *SpecialLayer[model_index].character_id;
            if (id != -1) {
                SpecialLayer[model_index].mask = 1u << LayerFromName(&GCDataList[id], SpecialLayer[model_index].name);
            }
        }
    }
}
