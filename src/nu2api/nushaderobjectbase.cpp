// nu2api/nushaderobjectbase.cpp: placed by tools/new.py; file name
// unproven.

#include "nucore/common.h"
#include <stddef.h>

// saga-pc's NuShaderObject (0x4d8 bytes there), trimmed to what this
// function proves: the ref count at 0x04. The rest comes with the functions
// that need them.
struct NuShaderObject {
    unsigned char pad_00[0x4];
    i32 ref_count; // 0x04
};

// from saga-pc nu2api/nushaderobjectbase.cpp
// FUNCTION: LEGOINDY 0x00673ee0
void NuShaderObjectBaseDestroy(NuShaderObject *shader) {
    shader->ref_count = 0;
}
