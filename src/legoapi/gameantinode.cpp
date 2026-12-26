// legoapi/gameantinode.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "gameapi/edtools/edfile.h"
#include "legoapi/ai/game/gameantinode.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct antinode_s {  // size 0x40
    NUVEC position;          // 0x00
    f32 radius;              // 0x0c
    f32 min_y;               // 0x10
    f32 max_y;               // 0x14
    f32 extent_x;            // 0x18
    f32 extent_z;            // 0x1c
    f32 remaining_time;      // 0x20
    u32 user_data[3];        // 0x24
    u16 angle;               // 0x30
    u8 shape;                // 0x32
    u8 grid_min_x;           // 0x33
    u8 grid_min_z;           // 0x34
    u8 grid_max_x;           // 0x35
    u8 grid_max_z;           // 0x36
    u8 reserved_37;          // 0x37
    struct antinode_s *next; // 0x38
    u8 unknown_3c[4];        // 0x3c
} ANTINODE;

typedef struct antinode_sys_s { // size 0x18
    ANTINODE *nodes;            // 0x00
    ANTINODE *active;           // 0x04
    ANTINODE *free;             // 0x08
    WORLDINFO *world;           // 0x0c
    i32 capacity;               // 0x10
    i32 count;                  // 0x14
} ANTINODE_SYS;

typedef struct antinode_data_s { // size 0x24
    NUVEC position;              // 0x00
    f32 radius;                  // 0x0c
    f32 min_y;                   // 0x10
    f32 max_y;                   // 0x14
    f32 extent_x;                // 0x18
    f32 extent_z;                // 0x1c
    u16 angle;                   // 0x20
    u8 shape;                    // 0x22
    u8 mode;                     // 0x23
} ANTINODE_DATA;

/* The SDK's inline NuFabs (nufloat.h): a masked copy of the float bits. */
// Not paired with a LIJ1 address: the functions here need it.
static f32 GameantinodeFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

// FUNCTION: LEGOINDY 0x00636f30
void *GameAntnode_CreateSys(WORLDINFO *world, VARIPTR *buffer, VARIPTR *end, i32 count) {
    u32 node_bytes = (u32)count * sizeof(ANTINODE);
    u32 total_bytes = node_bytes + sizeof(ANTINODE_SYS);
    ANTINODE_SYS *system;
    ANTINODE *node;
    i32 i;
    buffer->addr = (buffer->addr + 15) & ~15u;
    if (count == 0 || buffer->addr + total_bytes > end->addr) {
        return NULL;
    }
    memset(buffer->void_ptr, 0, total_bytes);
    system = (ANTINODE_SYS *)buffer->void_ptr;
    buffer->addr += sizeof(ANTINODE_SYS);
    system->nodes = (ANTINODE *)buffer->void_ptr;
    system->capacity = count;
    system->world = world;
    system->free = system->nodes;
    node = system->nodes;
    for (i = 1; i < system->capacity - 1; ++i) {
        node->next = &system->nodes[i];
        node = node->next;
    }
    buffer->addr += node_bytes;
    return system;
}

// FUNCTION: LEGOINDY 0x00636fc0
void GameAntinode_UnregisterAntiNode(void *opaque_system, void *opaque_node) {
    ANTINODE_SYS *system = (ANTINODE_SYS *)opaque_system;
    ANTINODE *node = (ANTINODE *)opaque_node;
    ANTINODE *previous;
    if (!system || !system->active || !node) {
        return;
    }
    previous = system->active;
    if (previous == node) {
        system->active = previous->next;
        node->next = system->free;
        system->free = node;
    } else {
        while (previous->next) {
            if (previous->next == node) {
                previous->next = node->next;
                node->next = system->free;
                system->free = node;
                break;
            }
            previous = previous->next;
        }
    }
    --system->count;
}

// FUNCTION: LEGOINDY 0x00637720
void GameAntiNodeData_Init(void *opaque_data, nuhspecial_s *special) {
    GAME_ANTI_NODE_DATA *data = (GAME_ANTI_NODE_DATA *)opaque_data;
    NUVEC minimum;
    NUVEC maximum;
    NUMTX *matrix;
    f32 x;
    f32 z;
    f32 difference;
    f32 y;
    f32 temporary;
    if (data != NULL) {
        memset(data, 0, sizeof(*data));
        if (special != NULL && NuSpecialExistsFn(special)) {
            NuSpecialGetBounds(special, &minimum, &maximum);
            matrix = NuSpecialGetMtx(special);
            NuVecMtxTransform(&minimum, &minimum, matrix);
            NuVecMtxTransform(&maximum, &maximum, matrix);
            (temporary = ((maximum.x - minimum.x) * 0.5), *(u32 *)&x = *(u32 *)&temporary & 0x7fffffff);
            (temporary = ((maximum.z - minimum.z) * 0.5), *(u32 *)&z = *(u32 *)&temporary & 0x7fffffff);
            difference = GameantinodeFabs(x - z);
            if (difference < 0.01f) {
                data->shape = 0;
                data->radius = x;
            } else {
                data->shape = 1;
                if (x > z) {
                    data->radius = x;
                } else {
                    data->radius = z;
                }
            }
            data->extent_x = x;
            data->extent_z = z;
            (temporary = ((maximum.y - minimum.y) * 0.5), *(u32 *)&y = *(u32 *)&temporary & 0x7fffffff);
            data->min_y = -y;
            data->max_y = y;
        }
    }
}

