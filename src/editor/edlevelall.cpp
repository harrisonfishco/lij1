// editor/edlevelall.cpp: placed by tools/new.py; file name from saga-pc.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

// saga's editor base class (ref/saga, editor/edlevelall.cpp - the Android
// tree has the editor code saga-pc lacks), trimmed to what its function
// proves: a field at 0x0c. The first two parameters are references it does
// not touch.
class BaseEditor {
  public:
    void Initialise(variptr_u &, variptr_u &, i32 value);

    unsigned char pad_00[0xc];
    i32 field_0x0c; // 0x0c
};

// from saga editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076bf50
void BaseEditor::Initialise(variptr_u &, variptr_u &, i32 value) {
    field_0x0c = value;
}

// saga-pc's SceneInstance (editor/edlevelall.cpp), trimmed to what these two
// prove: a name at 0x0c whose .data pointer is the only member read, and a
// visibility flag at 0xc0. The full class comes with the functions that need
// more of it.
class SceneInstance {
  public:
    void SetVisibility(i32 visible);
    const char *GetName() const;

    unsigned char pad_00[0xc];

    struct {
        char *data; // 0x0c: the only member read; GetName returns data + 1
    } name;

    unsigned char pad_10[0xb0];
    i32 visibility; // 0xc0
};

// FUNCTION: LEGOINDY 0x0076c080
i32 __stdcall Unk_0076c080(i32 a) {
    return 0;
}

// FUNCTION: LEGOINDY 0x0076c090
void __stdcall Unk_0076c090(i32 a) {
}

// GLOBAL: LEGOINDY 0x0097a6a4
extern f32 g_unk0097a6a4;

// FUNCTION: LEGOINDY 0x0076c370
void Unk_0076c370(f32 value) {
    g_unk0097a6a4 = value;
}

// FUNCTION: LEGOINDY 0x0076c380
f32 Unk_0076c380(void) {
    return g_unk0097a6a4;
}

// FUNCTION: LEGOINDY 0x0076e430
i32 Unk_0076e430(void) {
    return 0;
}

struct Unk_0076e4a0_s {
    u8 unk_00[0x30];
    i32 value; // 0x30
    void Set();
};

// FUNCTION: LEGOINDY 0x0076e4a0
void Unk_0076e4a0_s::Set() {
    value = 0;
}

// FUNCTION: LEGOINDY 0x0076e660
void __stdcall Unk_0076e660(i32 a) {
}

// FUNCTION: LEGOINDY 0x0076e670
void __stdcall Unk_0076e670(i32 a) {
}

// FUNCTION: LEGOINDY 0x0076ee20
void __stdcall Unk_0076ee20(i32 a, i32 b, i32 c, i32 d) {
}

// FUNCTION: LEGOINDY 0x0076f8f0
void __stdcall Unk_0076f8f0(i32 a) {
}

struct Unk_0076f980_s {
    u8 unk_00[0xc0];
    i32 value; // 0xc0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0076f980
i32 Unk_0076f980_s::Get() {
    return value;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076f990
void SceneInstance::SetVisibility(i32 visible) {
    visibility = visible;
}

// FUNCTION: LEGOINDY 0x0076fb50
void __stdcall Unk_0076fb50(i32 a, i32 b) {
}

// FUNCTION: LEGOINDY 0x0076fb60
void __stdcall Unk_0076fb60(i32 a, i32 b) {
}

// FUNCTION: LEGOINDY 0x007709d0
void Unk_007709d0(void) {
}

// FUNCTION: LEGOINDY 0x007709e0
void Unk_007709e0(void) {
}

// FUNCTION: LEGOINDY 0x007709f0
void Unk_007709f0(void) {
}

// FUNCTION: LEGOINDY 0x00770a30
void Unk_00770a30(void) {
}

// FUNCTION: LEGOINDY 0x00770a40
void Unk_00770a40(void) {
}

// FUNCTION: LEGOINDY 0x00770a50
void __stdcall Unk_00770a50(i32 a, i32 b, i32 c, i32 d) {
}

// FUNCTION: LEGOINDY 0x00770a60
void __stdcall Unk_00770a60(i32 a, i32 b) {
}

// FUNCTION: LEGOINDY 0x00770a70
i32 __stdcall Unk_00770a70(i32 a, i32 b, i32 c) {
    return 0;
}

// FUNCTION: LEGOINDY 0x00770c10
i32 __stdcall Unk_00770c10(i32 a, i32 b) {
    return 0;
}

// FUNCTION: LEGOINDY 0x00770cd0
void Unk_00770cd0(void) {
}

// FUNCTION: LEGOINDY 0x00770d20
i32 Unk_00770d20(void) {
    return 0;
}

struct Unk_00771450_s {
    u8 unk_00[0x60];
    i32 value; // 0x60
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00771450
i32 Unk_00771450_s::Get() {
    return value;
}

struct Unk_00771510_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00771510
i32 Unk_00771510_s::Get() {
    return value;
}

struct Unk_007715b0_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x007715b0
i32 Unk_007715b0_s::Get() {
    return value;
}

struct Unk_007715c0_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x007715c0
i32 Unk_007715c0_s::Get() {
    return value;
}

struct Unk_00771650_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_00771650_s();
};

// FUNCTION: LEGOINDY 0x00771650
Unk_00771650_s::Unk_00771650_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

struct Unk_00771660_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00771660
i32 Unk_00771660_s::Get() {
    return value;
}

struct Unk_00771730_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_00771730_s();
};

// FUNCTION: LEGOINDY 0x00771730
Unk_00771730_s::Unk_00771730_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

struct Unk_007717c0_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x007717c0
i32 Unk_007717c0_s::Get() {
    return value;
}

struct Unk_00771820_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00771820
i32 Unk_00771820_s::Get() {
    return value;
}

struct Unk_00771830_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00771830
i32 Unk_00771830_s::Get() {
    return value;
}

struct Unk_00771840_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_00771840_s();
};

