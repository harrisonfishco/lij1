// legogame/gameaiscript_00452ce0.cpp: ported from saga-pc (tools/mapping/port.py).
#define _CRT_SECURE_NO_DEPRECATE // NOLINT(readability-identifier-naming): VC8 CRT selector.
#include "gameapi/ai/aisys/gameaiscript.h"
#include "gameapi/part.h"
#include "legoapi/actions/character/legoapi_tag.h"
#include "legoapi/ai/core/aisysall.h"
#include "legoapi/ai/game/starwars_gameai.h"
#include "legoapi/characters/motion.h"
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/characters/motion/move.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/cutscenes/cutscenes.h"
#include "legoapi/cutscenes/gcutscn.h"
#include "legoapi/cutscenes/minicamcut.h"
#include "legoapi/gizmo/base/gizactions.h"
#include "legoapi/gizmo/base/gizflow.h"
#include "legoapi/gizmo/base/gizmessage.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/gizmo/object/gizbuildit.h"
#include "legoapi/gizmo/object/gizmoblowups.h"
#include "legoapi/gizmo/object/gizmopickup.h"
#include "legoapi/gizmo/object/takeoverobjects.h"
#include "legoapi/gizmos/door/spinner.h"
#include "legoapi/gizmos/object/hatmachine.h"
#include "legoapi/gizmos/door/zipups.h"
#include "legoapi/gizmos/fx/gizmopickups.h"
#include "legoapi/gizmos/object/gizobstacles.h"
#include "legoapi/gizmos/object/gizpanel.h"
#include "legoapi/gizmos/object/lever.h"
#include "legoapi/gizmos/object/newblowup.h"
#include "legoapi/gizmos/transport/grapples.h"
#include "legoapi/gizmos/traps/gizforce.h"
#include "legoapi/gizmos/trigger/gizspecial.h"
#include "legoapi/items/base/apiobject.h"
#include "legoapi/items/collect/batarang.h"
#include "legoapi/items/collect/bolt.h"
#include "legoapi/items/collect/bolts.h"
#include "legoapi/items/collect/shard.h"
#include "legoapi/items/collect/torpedo.h"
#include "legoapi/items/objects/cable.h"
#include "legoapi/items/objects/game_obj.h"
#include "legoapi/items/objects/gameobjects.h"
#include "legoapi/items/objects/objectsall.h"
#include "legoapi/legoapi_types.h"
#include "legoapi/lib/hub.h"
#include "legoapi/lib/text.h"
#include "legoapi/menus/core/gamemessages.h"
#include "legoapi/menus/core/hint.h"
#include "legoapi/menus/core/panel.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/props/objects/techno.h"
#include "legoapi/props/objects/zipup.h"
#include "legoapi/props/system/socksys.h"
#include "legoapi/render/core/gameliball.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/fx/edsplines.h"
#include "legoapi/render/fx/parts.h"
#include "legoapi/render/light/surfaces.h"
#include "legoapi/world/area.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/episodeI.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/mission.h"
#include "legoapi/world/missions.h"
#include "legoapi/world/world.h"
#include "legoapi/world/world_shared.h"
#include "legogame/game.h"
#include "legogame/startup.h"
#include "nu2api/nu3d/nucamera.h"
#include "nu2api/nu3d/nugscn.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nu3d/nulgtlaser.h"
#include "nu2api/nu3d/nuportal.h"
#include "nu2api/nu3d/nuspline.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/nucore/nulist.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nuang.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numath_includes.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nurand.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"

#include <float.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "legoapi/gizmos/door/gizspinner.h"
#include "legoapi/actions/character/speederchase.h"
#include "legoapi/world/levels/episodeIII.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

struct AISYS_s;