// FUNCTION: LEGOINDY 0x00637870
void GameAntiNodeData_Read(void *opaque_data) {
    GAME_ANTI_NODE_DATA *data = (GAME_ANTI_NODE_DATA *)opaque_data;
    if ((u8)EdFileReadChar() <= 0) {
        return;
    }
    EdFileReadNuVec(&data->position);
    data->radius = EdFileReadFloat();
    data->min_y = EdFileReadFloat();
    data->max_y = EdFileReadFloat();
    data->extent_x = EdFileReadFloat();
    data->extent_z = EdFileReadFloat();
    data->angle = (u16)EdFileReadShort();
    data->shape = (u8)EdFileReadChar();
    data->mode = (u8)EdFileReadChar();
}

// FUNCTION: LEGOINDY 0x006378d0
void *GameAntinode_RegisterAntiNode(void *opaque_system, NUVEC *position, f32 radius, f32 extent_x, f32 extent_z, u16 angle, i32 shape,
                                    f32 duration) {
    ANTINODE_SYS *system = (ANTINODE_SYS *)opaque_system;
    ANTINODE *node;
    f32 size;
    if (system == NULL || system->free == NULL) {
        return NULL;
    }
    node = system->free;
    if (position != NULL) {
        node->position = *position;
    } else {
        node->position = v000;
    }
    node->radius = radius;
    node->extent_x = extent_x;
    node->extent_z = extent_z;
    node->min_y = node->position.y - default_path_heighttol;
    node->max_y = node->position.y + default_path_heighttol;
    node->shape = (u8)shape;
    node->angle = angle;
    node->remaining_time = duration;
    switch ((u8)shape) {
        case 1:
            size = node->extent_x > node->extent_z ? node->extent_x : node->extent_z;
            break;
        case 2:
            size = NuFsqrt(node->extent_x * node->extent_x + node->extent_z * node->extent_z);
            break;
        default:
            size = node->radius;
            break;
    }
    node->radius = size;
    GameAntinode_FindGridPosition(system->world, &node->position, size, size, &node->grid_min_x, &node->grid_min_z, &node->grid_max_x,
                                  &node->grid_max_z);
    system->free = node->next;
    node->next = system->active;
    ++system->count;
    system->active = node;
    return node;
}

// FUNCTION: LEGOINDY 0x006379f0
void *GameAntinode_RegisterAntiNodeUsingData(void *system, NUVEC *position, u16 angle, void *opaque_data, f32 duration, i32 disabled) {
    ANTINODE_DATA *data = (ANTINODE_DATA *)opaque_data;
    ANTINODE *node = NULL;
    NUVEC centre;
    if (disabled != 0 || (data->mode & 1) != 0) {
        return NULL;
    }
    if (system != NULL && position != NULL) {
        centre = data->position;
        NuVecRotateY(&centre, &centre, angle);
        NuVecAdd(&centre, &centre, position);
        node = (ANTINODE *)GameAntinode_RegisterAntiNode(system, &centre, data->radius, data->extent_x, data->extent_z,
                                                         (u16)(angle + data->angle), data->shape, duration);
        if (node != NULL) {
            node->min_y = data->min_y + position->y;
            node->max_y = data->max_y + position->y;
        }
    }
    return node;
}

// FUNCTION: LEGOINDY 0x00637ad0
void *GameAntinode_UpdateAntiNodeUsingData(void *opaque_system, ANTINODE *node, NUVEC *position, u16 angle, void *opaque_data, f32 duration,
                                           i32 disabled) {
    ANTINODE_SYS *system = (ANTINODE_SYS *)opaque_system;
    ANTINODE_DATA *data = (ANTINODE_DATA *)opaque_data;
    f32 radius;
    if (position && data) {
        if (data->mode & 1) {
            disabled = 1;
        }
        if (node) {
            if (disabled) {
                GameAntinode_UnregisterAntiNode(system, node);
                return NULL;
            }
            node->position = data->position;
            NuVecRotateY(&node->position, &node->position, angle);
            NuVecAdd(&node->position, &node->position, position);
            node->radius = data->radius;
            node->extent_x = data->extent_x;
            node->extent_z = data->extent_z;
            node->min_y = data->min_y + position->y;
            node->max_y = data->max_y + position->y;
            node->angle = (u16)(data->angle + angle);
            node->shape = data->shape;
            node->remaining_time = duration;
            switch (node->shape) {
                case 1:
                    radius = node->extent_x > node->extent_z ? node->extent_x : node->extent_z;
                    break;
                case 2:
                    radius = NuFsqrt(node->extent_x * node->extent_x + node->extent_z * node->extent_z);
                    break;
                default:
                    radius = node->radius;
                    break;
            }
            GameAntinode_FindGridPosition(system->world, &node->position, radius, radius, &node->grid_min_x, &node->grid_min_z,
                                          &node->grid_max_x, &node->grid_max_z);
        } else if (!disabled) {
            node = (ANTINODE *)GameAntinode_RegisterAntiNodeUsingData(system, position, angle, data, duration, 0);
        }
    }
    return node;
}
