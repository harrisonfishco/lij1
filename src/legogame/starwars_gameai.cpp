// legogame/starwars_gameai.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/core/input/gamepads.h"
#include "gameapi/ai/aisys/gameaiscript.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" i32 StarWars_MidSpecialMove_StartJump(AISYS *system, AIPACKET *packet, APIOBJECT *object) {
    GAMEOBJECT *owner = object->owner;
    if (owner->player.character_context == CHARACTER_CONTEXT_JUMP) {
        SetSpecialMove(owner, owner->ai_packet.special_move_node, NULL, 0);
        owner->ai_packet.movement_destination = owner->ai_packet.special_move_node->position;
        owner->ai_packet.movement_stopping_distance = 0.0f;
    } else {
        owner->player.pad->buttons_pressed |= GAMEPAD_JUMP;
        ((GAMEOBJECT *)object)->ai_collision_priority |= 0x4000;
    }
    return 1;
}

i32 StarWars_PrepareObstacle(AIPACKET *packet, APIOBJECT *object, i32 checks_unused) {
    i32 far_index;
    AIPATHNODE *near_node;
    AIPATHNODE *far_node;
    NUVEC offset;
    f32 radius;
    f32 distance;
    AIPATHCNX *destination;
    AIPATHCNX *current;
    f32 edge;
    i32 reset;

    if (packet->path_info.distance > 0.5f) {
        far_index = 0;
    } else {
        far_index = 1;
    }
    near_node = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[far_index == 0]];
    far_node = &packet->path_info.path->nodes[packet->path_info.connection->node_indices[far_index]];

    offset.x = far_node->position.x - near_node->position.x;
    offset.y = 0.0f;
    offset.z = far_node->position.z - near_node->position.z;
    radius = near_node->radius - packet->mover_height;
    if (radius < 0.0f) {
        radius = 0.0f;
    }
    NuVecScale(&offset, &offset, radius / packet->path_info.connection->horizontal_distance);
    NuVecAdd(&packet->movement_destination, &near_node->position, &offset);
    offset.x = packet->path_info.width;
    offset.y = 0.0f;
    offset.z = 0.0f;
    NuVecRotateY(&offset, &offset, packet->path_info.connection->rotation);
    NuVecAdd(&packet->movement_destination, &packet->movement_destination, &offset);
    packet->movement_stopping_distance = 0.0f;
    distance = NuVecXZDistSqr(&object->position, &packet->movement_destination, &offset);
    if (distance < ai_moveradius * ai_moveradius) {
        destination = packet->fallback_path_info.connection;
        current = packet->path_info.connection;
        reset = 0;
        if (destination == current) {
            edge = far_node->radius / current->horizontal_distance;
            if (far_index != 0) {
                if (packet->fallback_path_info.distance < 1.0f - edge) {
                    reset = 1;
                }
            } else if (packet->fallback_path_info.distance > edge) {
                reset = 1;
            }
        }
        if (reset) {
            packet->path_connection_state = 0;
        } else {
            if (packet->path_info.direction == far_index) {
                return 0;
            }
            switch (packet->path_connection_state) {
                case 0:
                    if (current->open == 0) {
                        packet->path_connection_state = 1;
                    }
                    break;
                case 1:
                    if (current->open != 0) {
                        SetSpecialMove(object->owner, far_node, NULL, 0);
                    }
                    break;
            }
        }
    } else {
        packet->path_connection_state = 0;
    }
    ((GAMEOBJECT *)object)->ai_collision_priority |= 0x2000;
    return 1;
}

extern "C" void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count, i16 z_rotation, i16 y_rotation);

struct Unk415c20Set {
    u8 pad0[0x2d0 - 0x0];
    i32 effect;
};

struct Unk415c20Debris {
    char pad0[8];
    Unk415c20Set *set; // 0x8
};

struct Unk415d00World {
    char pad0[0x138];
    void *debris;      // 0x138
    void *part_debris; // 0x13c
};

// from lb1 legogame/unk_00415b90.cpp
void FUN_00413300(char *part) {
    AddVariableShotDebrisEffect(((Unk415c20Debris *)((Unk415d00World *)WORLD)->debris)->set->effect, (nuvec_s *)((NUVEC *)(part + 0x88)), 2,
                                0, 0);
}

// from lb1 legogame/unk_00415b90.cpp
f32 Unk_004135c0(f32 x) {
    return (f32)ceil((f64)x);
}

// from lb1 legogame/unk_00415b90.cpp
f32 Unk_004135f0(f32 x) {
    return (f32)ceil((f64)x);
}