struct AISYS_s;

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_SetLocatorSet(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *s = NuStrIStr(args[i], "name=");
            if (s != 0) {
                process->locator_set = AIPathFindLocatorSet(WORLD->ai_sys, s + 5);
            } else if (NuStrICmp(args[i], "from_current_loc") == 0) {
                AILOCATOR *locator = process->locator;
                if (locator != 0) {
                    AISYS *ai = sys;
                    i32 index = locator - ai->locators;
                    for (i32 j = 0; j < ai->locator_set_count; j++) {
                        AILOCATORSET *set = &ai->locator_sets[j];
                        for (i32 k = 0; k < set->locator_count; k++) {
                            if (index == set->locator_entries[k]) {
                                process->locator_set = set;
                            }
                        }
                    }
                }
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_SnapToLocator(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **params, i32 param_count, i32 first_time,
                                    f32 dt) {
    GAMEOBJECT *obj = NULL;
    i32 personal = 0;
    i32 indexed = 0;
    i32 random_count = 0;
    i32 check_terrain = 1;
    char *name = NULL;
    char buf[64];
    if (first_time) {
        if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
            obj = packet->owner->objptr;
        }
        for (i32 i = 0; i < param_count; i++) {
            char *value;
            if ((value = NuStrIStr(params[i], "name")) != NULL) {
                name = value + 5;
            } else if (NuStrIStr(params[i], "personal") != NULL) {
                personal = 1;
            } else if (NuStrIStr(params[i], "indexed") != NULL) {
                indexed = 1;
            } else if ((value = NuStrIStr(params[i], "random")) != NULL) {
                random_count = (i32)AIParamToFloat(process, value + 9);
            } else if ((value = NuStrIStr(params[i], "character")) != NULL) {
                obj = GetNamedGameObject(sys, value + 10);
            } else if ((value = NuStrIStr(params[i], "player=")) != NULL) {
                i32 player = (i32)AIParamToFloat(process, value + 7) - 1;
                if ((u32)player <= 1) {
                    obj = Player[player];
                }
            } else if (NuStrIStr(params[i], "dont_check_terrain") != NULL) {
                check_terrain = 0;
            }
        }
        if (obj == NULL) {
            if (packet == NULL || packet->owner == NULL || packet->owner->objptr == NULL) {
                return 1;
            }
            obj = packet->owner->objptr;
        }
        if (obj != NULL) {
            AILOCATOR *loc = obj->ai_packet.locator;
            if (name != NULL) {
                if (indexed && obj->player_index != -1) {
                    sprintf(buf, "%s_%d", name, obj->player_index);
                } else if (personal && obj->character_data != NULL) {
                    sprintf(buf, "%s_%s", name, obj->character_data->name);
                } else if (random_count != 0) {
                    sprintf(buf, "%s_%d", name, NuRand(0) % random_count);
                } else {
                    sprintf(buf, name);
                }
                loc = AIPathFindLocator(sys, buf);
            }
            if (loc != NULL) {
                obj->position = loc->position;
                obj->ai_packet.terrain_origin = obj->position;
                obj->movement_angle = (u16)loc->rotation;
                obj->facing_angle = (u16)loc->rotation;
                obj->movement_facing_angle = (u16)loc->rotation;
                obj->ai_packet.path_info = loc->path_info;
                obj->collision_position = obj->position;
                obj->initial_position = obj->position;
                plr_lastpos = obj->collision_position;
                obj->start_position = obj->collision_position;
                ((APIOBJECT *)obj)->respawn_position = obj->position;
                ((APIOBJECT *)obj)->last_safe_position = obj->position;
                obj->ai_update_position = obj->position;
                obj->velocity = v000;
                InitSurfaceInfo(obj);
                if (check_terrain) {
                    SetObjOnSurface(obj, 0);
                }
            }
        }
    }
    return 1;
}

// from saga-pc src/legogame/gameaiscript.cpp
extern "C" i32 Action_BigJumpToLocator(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                       f32 param_6) {
    i32 index;
    GAMEOBJECT *object;
    i32 personal;
    i32 indexed;
    i32 random_count;
    char *name;
    f32 jump_factor;
    char *value;
    char locator_name[64];
    AILOCATOR *locator;

    jump_factor = 1.0f;
    personal = 0;
    indexed = 0;
    random_count = 0;
    name = NULL;
    if (packet == NULL || packet->owner == NULL || packet->owner->objptr == NULL) {
        return 1;
    }
    object = packet->owner->objptr;
    if (param_5 != 0) {
        processor->action_data_3 = processor->locator;

        for (index = 0; index < param_4; ++index) {
            value = NuStrIStr(params[index], "name");
            if (value != NULL) {
                name = value + 5;
            } else if (NuStrIStr(params[index], "personal") != NULL) {
                personal = 1;
            } else if (NuStrIStr(params[index], "indexed") != NULL) {
                indexed = 1;
            } else if ((value = NuStrIStr(params[index], "random")) != NULL) {
                random_count = (i32)(AIParamToFloat(processor, value + 7));
            } else if ((value = NuStrIStr(params[index], "jump_factor=")) != NULL) {
                jump_factor = AIParamToFloat(processor, value + 12);
                if (jump_factor < 0.0f) {
                    jump_factor = 0.0f;
                }
            }
        }

        if (name != NULL) {
            if (indexed != 0 && object != NULL && object->player_index != -1) {
                sprintf(locator_name, "%s_%d", name, object->player_index);
            } else if (personal != 0 && object != NULL && object->character_data != NULL) {
                sprintf(locator_name, "%s_%s", name, object->character_data->name);
            } else if (random_count != 0) {
                sprintf(locator_name, "%s_%d", name, NuRand(NULL) % random_count);
            } else {
                sprintf(locator_name, name);
            }
            processor->action_data_3 = AIPathFindLocator(sys, locator_name);
        }

        locator = (AILOCATOR *)processor->action_data_3;
        if (locator != NULL) {
            StartBigJump(object, &locator->position, 0, jump_factor, 1.0f, 0, 1);
            object->ai_packet.path_info = locator->path_info;
            object->ai_packet.last_path_position = locator->position;
        }
    }
    return object->player.character_context != CHARACTER_CONTEXT_BIG_JUMP;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_BigJump(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    f32 jump_factor = 1.0f;
    i32 slam = 0;
    i32 check_terrain = 0;
    i32 to_origin = 0;
    GAMEOBJECT *obj = NULL;
    GAMEOBJECT *target = NULL;
    i32 near_player = 0;
    NUVEC dest = {1000000000.0f, 1000000000.0f, 1000000000.0f};
    if (packet == NULL || packet->owner == NULL || packet->owner->objptr == NULL) {
        return 1;
    }
    obj = packet->owner->objptr;
    if (flags != 0) {
        for (i32 i = 0; i < argc; i++) {
            char *value;
            if (NuStrIStr(args[i], "jump_near_player") != NULL) {
                near_player = 1;
            } else if ((value = NuStrIStr(args[i], "tgt_character=")) != NULL) {
                target = GetNamedGameObject(sys, value + 14);
            } else if (NuStrICmp(args[i], "slam") == 0) {
                slam = 1;
            } else if (NuStrICmp(args[i], "to_origin") == 0) {
                to_origin = 1;
            } else if ((value = NuStrIStr(args[i], "jump_factor=")) != NULL) {
                jump_factor = AIParamToFloat(process, value + 12);
                if (jump_factor < 0.0f) {
                    jump_factor = 0.0f;
                }
            } else if ((value = NuStrIStr(args[i], "x=")) != NULL) {
                dest.x = AIParamToFloat(process, value + 2);
            } else if ((value = NuStrIStr(args[i], "y=")) != NULL) {
                dest.y = AIParamToFloat(process, value + 2);
            } else if ((value = NuStrIStr(args[i], "z=")) != NULL) {
                dest.z = AIParamToFloat(process, value + 2);
            } else if (NuStrIStr(args[i], "to_camera") != NULL) {
                NUVEC offset;
                dest = *&GameCam->position;
                offset = v001;
                NuVecRotateY(&offset, &offset, GameCam->yaw + 0x8000);
                NuVecScale(&offset, &offset, 5.0f);
                NuVecAdd(&dest, &offset, &dest);
            } else if (NuStrICmp(args[i], "check_terrain") == 0) {
                check_terrain = 1;
            }
        }
        if (to_origin && (obj->flags_1f8 & 0x400) && obj->ai_packet.creature_index != 0xff) {
            AICREATURE *creature = &(sys->creatures)[obj->ai_packet.creature_index];
            StartBigJump(obj, &creature->position, slam, jump_factor, 1.0f, 0, 0);
            obj->ai_packet.path_info = creature->path_info;
            obj->ai_packet.last_path_position = creature->position;
        } else if (target != NULL) {
            NUVEC *safe = &((APIOBJECT *)target)->last_safe_position;
            dest = *safe;
            if (near_player) {
                f32 radius = obj->ai->mover_height + target->ai->mover_height;
                NuVecSub(&dest, &dest, &obj->collision_position);
                NuVecNorm(&dest, &dest);
                NuVecScale(&dest, &dest, radius);
                dest.y = 0.0f;
                NuVecSub(&dest, safe, &dest);
            }
            StartBigJump(obj, &dest, slam, jump_factor, 1.0f, 0, 0);
            obj->ai_packet.path_info = *(AIPATHINFO *)((u8 *)target + 0x3e8);
            obj->ai_packet.last_path_position = *(NUVEC *)((u8 *)target + 0x404);
        } else if (dest.x != 1000000000.0 && dest.y != 1000000000.0 && dest.z != 1000000000.0) {
            StartBigJump(obj, &dest, slam, jump_factor, 1.0f, check_terrain, 0);
        } else {
            StartBigJump(obj, &obj->collision_position, slam, jump_factor, 1.0f, check_terrain, 0);
        }
    }
    return obj->player.character_context != 0x1f;
}

// from saga-pc src/legogame/gameaiscript.cpp
extern "C" i32 Action_SetDoomedEscapeLocator(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_count,
                                             i32 first_time, f32 elapsed) {
    i32 index;
    APIOBJECT *lookup;
    GAMEOBJECT *object;
    char *name;
    i32 personal;
    i32 indexed;
    i32 random_count;
    i32 take_damage;
    char *value;
    char locator_name[64];

    name = NULL;
    personal = 0;
    indexed = 0;
    random_count = 0;
    take_damage = 0;
    object = NULL;
    if (first_time) {
        if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
            object = packet->owner->objptr;
        }
        if (param_count == 0) {
            return 1;
        }
        for (index = 0; index < param_count; ++index) {
            value = NuStrIStr(params[index], "character=");
            if (value != NULL) {
                lookup = GetNamedGameObjectCallback != NULL ? GetNamedGameObjectCallback(system, value + 10) : NULL;
                object = lookup != NULL ? lookup->owner : NULL;
            } else if ((value = NuStrIStr(params[index], "name")) != NULL) {
                name = value + 5;
            } else if (NuStrIStr(params[index], "personal") != NULL) {
                personal = 1;
            } else if (NuStrIStr(params[index], "indexed") != NULL) {
                indexed = 1;
            } else if (NuStrIStr(params[index], "take_damage") != NULL) {
                take_damage = 1;
            } else if ((value = NuStrIStr(params[index], "random")) != NULL) {
                random_count = (i32)(AIParamToFloat(processor, value + 9));
            }
        }
        if (object != NULL) {
            object->flags_ef0 &= ~APIOBJECT_DOOMED_ESCAPE_TAKE_DAMAGE;
            object->doomed_escape_locator = NULL;
            if (name != NULL) {
                if (indexed && object->player_index != -1) {
                    sprintf(locator_name, "%s_%d", name, object->player_index);
                } else if (personal && object->character_data != NULL) {
                    sprintf(locator_name, "%s_%s", name, object->character_data->name);
                } else if (random_count != 0) {
                    sprintf(locator_name, "%s_%d", name, NuRand(NULL) % random_count);
                } else {
                    sprintf(locator_name, name);
                }
                object->doomed_escape_locator = AIPathFindLocator(system, locator_name);
                if (object->doomed_escape_locator != NULL) {
                    object->doomed_escape_take_damage = take_damage;
                }
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_SnapToPosition(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET *packet, char **args, int argc, int flags, f32 time) {
    NUVEC pos = {0.0f, 0.0f, 0.0f};
    i32 check_terrain = 1;
    i32 rotation = 0;
    GAMEOBJECT *obj = NULL;
    nuhspecial_s special = {0};
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    if (flags == 0) {
        return 1;
    }
    if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
        obj = packet->owner->objptr;
    }
    for (i32 i = 0; i < argc; i++) {
        char *value;
        if (NuStrIStr(args[i], "player1") != NULL || NuStrIStr(args[i], "player") != NULL) {
            obj = player;
        } else if (NuStrIStr(args[i], "player2") != NULL) {
            obj = player2;
        } else if ((value = NuStrIStr(args[i], "roty")) != NULL) {
            value += NuStrLen("roty") + 1;
            rotation = (i32)((i32)AIParamToFloat(process, value) * (f64)(65536.0f / 360.0f));

        } else if (NuStrICmp(args[i], "UseCurrentPos") == 0) {
            if (obj != NULL) {
                pos = obj->position;
            }
        } else if (NuStrICmp(args[i], "BehindCamera") == 0) {
            if (obj != NULL) {
                NUVEC offset = v001;
                pos = *&GameCam->position;
                NuVecRotateY(&offset, &offset, GameCam->yaw + 0x8000);
                NuVecScale(&offset, &offset, 2.0f);
                NuVecAdd(&pos, &offset, &pos);
            }
        } else if ((value = NuStrIStr(args[i], "special_xz")) != NULL) {
            char *name = value + NuStrLen("special_xz") + 1;
            NuSpecialFind(world->current_gscn, &special, name, 0);
            if (NuSpecialExistsFn(&special)) {
                NUVEC *p = NuSpecialGetDrawPos(&special);
                pos.x = p->x;
                pos.z = p->z;
            }
        } else if ((value = NuStrIStr(args[i], "special")) != NULL) {
            char *name = value + NuStrLen("special") + 1;
            NuSpecialFind(world->current_gscn, &special, name, 0);
            if (NuSpecialExistsFn(&special)) {
                NUVEC *p = NuSpecialGetDrawPos(&special);
                pos.x = p->x;
                pos.y = p->y;
                pos.z = p->z;
            }
        } else if ((value = NuStrIStr(args[i], "x")) != NULL) {
            value += NuStrLen("x") + 1;
            pos.x = AIParamToFloat(process, value);
        } else if ((value = NuStrIStr(args[i], "y")) != NULL) {
            value += NuStrLen("y") + 1;
            pos.y = AIParamToFloat(process, value);
        } else if ((value = NuStrIStr(args[i], "z")) != NULL) {
            value += NuStrLen("z") + 1;
            pos.z = AIParamToFloat(process, value);
        } else if (NuStrIStr(args[i], "dont_check_terrain") != NULL) {
            check_terrain = 0;
        }
    }
    if (obj == NULL) {
        return 1;
    }
    obj->position = pos;
    obj->movement_angle = rotation;
    obj->collision_position = obj->position;
    obj->initial_position = obj->position;
    obj->movement_angle = rotation;
    obj->facing_angle = rotation;
    obj->movement_facing_angle = rotation;
    plr_lastpos = obj->collision_position;
    obj->start_position = obj->collision_position;
    ((APIOBJECT *)obj)->respawn_position = obj->position;
    ((APIOBJECT *)obj)->last_safe_position = obj->position;
    obj->ai_update_position = obj->position;
    obj->velocity = v000;
    InitSurfaceInfo(obj);
    if (check_terrain) {
        SetObjOnSurface(obj, 0);
    }
    return 1;
}

i32 Action_SnapToOrigin(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5, f32 param_6) {
    i32 index;
    GAMEOBJECT *object;
    i32 check_terrain;
    char *value;
    AICREATURE *creature;

    object = NULL;
    check_terrain = 1;
    if (param_5 == 0) {
        return 1;
    }

    if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
        object = packet->owner->objptr;
    }
    for (index = 0; index < param_4; ++index) {
        value = NuStrIStr(params[index], "character");
        if (value != NULL) {
            object = GetNamedGameObjectInl(sys, value + 10);
        } else if (NuStrIStr(params[index], "dont_check_terrain") != NULL) {
            check_terrain = 0;
        }
    }

    if (object == NULL || !object->creature || object->ai_packet.creature_index == AIPACKET_NO_CREATURE) {
        return 1;
    }

    creature = &sys->creatures[object->ai_packet.creature_index];
    object->position = creature->position;
    object->movement_angle = (u16)creature->y_rotation;
    object->facing_angle = (u16)creature->y_rotation;
    object->movement_facing_angle = (u16)creature->y_rotation;
    object->ai_packet.path_info.flags_word &= ~1u;
    object->collision_position = object->position;
    object->initial_position = object->position;
    plr_lastpos = object->collision_position;
    object->start_position = object->collision_position;
    object->respawn_position = object->position;
    object->last_safe_position = object->position;
    object->ai_update_position = object->position;
    object->velocity = v000;
    InitSurfaceInfo(object);
    if (check_terrain != 0) {
        SetObjOnSurface(object, 0);
    }
    return 1;
}

i32 Action_SnapToSockPosition(AISYS *system, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 count, i32 first_time,
                              f32 elapsed) {
    GAMEOBJECT *object = NULL;
    SOCKPOSITION sock_position;
    NUVEC offset = {0.0f, 0.0f, 0.0f};
    NUVEC ring_offset;
    f32 distance = 0.0f;
    i32 party = 0;
    i32 from_end = 0;
    i32 sock_index = 0;
    i32 index;
    i32 spread;
    i32 random_angle;
    i32 heading;
    f64 weighted_term;
    f32 base_dx;
    f32 base_dy;
    f32 dx;
    f32 dy;
    char *value;

    if (first_time != 0) {
        if (packet != NULL && packet->owner != NULL && packet->owner->objptr != NULL) {
            object = packet->owner->objptr;
        }
        for (index = 0; index < count; ++index) {
            if (NuStrIStr(params[index], "player1") != NULL || NuStrIStr(params[index], "player") != NULL) {
                object = player;
            } else if (NuStrIStr(params[index], "player2") != NULL) {
                object = player2;
            } else if (NuStrIStr(params[index], "party") != NULL) {
                party = 1;
            } else if ((value = NuStrIStr(params[index], "roty")) != NULL) {
                AIParamToFloat(processor, value + 5);
            } else if ((value = NuStrIStr(params[index], "distance_from_end")) != NULL) {
                distance = AIParamToFloat(processor, value + 18);
                from_end = 1;
            } else if ((value = NuStrIStr(params[index], "distance")) != NULL) {
                distance = AIParamToFloat(processor, value + 9);
            } else if ((value = NuStrIStr(params[index], "sock")) != NULL) {
                sock_index = (i32)AIParamToFloat(processor, value + 5);
            } else if ((value = NuStrIStr(params[index], "dx")) != NULL) {
                AIParamToFloat(processor, value + 3);
            } else if ((value = NuStrIStr(params[index], "dy")) != NULL) {
                AIParamToFloat(processor, value + 3);
            }
        }
        if (from_end != 0) {
            sock_position.sock_index = -1;
            if (WORLD->sock_sys != NULL && (u32)sock_index <= 31u) {
                SetSockPostion(WORLD->sock_sys, &sock_position, sock_index, WORLD->sock_sys->socks[sock_index].length - 1, 1.0f);
            }
            if (sock_position.sock_index == -1) {
                return 1;
            }
        } else {
            SetSockPostion(WORLD->sock_sys, &sock_position, sock_index, 0, 0.0f);
            if (sock_position.sock_index == -1) {
                return 1;
            }
        }
        MoveSockPosition(WORLD->sock_sys, &sock_position, distance, &sock_position);
        weighted_term = (1.0 - (f64)NuRandFloat()) * ActionSnapWeightedRandomZero;
        base_dx = NuRandFloat() * ActionSnapWeightedRandomZero + weighted_term;
        weighted_term = (1.0 - (f64)NuRandFloat()) * ActionSnapWeightedRandomZero;
        base_dy = NuRandFloat() * ActionSnapWeightedRandomZero + weighted_term;
        heading = sock_position.heading;
        random_angle = NuRand(NULL) % 65536;
        for (index = 0, spread = 0; index < 8; ++index, spread += 65536) {
            if (party != 0) {
                object = Player[index];
            }
            if (object != NULL && (object->flags_1fc_word & APIOBJECT_FLAG_IN_USE) != 0 &&
                (object->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) != 0) {
                dx = base_dx;
                dy = base_dy;
                if (index > 1) {
                    ring_offset.x = 1.0f;
                    ring_offset.y = 0.0f;
                    ring_offset.z = 0.0f;
                    NuVecRotateZ(&ring_offset, &ring_offset, NuAngAdd(random_angle, spread / 3));
                    dx = ring_offset.x + base_dx;
                    dy = ring_offset.y + base_dy;
                }
                if (dx != 0.0f || dy != 0.0f) {
                    offset.x = dx;
                    offset.y = dy;
                    offset.z = 0.0f;
                    NuVecRotateX(&offset, &offset, sock_position.midpoint_pitch);
                    NuVecRotateY(&offset, &offset, NuAngAdd(heading, 0x8000));
                } else {
                    offset.x = offset.y = offset.z = 0.0f;
                }
                NuVecAdd(&offset, &offset, &sock_position.midpoint);
                object->position = offset;
                object->movement_angle = heading;
                object->facing_angle = heading;
                object->movement_facing_angle = heading;
                object->collision_position = object->position;
                object->initial_position = object->position;
                plr_lastpos = object->collision_position;
                object->start_position = object->collision_position;
                object->respawn_position = object->position;
                object->last_safe_position = object->position;
                object->ai_update_position = object->position;
                object->velocity = v000;
                InitSurfaceInfo(object);
                SetObjOnSurface(object, 0);
            }
            if (party == 0) {
                break;
            }
        }
    }
    return 1;
}

// from lb1 batman/aiactions_unk.cpp
extern "C" i32 Action_EngageObject(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char **params, i32 param_4, i32 param_5,
                                   f32 param_6) {
    GAMEOBJECT *object;
    i32 nearest = 0;
    char *name = NULL;
    if (packet == NULL || packet->owner == NULL || packet->owner->objptr == NULL) {
        return 1;
    }

    object = packet->owner->objptr;
    if (param_5 != 0) {
        i32 index;
        nuhspecial_s special;
        packet->movement_instruction_parameter = idealgoalrange;
        processor->action_data_5 = engagefiretime;

        for (index = 0; index < param_4; ++index) {
            char *value = NuStrIStr(params[index], "name");
            if (value != NULL) {
                name = value + 5;
            } else if ((value = NuStrIStr(params[index], "fireinterval")) != NULL) {
                processor->action_data_5 = AIParamToFloat(processor, value + 13);
            } else if (NuStrIStr(params[index], "nearest") != NULL) {
                nearest = 1;
            } else if (NuStrIStr(params[index], "predictive") != NULL) {
                processor->action_data_1 = 1;
            }
        }

        processor->action_timer = NuRandFloat() * processor->action_data_5;
        if (name != NULL) {
            if (nearest != 0) {
                nuhspecial_s specials[50];
                i32 special_count = NuSpecialFindSubstr(WORLD->current_gscn, specials, name, 50, 0);
                if (special_count != 0) {
                    f32 nearest_distance = 1.0e9f;
                    NUVEC difference;
                    for (index = 0; index < special_count; ++index) {
                        NUVEC *position = NuSpecialGetDrawPos(&specials[index]);
                        f32 distance = NuVecDistSqr(&packet->owner->position, position, &difference);
                        if (distance < nearest_distance) {
                            nearest_distance = distance;
                            processor->action_data_3 = position;
                        }
                    }
                }
            } else {
                if (NuSpecialFind(WORLD->current_gscn, &special, name, 1) != 0) {
                    processor->action_data_3 = NuSpecialGetDrawPos(&special);
                }
            }
        }

        if (processor->action_data_3 != NULL) {
            object->portal_flags |= APIOBJECT_ENGAGE_TARGET_NEW;
            object->player.quick_shoot_timer = NuRandFloat() * processor->action_data_5;
        }
    }

    if (processor->action_data_3 == NULL) {
        return 0;
    }

    packet->movement_look_target = (NUVEC *)processor->action_data_3;
    processor->action_timer -= param_6;
    object->engaged_position = *(NUVEC *)processor->action_data_3;
    object->portal_flags |= APIOBJECT_ENGAGE_OBJECT;
    object->portal_flags |= 0x80;
    if (processor->action_timer <= 0.0f) {
        object->predictive_aim = processor->action_data_1;
        processor->action_timer = NuRandFloat() * processor->action_data_5 + processor->action_data_5 * 0.5;
        object->player.pad->buttons_pressed |= GAMEPAD_ACTION;
    }
    return 0;
}