// FUNCTION: LEGOINDY 0x00771840
Unk_00771840_s::Unk_00771840_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

struct Unk_00771850_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00771850
i32 Unk_00771850_s::Get() {
    return value;
}

struct Unk_007718d0_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    i32 Get();
};

// FUNCTION: LEGOINDY 0x007718d0
i32 Unk_007718d0_s::Get() {
    return value;
}

struct Unk_00771900_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00771900
i32 Unk_00771900_s::Get() {
    return value;
}

struct Unk_00771930_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00771930
i32 Unk_00771930_s::Get() {
    return value;
}

struct Unk_00771940_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_00771940_s();
};

// FUNCTION: LEGOINDY 0x00771940
Unk_00771940_s::Unk_00771940_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

struct Unk_00771950_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00771950
i32 Unk_00771950_s::Get() {
    return value;
}

struct Unk_00771a40_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00771a40
i32 Unk_00771a40_s::Get() {
    return value;
}

struct Unk_00771a50_s {
    u8 unk_00[0x4];
    i32 value; // 0x4
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00771a50
i32 Unk_00771a50_s::Get() {
    return value;
}

struct Unk_00771a60_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_00771a60_s();
};

// FUNCTION: LEGOINDY 0x00771a60
Unk_00771a60_s::Unk_00771a60_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

struct Unk_00771a70_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00771a70
i32 Unk_00771a70_s::Get() {
    return value;
}

struct Unk_00771a80_s {
    u8 unk_00[0x4];
    i32 value; // 0x4
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00771a80
i32 Unk_00771a80_s::Get() {
    return value;
}

struct Unk_00771b40_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00771b40
i32 Unk_00771b40_s::Get() {
    return value;
}

struct Unk_00771b50_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_00771b50_s();
};

// FUNCTION: LEGOINDY 0x00771b50
Unk_00771b50_s::Unk_00771b50_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

struct Unk_00771b60_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00771b60
i32 Unk_00771b60_s::Get() {
    return value;
}

struct Unk_00771c40_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00771c40
i32 Unk_00771c40_s::Get() {
    return value;
}

struct Unk_00771c70_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00771c70
i32 Unk_00771c70_s::Get() {
    return value;
}

struct Unk_00771c80_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_00771c80_s();
};

// FUNCTION: LEGOINDY 0x00771c80
Unk_00771c80_s::Unk_00771c80_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

struct Unk_00771c90_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00771c90
i32 Unk_00771c90_s::Get() {
    return value;
}

struct Unk_00771d30_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00771d30
i32 Unk_00771d30_s::Get() {
    return value;
}

struct Unk_00771d40_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_00771d40_s();
};

// FUNCTION: LEGOINDY 0x00771d40
Unk_00771d40_s::Unk_00771d40_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

struct Unk_00771d50_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00771d50
i32 Unk_00771d50_s::Get() {
    return value;
}

struct Unk_00771e30_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00771e30
i32 Unk_00771e30_s::Get() {
    return value;
}

struct Unk_00771e60_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00771e60
i32 Unk_00771e60_s::Get() {
    return value;
}

// FUNCTION: LEGOINDY 0x00772160
i32 __stdcall Unk_00772160(i32 a) {
    return 0;
}

// FUNCTION: LEGOINDY 0x00772170
void Unk_00772170(void) {
}

// FUNCTION: LEGOINDY 0x007721b0
void __stdcall Unk_007721b0(i32 a) {
}

// FUNCTION: LEGOINDY 0x007721c0
void __stdcall Unk_007721c0(i32 a) {
}

// FUNCTION: LEGOINDY 0x007721d0
void __stdcall Unk_007721d0(i32 a) {
}

struct Unk_00772310_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_00772310_s();
};

// FUNCTION: LEGOINDY 0x00772310
Unk_00772310_s::Unk_00772310_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

struct Unk_00772760_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_00772760_s();
};

// FUNCTION: LEGOINDY 0x00772760
Unk_00772760_s::Unk_00772760_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

struct Unk_007729a0_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_007729a0_s();
};

// FUNCTION: LEGOINDY 0x007729a0
Unk_007729a0_s::Unk_007729a0_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

struct Unk_007730b0_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_007730b0_s();
};

// FUNCTION: LEGOINDY 0x007730b0
Unk_007730b0_s::Unk_007730b0_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

struct Unk_00773bb0_s {
    u8 unk_00[0x18];
    i32 value; // 0x18
    i32 *Get();
};

// FUNCTION: LEGOINDY 0x00773bb0
i32 *Unk_00773bb0_s::Get() {
    return &value;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x00773dd0
const char *SceneInstance::GetName() const {
    return name.data != NULL ? name.data + 1 : NULL;
}
