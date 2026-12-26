// nu2api/shader_compiler.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#define SAGA_SHADER_PARSER_TYPES
#include "nu2api/nu3d/ShaderManager.h"
#include "nu2api/nu3d/ShaderObjectKey.h"
#include <stdio.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// FUNCTION: LEGOINDY 0x00671720
bool PC_SHADER_MATERIAL_FILTER::HasNoExtraLayer() const {
    return false;
}

// FUNCTION: LEGOINDY 0x006717f0
bool PC_SHADER_MATERIAL_FILTER::HasNoExtraLighting() const {
    return false;
}

// FUNCTION: LEGOINDY 0x00671990
u8 PC_SHADER_MATERIAL_FILTER::HasUnfilteredLayerFlag22() const {
    return descriptor->layer.wind;
}

// FUNCTION: LEGOINDY 0x00671a10
u8 PC_SHADER_MATERIAL_FILTER::HasSelector0() const {
    return descriptor->selector.plant_wind;
}

// FUNCTION: LEGOINDY 0x00671a20
u8 PC_SHADER_MATERIAL_FILTER::HasSelector1() const {
    return descriptor->selector.wind_only;
}

/* Copies the next ';'-separated entry of list from *position into entry. */
// FUNCTION: LEGOINDY 0x00671f20
bool ShaderNextDirectory(const char *list, i32 *position, char *entry) {
    if (*position >= (i32)strlen(list)) {
        return false;
    }
    list += *position;
    while (*list != 0 && *list != ';') {
        *entry++ = *list++;
        ++*position;
    }
    *entry = 0;
    if (*list == ';') {
        ++*position;
    }
    return true;
}
