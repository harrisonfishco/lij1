// nu2api/PCInput.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#define _WIN32_WINNT 0x0501 // NOLINT(readability-identifier-naming): SDK-required Windows XP API selector.
#include <WbemIdl.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include "nu2api/nucore/nuapi.h"
#include "nu2api/nucore/nupad.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/platform_files.h"
#include "pc_fmv_native.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/*2975970..29759ef*/
extern const GUID PcWbemClassId = {0x4590f811, 0x1d3a, 0x11d0, {0x89, 0x1f, 0x00, 0xaa, 0x00, 0x4b, 0x2e, 0x24}};
extern const GUID PcWbemInterfaceId = {0xdc12a687, 0x737f, 0x11cf, {0x88, 0x4d, 0x00, 0xaa, 0x00, 0x4b, 0x2e, 0x24}};
// Uncompiled PC control-flow reconstruction. All indexed records require native initialized domains.
extern u8 PcMouseAxisModes[8];
extern "C" const char *PcKeyboardLayoutNames[256];
extern "C" char PcKeyboardLayoutText[512];

/* DIJOYSTATE2 (dinput.h): the joystick state whose axes ConfigureJoystickRanges gives a range, by offset. */
struct PC_DI_JOYSTATE2 {          // size 0x110
    LONG x;                       // 0x000
    LONG y;                       // 0x004
    LONG z;                       // 0x008
    LONG rx;                      // 0x00c
    LONG ry;                      // 0x010
    LONG rz;                      // 0x014
    LONG sliders[2];              // 0x018
    DWORD pov[4];                 // 0x020
    BYTE buttons[128];            // 0x030
    LONG velocity_x;              // 0x0b0
    LONG velocity_y;              // 0x0b4
    LONG velocity_z;              // 0x0b8
    LONG angular_velocity_x;      // 0x0bc
    LONG angular_velocity_y;      // 0x0c0
    LONG angular_velocity_z;      // 0x0c4
    LONG velocity_sliders[2];     // 0x0c8
    LONG acceleration_x;          // 0x0d0
    LONG acceleration_y;          // 0x0d4
    LONG acceleration_z;          // 0x0d8
    LONG angular_acceleration_x;  // 0x0dc
    LONG angular_acceleration_y;  // 0x0e0
    LONG angular_acceleration_z;  // 0x0e4
    LONG acceleration_sliders[2]; // 0x0e8
    LONG force_x;                 // 0x0f0
    LONG force_y;                 // 0x0f4
    LONG force_z;                 // 0x0f8
    LONG torque_x;                // 0x0fc
    LONG torque_y;                // 0x100
    LONG torque_z;                // 0x104
    LONG force_sliders[2];        // 0x108
};

/* DirectInput's C++ device interface, as far as ConfigureJoystickRanges calls it. */
struct PC_DI_DEVICE_INTERFACE {
    virtual HRESULT __stdcall QueryInterface(REFIID, void **) = 0;
    virtual ULONG __stdcall AddRef(void) = 0;
    virtual ULONG __stdcall Release(void) = 0;
    virtual HRESULT __stdcall GetCapabilities(PC_DI_CAPS *) = 0;
    virtual HRESULT __stdcall EnumObjects(void *, void *, DWORD) = 0;
    virtual HRESULT __stdcall GetProperty(REFGUID, PC_DI_PROPERTY_HEADER *) = 0;
    virtual HRESULT __stdcall SetProperty(REFGUID, const PC_DI_PROPERTY_HEADER *) = 0;
};

/* The SDK's inline NuFabs (nufloat.h): a masked copy of the float bits. */
static f32 PCInputFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

extern "C" {
    u8 PcMouseAxisModes[8] = {0};
}
extern u32 areaSuitBits;

struct GIZAIMESSAGE_s;
struct GIZAIMESSAGESYS_s;

extern "C" GIZAIMESSAGESYS_s *gizaimessagesys;

extern "C" GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, char *name, i32 a);

extern "C" GIZAIMESSAGE_s *LevAIMessage;

// from lb1 legogame/unk_0050bda0.cpp
void Unk_0050aef0(void) {
}

// from lb1 legogame/unk_0050bda0.cpp
void Unk_0050b9b0(void) {
}

// from lb1 legogame/unk_0050bda0.cpp
void Unk_0050b9e0(void) {
}

void FUN_0050ba10(void *world) {
    LevAIMessage = CheckGizAIMessage(gizaimessagesys, "FoundArk", 0);
}

extern "C" u32 g_unk009c8750;

extern "C" void fun_004cca40(void) {
    g_unk009c8750 = 0xffffffff;
    areaSuitBits = 0xffffffff;
}

extern char g_unk009c8bac[];

extern char g_unk009c8bbc;

void Unk_0050cb00(void) {
}

extern char g_unk009c8760;

// from lb1 legogame/unk_0050bda0.cpp
i32 FUN_0050cfe0() {
    return g_unk009c8760 != 0;
}

// from lb1 legogame/unk_0050d740.cpp
static i32 PickNextDiscoTile(i32 value, i32 exclude) {
    i32 list[16];
    i32 count = 0;
    i32 i;
    for (i = 0; i < g_unk009c8bbc; i++) {
        if (i != exclude && g_unk009c8bac[i] == value) {
            list[count++] = i;
        }
    }
    if (count != 0) {
        return list[NuRand(0) % count];
    }
    return -1;
}

i32 Unk_InlineUser_0050d740(i32 value, i32 exclude) {
    return PickNextDiscoTile(value, exclude);
}

struct Unk_0050e490_s {
    u8 unk_00[0x475];
    u8 value; // 0x475
    u8 Get();
};

u8 Unk_0050e490_s::Get() {
    return value;
}

void Unk_0050e950(void) {
}

void Unk_005109e0(void) {
}

void Unk_00511dc0(void) {
}

typedef enum _D3DTEXTUREFILTERTYPE D3DTEXTUREFILTERTYPE;
struct RtView;
struct D3DSurfaceHolder;

// The methods of g_d3dCoreGrab's class; the data layout is CD3DCoreGrab.
class CD3DCore {
  public:
    void FUN_0052b0e0(char flag);
    void FUN_0052b1c0();
    i32 FUN_0052bac0();
    i32 FUN_0052bae0();
    void FUN_0052bb00(char a, char b, i32 mode);
    void FUN_0052b200();
    void FUN_0052d040();
    void FUN_0052df40(u32 color);
    void FUN_0052ddc0(char flag);
    void FUN_0052b150(char *target, D3DTEXTUREFILTERTYPE filter);
    void FUN_0052d130(RtView *rt, i32 index);
    void SetDepthSurfaceFrom(D3DSurfaceHolder *holder);
    i32 FUN_0052b020();
    void DrawGrid();
    void FUN_0052b2f0(char flag);
    void FUN_0064f2a0(char flag);
    void FUN_0052b470(f32 *mtx, f32 fov, f32 width, f32 depth, f32 farDepth, char flag);
};

// D3DVIEWPORT9 and D3DDISPLAYMODE without the DirectX headers.
struct D3DCOREVIEWPORT_s { // size 0x18
    u32 x, y;
    u32 width, height;
    f32 min_z, max_z;
};

struct D3DCOREMODE_s { // size 0x10
    u32 width, height;
    u32 refresh_rate;
    u32 format;
};

// The whole CD3DCore layout as its constructor writes it.
struct CD3DCoreGrab { // size 0x754
    u32 f0;
    u32 d3d;      // 0x004
    void *device; // 0x008
    i32 adapter;  // 0x00c

    struct { // D3DCAPS9
        u32 unknown_00[15];
        u32 texture_caps;        // 0x04c
        u32 texture_filter_caps; // 0x050
        u32 unknown_44[10];
        u32 max_anisotropy; // 0x07c
        u32 unknown_70[6];
        u32 stencil_caps; // 0x098
        u32 unknown_8c[3];
        u32 max_simultaneous_textures; // 0x0a8
        u32 unknown_9c[37];
    } caps; // 0x010

    struct {                    // D3DPRESENT_PARAMETERS
        u32 back_buffer_width;  // 0x140
        u32 back_buffer_height; // 0x144
        i32 back_buffer_format; // 0x148
        u32 unknown_0c[5];
        i32 windowed; // 0x160
        u32 unknown_24[5];
    } parameters; // 0x140

    D3DCOREVIEWPORT_s viewport; // 0x178
    u8 pad190[0x1a8 - 0x190];
    u32 f1a8;

    struct { // D3DADAPTER_IDENTIFIER9
        char driver[0x200];
        char description[0x200];
        char device_name[0x20];
        u32 driver_version[2];
        i32 vendor_id; // 0x5d4
        i32 device_id; // 0x5d8
        u32 unknown_430[7];
    } identifier; // 0x1ac

    u32 device_type;    // 0x5f8
    u32 creation_flags; // 0x5fc
    u8 f600;
    u32 present_result;         // 0x604
    D3DCOREMODE_s desktop_mode; // 0x608
    u32 mode_count;             // 0x618
    void *modes;                // 0x61c
    i32 current_mode;           // 0x620
    u32 aspect_mode;            // 0x624
    f32 aspect;                 // 0x628
    i32 aspect_mode2;           // 0x62c
    f32 aspect2;                // 0x630
    u8 f634;
    i32 multisample_index; // 0x638
    u8 multisample_tested; // 0x63c
    i32 quality[5];        // 0x640
    u8 pad654[4];
    u32 f658;
    u32 f65c;
    u32 f660;
    u8 requested_windowed;      // 0x664
    i32 next_mode;              // 0x668
    u8 next_vsync;              // 0x66c
    i32 next_multisample;       // 0x670
    u16 requested_target_count; // 0x674
    u8 pad676[0x68c - 0x676];
    u32 buffers[12];        // 0x68c
    u32 grid_rows;          // 0x6bc
    u32 grid_columns;       // 0x6c0
    u32 counts[10];         // 0x6c4
    u32 textures[4];        // 0x6ec
    u32 target_surfaces[4]; // 0x6fc
    i32 target_kinds[4];    // 0x70c
    u16 target_count;       // 0x71c
    u32 surfaces[4];        // 0x720
    u32 target_cache[4];    // 0x730
    i32 f740;               // 0x740
    i32 f744;
    i32 f748;
    i32 f74c;
    u8 f750;
    char f751;

    CD3DCoreGrab();
    // noinline: the atexit stub jumps to 0x52d440.
    ~CD3DCoreGrab();
};

extern CD3DCoreGrab g_d3dCoreGrab;

// from lb1 nu2api/nu3d/unk_006e8ec0.cpp
void FUN_00513db0(char flag) {
    ((CD3DCore *)&g_d3dCoreGrab)->FUN_0064f2a0(flag);
}

void Unk_00515460(void) {
}

void Unk_00515470(void) {
}

struct Unk_00515570_s {
    u8 unk_00[0x408];
    u8 value; // 0x408
    u8 Get();
};

u8 Unk_00515570_s::Get() {
    return value;
}

struct Unk_00515580_s {
    u8 unk_00[0x30];
    i32 value; // 0x30
    i32 Get();
};

i32 Unk_00515580_s::Get() {
    return value;
}

struct Unk_00515590_s {
    u8 unk_00[0x4e0a];
    u8 value; // 0x4e0a
    void Set(u8 v);
};

void Unk_00515590_s::Set(u8 v) {
    value = v;
}

struct Unk_005155a0_s {
    u8 unk_00[0x4e54];

    struct {
        u8 action_keys_active;
        u8 pad[0x17c - 1];
    } devices[14]; // 0x4e54

    void SetActionKeysActive(i32 port, u8 active);
};

// from lb1 legogame/unk_0051e910.cpp
void Unk_005155a0_s::SetActionKeysActive(i32 port, u8 active) {
    devices[port].action_keys_active = active;
}

struct Unk_005155c0_s {
    u8 unk_00[0x657c];
    i32 value; // 0x657c
    void Set(i32 v);
};

void Unk_005155c0_s::Set(i32 v) {
    value = v;
}

struct Unk_005155d0_s {
    u8 unk_00[0x657c];
    i32 value; // 0x657c
    i32 Get();
};

i32 Unk_005155d0_s::Get() {
    return value;
}

struct Unk_005156e0_s {
    u8 unk_00[0x66d0];
    i32 value; // 0x66d0
    void Set();
};

void Unk_005156e0_s::Set() {
    value = 0;
}

struct ThresholdView {
    char pad0[0x656c];
    i32 axis_threshold;
    i32 motion_threshold;
    f32 ramp_seconds;
    void SetThresholds(f32 threshold, i32 motion, f32 ramp);
};

// from lb1 legogame/unk_0051e910.cpp
void ThresholdView::SetThresholds(f32 threshold, i32 motion, f32 ramp) {
    if (threshold >= 0.0f && threshold <= 1.0f) {
        axis_threshold = (i32)(threshold * 32767.0);
    }
    if (motion > 0) {
        motion_threshold = motion;
    }
    if (ramp >= 0.0f) {
        ramp_seconds = ramp;
    }
}

void PC_INPUT_RUNTIME::SetMouseAxisModes(u8 x_mode, u8 y_mode, u8 wheel_mode) {
    memset(PcMouseAxisModes, 0, sizeof(PcMouseAxisModes));
    PcMouseAxisModes[0] = x_mode;
    PcMouseAxisModes[1] = y_mode;
    PcMouseAxisModes[2] = wheel_mode;
}

extern "C" {
    static PC_INPUT_RUNTIME *nu_input_state = 0;
}

extern "C" PC_INPUT_RUNTIME *PcInputGetRuntime(void) {
    return nu_input_state;
}

i32 PC_INPUT_RUNTIME::FindConfigRecord(PC_INPUT_CONFIG *records, i32 count, PC_INPUT_CONFIG *config) {
    for (i32 index = 0; index < count; ++index) {
        if (config->product_id == records[index].product_id && config->key == records[index].key) {
            return index;
        }
    }
    return -1;
}

i32 PC_INPUT_RUNTIME::ConfigChecksumStep(i32 previous, i32 value) {
    if (previous & 0x80000000) {
        return (previous * 2 + 1) ^ value ^ 0x12345678;
    }
    return (previous * 2) ^ value ^ 0x12345678;
}

i32 PC_INPUT_RUNTIME::FindPrimaryConfig(PC_INPUT_CONFIG *config) {
    for (i32 index = 0; index < 64; ++index) {
        if (config->product_id == primary[index].product_id && config->key == primary[index].key) {
            return index;
        }
    }
    return -1;
}

void PC_INPUT_RUNTIME::PromoteConfig(PC_INPUT_CONFIG *records, i32 count, PC_INPUT_CONFIG *config) {
    i32 index = 0;
    for (; index < count; ++index) {
        if (config->product_id == records[index].product_id && config->key == records[index].key) {
            break;
        }
    }
    if (index == count) {
        index = count - 1;
    }
    if (index > 0) {
        PCByteCopy(records + 1, records, index * sizeof(*records));
    }
    PCByteCopy(records, config, sizeof(*records));
}

void PC_INPUT_RUNTIME::PromotePrimaryConfig(PC_INPUT_CONFIG *config) {
    PromoteConfig(primary, 64, config);
}

void PC_INPUT_RUNTIME::fun_006d3980(i32) {
}

void PC_INPUT_RUNTIME::InitConfiguration() {
    char directory[1024];
    /* Retail passes only the folder; the two missing %s read the company and product arguments that
       PcGetUserFolder left on the stack (cdecl cleanup is deferred). */
    sprintf(directory, "%s\\%s\\%s\\", PcGetUserFolder(PcCompanyName, PcProductName));
    memset(primary, 0, sizeof(primary));
    ReadConfiguration(primary, directory);
}

void PC_INPUT_RUNTIME::fun_006d3b10(i32) {
}

void PC_INPUT_RUNTIME::SanitizeConfigName(const char *name, char *destination) {
    PCByteCopy(destination, name, 63);
    destination[63] = 0;
    char *out = destination;
    for (char *in = destination; *in; ++in) {
        char c = *in;
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_') {
            *out++ = c;
        }
    }
    *out = 0;
}

const char *PcInputBindingKindNames[14] = {"NOTSET",          "PADDIGITAL",      "PADANALOGUEPOS", "PADANALOGUENEG", "MOUSEDIGITAL",
                                           "MOUSEMOVEPOS",    "MOUSEMOVENEG",    "KEYDIGITAL",     "KEYDIGITALPOS",  "KEYDIGITALNEG",
                                           "KEYANALOGUEPAIR", "PADANALOGUEPAIR", "FORCEDMOUSEX",   "FORCEDMOUSEY"};

void PC_INPUT_RUNTIME::FormatConfigText(char *destination, PC_INPUT_CONFIG *config) {
    char text[256];
    char part[256];
    char character[2];
    sprintf(text, "\t\"%s\",\t0x%x,%d,%d, {", config->name, config->product_id, config->guid_data2, config->guid_data3);
    for (i32 i = 0; i < 8; ++i) {
        i32 c = config->guid_data4[i];
        if (c < 32) {
            sprintf(part, "%d", c);
            strcat(text, part);
        } else {
            character[0] = (char)c;
            character[1] = 0;
            sprintf(part, "'%s'", character);
            strcat(text, part);
        }
        if (i < 7) {
            strcat(text, ",");
        } else {
            strcat(text, "}, //Guid stuff\n");
        }
    }
    NuStrCpy(destination, text);
    sprintf(text, "\t%d,%d,%d,%d,%d,%d,0,0,\t//NumButtons etc.\n", config->button_count, config->pov_count, config->axis_count,
            config->deadzone, config->alternate_deadzone, config->key);
    NuStrCat(destination, text);
    NuStrCpy(text, "\t");
    for (i32 i = 0; i < 4; ++i) {
        sprintf(part, "%s,%d,%d, ", PcInputBindingKindNames[config->axes[i][0]], config->axes[i][1], config->axes[i][2]);
        NuStrCat(text, part);
    }
    NuStrCat(text, "//analogue thumb sticks\n");
    NuStrCat(destination, text);
    NuStrCpy(text, "\t");
    for (i32 i = 0; i < 4; ++i) {
        sprintf(part, "%s,%d,%d, ", PcInputBindingKindNames[config->axis_bindings[i][0]], config->axis_bindings[i][1],
                config->axis_bindings[i][2]);
        NuStrCat(text, part);
    }
    NuStrCat(text, "//analogue shoulder buttons\n");
    NuStrCat(destination, text);
    NuStrCpy(text, "\t");
    for (i32 i = 0; i < 4; ++i) {
        sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]], config->buttons[i][1]);
        NuStrCat(text, part);
    }
    NuStrCat(text, "//l2,r2,l1,r1\n");
    NuStrCat(destination, text);
    NuStrCpy(text, "\t");
    for (i32 i = 4; i < 8; ++i) {
        sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]], config->buttons[i][1]);
        NuStrCat(text, part);
    }
    NuStrCat(text, "//rup,rright,rdown,rleft\n");
    NuStrCat(destination, text);
    NuStrCpy(text, "\t");
    for (i32 i = 8; i < 12; ++i) {
        sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]], config->buttons[i][1]);
        NuStrCat(text, part);
    }
    NuStrCat(text, "//select,l3,r3,start\n");
    NuStrCat(destination, text);
    NuStrCpy(text, "\t");
    for (i32 i = 12; i < 16; ++i) {
        sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]], config->buttons[i][1]);
        NuStrCat(text, part);
    }
    NuStrCat(text, "//lup,lright,ldown,lleft\n");
    NuStrCat(destination, text);
}

struct Unk_00516780_s {
    u8 unk_00[0x6578];
    i32 value; // 0x6578
    void Set(i32 v);
};

void Unk_00516780_s::Set(i32 v) {
    value = v;
}

i32 PC_INPUT_RUNTIME::fun_006d4790(i32) {
    return 0;
}

void PC_INPUT_RUNTIME::InitXInputCaps(const PC_XINPUT_CAPABILITIES *caps, PC_INPUT_DEVICE *record) {
    record->pov_count = 0;
    record->button_count = 0;
    record->axis_count = 5;
    if (record->product.Data1 == 0x028e045e || record->product.Data1 == 0x0719045e) {
        record->button_count = 10;
        record->pov_count = 1;
        record->left_trigger = 0xffff;
        record->right_trigger = 0xffff;
    } else {
        record->left_trigger = caps->motor_left;
        record->right_trigger = caps->motor_right;
        for (i32 bit = 0; bit < 32; ++bit) {
            if (caps->gamepad.buttons & (1 << bit)) {
                ++record->button_count;
            }
        }
        if ((caps->gamepad.buttons & 15) == 15) {
            record->button_count -= 4;
            record->pov_count = 1;
        }
    }
}

// Native input_runtime.cpp member.
void PC_INPUT_RUNTIME::NormalizeAxisPair(i16 *x, i16 *y) {
    f32 vx = (f32)*x;
    f32 vy = (f32)*y;
    f32 ax = PCInputFabs(vx);
    f32 ay = PCInputFabs(vy);
    f32 square = ax * ax + ay * ay;
    f32 magnitude = NuFsqrt(square);
    f32 ratio;
    if (ay > ax) {
        ratio = (f32)(32767.0 / ay);
    } else if (ax != 0.0f) {
        ratio = (f32)(32767.0 / ax);
    } else {
        ratio = 1.0f;
    }
    f32 scale = ratio * magnitude;
    ratio = (f32)(scale * 0.000030517578125);
    vx = ratio * vx;
    vy = ratio * vy;
    if (vx < -32767.0) {
        vx = -32767.0f;
    }
    if (vx > 32767.0) {
        vx = 32767.0f;
    }
    if (vy < -32767.0) {
        vy = -32767.0f;
    }
    if (vy > 32767.0) {
        vy = 32767.0f;
    }
    *x = (i16)(i32)vx;
    *y = (i16)(i32)vy;
}

struct PC_INPUT_CMD {
    i8 active;
    i8 axis;
    i8 button;
    i8 pad3;
    u16 value;
};

struct PC_INPUT_RUNTIME_CMDVIEW {
    char pad0[0x66d0];
    i32 record_count;
    char pad1[0x67f0 - 0x67e8];
    PC_INPUT_CMD commands[32];
    i32 FindButtonCommand(i32 button);
    i32 FindAxisCommand(i32 axis, i32 active);
    i32 GetCommand(i32 action, i32 *active, i32 *axis, i32 *button, i32 *value);
    i32 FindCommand(i32 active, i32 code);
    void InsertInputRecord(i32 index, i32 unknown_00, i32 field_01, i32 unknown_02, u16 unknown_04);
};

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME_CMDVIEW::FindButtonCommand(i32 button) {
    for (i32 index = 0; index < record_count; ++index) {
        if (commands[index].active == 3 && commands[index].button == button) {
            return index;
        }
    }
    return -1;
}

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME_CMDVIEW::FindAxisCommand(i32 axis, i32 active) {
    for (i32 index = 0; index < record_count; ++index) {
        if (commands[index].active == active && commands[index].axis == axis) {
            return index;
        }
    }
    return -1;
}

struct Unk00517990View {
    void CopyCapture(i32 idx, i32 flag, i32 slot);
};

extern "C" void PCByteCopy(void *destination, const void *source, u32 count);

// from lb1 legogame/unk_0051e910.cpp
void Unk00517990View::CopyCapture(i32 idx, i32 flag, i32 slot) {
    char *base = (char *)this;
    if (idx >= 0) {
        if (flag != 0) {
            *(i32 *)(base + slot * 4 + 0x655c) = idx;
            PCByteCopy(base + slot * 0x80 + 0x635c, base + idx * 0x17c + 0x4e9a, 0x80);
        } else {
            PCByteCopy(base + idx * 0x17c + 0x4e9a, base + slot * 0x80 + 0x635c, 0x80);
        }
    }
}

extern "C" {
    const char *PcKeyboardLayoutNames[256] = {0};
    char PcKeyboardLayoutText[512] = {0};
}

void PC_INPUT_RUNTIME::BuildKeyboardLayoutNames(u32 layout_id) {
    char *text = PcKeyboardLayoutText;
    char name[16];
    sprintf(name, "%08.8i32x", layout_id);
    HKL layout = LoadKeyboardLayoutA(name, 1);
    for (i32 key = 0; key < 255; ++key) {
        PcKeyboardLayoutNames[key] = "?";
        u32 character = MapVirtualKeyExA(key, 3, layout);
        if (character >= 0x20 && character <= 0x5a) {
            PcKeyboardLayoutNames[key] = text;
            text[0] = character;
            text[1] = 0;
            text += 2;
        }
    }
}

extern "C" void fun_006d3b20(void) {
}

extern "C" void fun_006d4d60(void) {
}

extern "C" void PcInput_SetStringUCGfxRemapFn(void (*callback)(i32, char *)) {
    TextInputNameCallback = callback;
}

extern "C" {
    i8 PcInputActionOrder[20] = {0};
}

struct Unk_00517b80_s {
    u8 unk_00[0x6358];
    i32 value; // 0x6358
    void Set(i32 v);
};

void Unk_00517b80_s::Set(i32 v) {
    value = v;
}

struct Unk_00518040_s {
    u8 unk_00[0x66d0];
    i32 value; // 0x66d0
    i32 Get();
};

i32 Unk_00518040_s::Get() {
    return value;
}

struct Unk_00518050_s {
    u8 unk_00[0x66d4];
    i32 value; // 0x66d4
    i32 Get();
};

i32 Unk_00518050_s::Get() {
    return value;
}

struct Unk_00518060_s {
    u8 unk_00[0x66d8];
    i32 value; // 0x66d8
    i32 Get();
};

i32 Unk_00518060_s::Get() {
    return value;
}

// from lb1 legogame/unk_0051e910.cpp
void PC_INPUT_RUNTIME_CMDVIEW::InsertInputRecord(i32 index, i32 unknown_00, i32 field_01, i32 unknown_02, u16 unknown_04) {
    if ((u32)index > 31) {
        return;
    }
    for (i32 i = 0; i < 32; ++i) {
        if (unknown_00 == commands[i].active) {
            if (field_01 >= 0 && field_01 == commands[i].axis) {
                return;
            }
            if (unknown_02 >= 0 && unknown_02 == commands[i].button) {
                return;
            }
        }
    }
    commands[index].active = (i8)unknown_00;
    commands[index].axis = (i8)field_01;
    commands[index].button = (i8)unknown_02;
    commands[index].value = unknown_04;
}

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME_CMDVIEW::GetCommand(i32 action, i32 *active, i32 *axis, i32 *button, i32 *value) {
    if (action < 0 || action >= 32) {
        return 0;
    }
    if (active != NULL) {
        *active = commands[action].active;
    }
    if (axis != NULL) {
        *axis = commands[action].axis;
    }
    if (button != NULL) {
        *button = commands[action].button;
    }
    if (value != NULL) {
        *value = commands[action].value;
    }
    return 1;
}

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME_CMDVIEW::FindCommand(i32 active, i32 code) {
    i32 button;
    i32 axis;
    i32 mode;
    for (i32 action = 0; action < 32; ++action) {
        GetCommand(action, &mode, &axis, &button, NULL);
        if (active == mode) {
            if (active == 3) {
                if (button == code) {
                    return action;
                }
            } else if (active == 1) {
                if (axis == code) {
                    return action;
                }
            } else if (active == 2) {
                if (axis == code) {
                    return action;
                }
            }
        }
    }
    return -1;
}

extern "C" void PcInputSetActionOrder(const i8 *order) {
    i8 *destination;
    i32 value;
    PcInputActionOrder[0] = -1;
    if (order != NULL) {
        destination = PcInputActionOrder;
        do {
            value = *order++;
            *destination++ = value;
        } while (value >= 0);
    }
}

// The DirectX SDK "XInput and DirectInput" IsXInputDevice sample.
extern "C" BOOL IsXInputProduct(const GUID *product) {
    IWbemLocator *locator = NULL;
    IEnumWbemClassObject *enumerator = NULL;
    IWbemClassObject *devices[20] = {NULL};
    IWbemServices *services = NULL;
    BSTR namespace_name = NULL;
    BSTR device_id = NULL;
    BSTR class_name = NULL;
    DWORD returned = 0;
    bool is_xinput = false;
    UINT index = 0;
    VARIANT value;
    HRESULT hr;

    hr = CoInitialize(NULL);
    bool cleanup_com = SUCCEEDED(hr);

    hr = CoCreateInstance(PcWbemClassId, NULL, CLSCTX_INPROC_SERVER, PcWbemInterfaceId, (LPVOID *)&locator);
    if (FAILED(hr) || locator == NULL) {
        goto cleanup;
    }

    namespace_name = SysAllocString(L"\\\\.\\root\\cimv2");
    if (namespace_name == NULL) {
        goto cleanup;
    }
    class_name = SysAllocString(L"Win32_PNPEntity");
    if (class_name == NULL) {
        goto cleanup;
    }
    device_id = SysAllocString(L"DeviceID");
    if (device_id == NULL) {
        goto cleanup;
    }

    hr = locator->ConnectServer(namespace_name, NULL, NULL, 0L, 0L, NULL, NULL, &services);
    if (FAILED(hr) || services == NULL) {
        goto cleanup;
    }

    CoSetProxyBlanket(services, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, NULL, RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE, NULL,
                      EOAC_NONE);

    hr = services->CreateInstanceEnum(class_name, 0, NULL, &enumerator);
    if (FAILED(hr) || enumerator == NULL) {
        goto cleanup;
    }

    for (;;) {
        hr = enumerator->Next(10000, 20, devices, &returned);
        if (FAILED(hr)) {
            goto cleanup;
        }
        if (returned == 0) {
            break;
        }

        for (index = 0; index < returned; index++) {
            hr = devices[index]->Get(device_id, 0L, &value, NULL, NULL);
            if (SUCCEEDED(hr) && value.vt == VT_BSTR && value.bstrVal != NULL) {
                if (wcsstr(value.bstrVal, L"IG_")) {
                    DWORD pid = 0;
                    DWORD vid = 0;
                    WCHAR *vid_text = wcsstr(value.bstrVal, L"VID_");
                    if (vid_text && swscanf(vid_text, L"VID_%4X", &vid) != 1) {
                        vid = 0;
                    }
                    WCHAR *pid_text = wcsstr(value.bstrVal, L"PID_");
                    if (pid_text && swscanf(pid_text, L"PID_%4X", &pid) != 1) {
                        pid = 0;
                    }

                    DWORD vid_pid = MAKELONG(vid, pid);
                    if (vid_pid == product->Data1) {
                        is_xinput = true;
                        goto cleanup;
                    }
                }
            }
            if (devices[index]) {
                devices[index]->Release();
                devices[index] = NULL;
            }
        }
    }

cleanup:
    if (namespace_name) {
        SysFreeString(namespace_name);
    }
    if (device_id) {
        SysFreeString(device_id);
    }
    if (class_name) {
        SysFreeString(class_name);
    }
    for (index = 0; index < sizeof(devices) / sizeof(devices[0]); index++) {
        if (devices[index]) {
            devices[index]->Release();
            devices[index] = NULL;
        }
    }
    if (enumerator) {
        enumerator->Release();
        enumerator = NULL;
    }
    if (locator) {
        locator->Release();
        locator = NULL;
    }
    if (services) {
        services->Release();
        services = NULL;
    }

    if (cleanup_com) {
        CoUninitialize();
    }

    return is_xinput;
}

extern "C" void ConfigureJoystickRanges(NuKeyboardDevice *device) {
    if (device == NULL) {
        return;
    }
    PC_DI_RANGE range;
    // MATCH-EXCEPTION: retail calls SetProperty through the C++ interface (method loaded before the arguments).
    PC_DI_DEVICE_INTERFACE *input = (PC_DI_DEVICE_INTERFACE *)device;
    range.header.size = 24;
    range.header.header_size = 16;
    range.header.how = 1;
    range.minimum = -32768;
    range.maximum = 32767;
    range.header.object = offsetof(PC_DI_JOYSTATE2, x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, rx);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, ry);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, rz);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, sliders[0]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, sliders[1]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, velocity_x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, velocity_y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, velocity_z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, angular_velocity_x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, angular_velocity_y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, angular_velocity_z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, velocity_sliders[0]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, velocity_sliders[1]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, acceleration_x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, acceleration_y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, acceleration_z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, angular_acceleration_x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, angular_acceleration_y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, angular_acceleration_z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, acceleration_sliders[0]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, acceleration_sliders[1]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, force_x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, force_y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, force_z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, torque_x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, torque_y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, torque_z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, force_sliders[0]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, force_sliders[1]);
    input->SetProperty(*(const GUID *)4, &range.header);
}

NuKeyboardOwner::~NuKeyboardOwner() {
    rescan_interval = 0.0f;
    rescan_count = 0;
    rescan_timer = 0.0f;
    device_count = 0;
}

i32 NuKeyboardOwner::GetMouseCaps(i32 *axes, i32 *buttons) {
    if (mouse_axes != 0 && mouse_buttons != 0) {
        *axes = mouse_axes;
        *buttons = mouse_buttons;
        return 1;
    }
    *axes = 0;
    *buttons = 0;
    return 0;
}

// Native NuKeyboardOwner cohort, append to pc_input.cpp.
i32 NuKeyboardOwner::SetMouseCooperative(i32 value) {
    i32 previous = mouse_cooperative;
    if (previous == value) {
        return value;
    }
    mouse_cooperative = value;
    if (mouse != NULL) {
        mouse->Unacquire();
        if (value) {
            mouse->SetCooperativeLevel(PCInputInstance, 5);
        } else {
            mouse->SetCooperativeLevel(PCInputInstance, 6);
        }
        mouse->Acquire();
    }
    return previous;
}

void NuKeyboardOwner::SetMouseEnabled(u8 enabled) {
    mouse_enabled = enabled;
}

extern "C" {
    PC_DI_MOUSE_STATE PcMouseSamples[2] = {0};
    static i32 nu_keyboard_device_flags = 0;
    i8 PcMouseSampleIndex = 0;
}

const PC_DI_MOUSE_STATE *NuKeyboardOwner::PollMouse() {
    if ((nu_keyboard_device_flags & 1) || mouse == NULL || !mouse_enabled) {
        return NULL;
    }
    if (mouse->Poll() < 0) {
        mouse->Acquire();
        i32 old = mouse_cooperative;
        mouse_cooperative = old == 0;
        SetMouseCooperative(old);
        return NULL;
    }
    PcMouseSampleIndex ^= 1;
    mouse->GetDeviceState(20, &PcMouseSamples[PcMouseSampleIndex]);
    return &PcMouseSamples[PcMouseSampleIndex];
}

extern "C" {
    i32 dat_00824fb8 = 20;
}

extern "C" void fun_006d5860(void) {
}

extern "C" i32 fun_006d5870(void) {
    return dat_00824fb8;
}

extern "C" i32 fun_006d5880(void) {
    return dat_00824fb8;
}

extern "C" {
    static u32 mbuttons = 0;
}

extern "C" void fun_006d5890(void) {
}

void NuMouseRead(void) {
}

u32 NuMouseReadButtons(void) {
    return mbuttons;
}

static u32 PcMousePressedMask = 0;

extern "C" u32 PcMouseGetPressedMask(void) {
    return PcMousePressedMask;
}

extern "C" u32 NuMouseButtonDown(i32 button) {
    if (button >= 0 && button < 4u) {
        return (1 << button) & mbuttons;
    }
    return 0;
}

extern "C" u32 PcMouseButtonPressed(i32 button) {
    if (button >= 0 && button < 4u) {
        return (1 << button) & PcMousePressedMask;
    }
    return 0;
}

struct Unk00518df0View {
    u8 pad[0x66d0];
    i32 shutdown_state;
    void *ScalarDelete(u32 flags);
};

// from lb1 legogame/unk_0051e910.cpp
void *Unk00518df0View::ScalarDelete(u32 flags) {
    shutdown_state = 0;
    if (flags & 1) {
        ::operator delete(this);
    }
    return this;
}

/* Add out-of-line definitions to existing pc_input.cpp. The actual global
   nu_keyboard_owner in data.cpp then uses genuine VC8 CRT construction/destruction. */
void NuKeyboardOwner::ScheduleRescan(f32 interval, i32 repetitions) {
    rescan_interval = interval;
    rescan_count = repetitions;
    rescan_timer = interval;
}

i32 NuKeyboardOwner::HasMouse() {
    return mouse != NULL;
}

i32 NuKeyboardOwner::HasDevice() {
    return device != NULL;
}

void NuKeyboardOwner::fun_006d5940() {
}

extern "C" f32 PcMouseGetAccumulatedX(void) {
    PC_INPUT_RUNTIME *runtime = nu_input_state;
    return runtime->mouse.accumulated[0];
}

/* Eases the smoothed mouse axis towards the latest delta and returns it scaled, with a small dead zone. */
extern "C" f32 NuMouseSmoothAxis(i32 axis) {
    f32 value = nu_input_state->mouse.delta[axis] - nu_input_state->mouse.smoothed[axis];
    value = value * 0.125 + nu_input_state->mouse.smoothed[axis];
    nu_input_state->mouse.smoothed[axis] = value;
    value = value * 4.0;
    if (PCInputFabs(value) < 0.01f) {
        value = 0.0f;
    }
    return value;
}

extern "C" f32 NuMouseReadXRel(void) {
    return NuMouseSmoothAxis(0);
}

extern "C" f32 NuMouseReadYRel(void) {
    return NuMouseSmoothAxis(1);
}

struct MouseSmoothView {
    char pad[0x6308];
    f32 accumulated[3];
    f32 delta[3];
    f32 smoothed[3];
};

struct KNOWNJOYPADMAPPINGS {
    char name[0x5e];
    i16 version;
    u8 pad_0x60[0x9c - 0x60];
};

class InputRemapClass {
  public:
    u8 pad_0x0[0x1];
    i32 MakeCtrlStringEx(int pad, int ctrl, char *out, int a4, int a5, int a6, int a7, char *brackets);
    void FUN_0051b750();
    i32 FUN_0051c2b0(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry, u8 *l1, u8 *l2, u8 *r1, u8 *r2, u32 *buttons, u8 *unknown, i32 *flags);
    void DebugGenMappingText(char *out, KNOWNJOYPADMAPPINGS *m);
    void DebugSaveMappingAsText(char *dir, KNOWNJOYPADMAPPINGS *m);
};

extern InputRemapClass *g_inputRemap;

// from lb1 legogame/unk_0051e910.cpp
extern "C" f32 NuMouseReadXVel(void) {
    return (f32)(((MouseSmoothView *)g_inputRemap)->delta[0] * -4.0);
}

struct Unk00519150MouseRuntime {
    u8 pad0[0x6324 - 0x0];
    f32 position_x;
    f32 position_y;
};

// from lb1 legogame/unk_0051e910.cpp
extern "C" f32 PcInputMouseX(void) {
    return ((Unk00519150MouseRuntime *)g_inputRemap)->position_x;
}

struct Unk0051ee50MouseRuntime {
    u8 pad0[0x6324 - 0x0];
    f32 position_x;
    f32 position_y;
};

// from lb1 legogame/unk_0051e910.cpp
extern "C" f32 PcInputMouseY(void) {
    return ((Unk0051ee50MouseRuntime *)g_inputRemap)->position_y;
}

extern "C" void PcInputSetThresholds(f32 threshold, i32 motion, f32 ramp) {
    nu_input_state->SetThresholds(threshold, motion, ramp);
}

// saga-pc PC_INPUT_RUNTIME (nu2api/PCInput.h) view: only what AssignBinding
// touches.
struct AssignBindingBinding {
    u8 kind;
    u8 unknown_01;
    i16 value;
};

struct AssignBindingDevice {
    char pad0[0x6e];
    AssignBindingBinding bindings[32];
    char pad0ee[0x17c - 0x6e - 0x80];
};

struct AssignBindingCommand {
    i8 active;
    i8 axis;
    i8 button;
    u8 unknown_03;
    u16 value;
};

struct Fwd521f40View {
    u8 gap0[0x4e2c - 0x0];
    AssignBindingDevice devices[14];
    u8 pad62f4[0x635c - 0x62f4];
    AssignBindingBinding auxiliary_bindings[4][32];
    u8 pad655c[0x66dc - 0x655c];
    AssignBindingCommand commands[32];
    void AssignBinding(i32 action, i32 port, i32 kind, i32 value, i32 unused, i32 auxiliary, i32 bank, u32 excluded);
};

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputAssignButtonBinding(i32 button, i32 port, i32 kind, i32 value, i32 unused, i32 auxiliary, i32 bank, u32 excluded) {
    PC_INPUT_RUNTIME_CMDVIEW *runtime = (PC_INPUT_RUNTIME_CMDVIEW *)g_inputRemap;
    i32 command_button;
    for (i32 action = 0; action < 32; ++action) {
        runtime->GetCommand(action, NULL, NULL, &command_button, NULL);
        if (command_button == button) {
            ((Fwd521f40View *)runtime)->AssignBinding(action, port, kind, value, unused, auxiliary, bank, excluded);
            return;
        }
    }
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputAssignAxisBinding(i32 axis, i32 active, i32 port, i32 kind, i32 value, i32 unused, i32 auxiliary, i32 bank,
                                         u32 excluded) {
    PC_INPUT_RUNTIME_CMDVIEW *runtime = (PC_INPUT_RUNTIME_CMDVIEW *)g_inputRemap;
    i32 command_active;
    i32 command_axis;
    for (i32 action = 0; action < 32; ++action) {
        runtime->GetCommand(action, &command_active, &command_axis, NULL, NULL);
        if (command_axis == axis && command_active == active) {
            ((Fwd521f40View *)runtime)->AssignBinding(action, port, kind, value, unused, auxiliary, bank, excluded);
            return;
        }
    }
}

extern "C" i32 PcInputHasBinding(i32 port, i32 kind, i32 value) {
    return nu_input_state->HasBinding(port, kind, value);
}

extern "C" void PcInputCopyBindings(i32 port, i32 to_auxiliary, i32 bank) {
    nu_input_state->CopyBindings(port, to_auxiliary, bank);
}

struct Unk00519460MouseRuntime {
    u8 pad0[0x6300 - 0x0];
    f32 motion_x;
    f32 motion_y;
    f32 motion_z;
};

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputResetMouseMotion(void) {
    Unk00519460MouseRuntime *runtime = (Unk00519460MouseRuntime *)g_inputRemap;
    runtime->motion_z = 0.0f;
    runtime->motion_y = 0.0f;
    runtime->motion_x = 0.0f;
}

extern "C" i32 PcInputPlayerOnKeyboardMouse(i32 player) {
    i32 port = NuPadGetPort(player);
    if (port == 10 || port == 12) {
        return 1;
    }
    return 0;
}

extern "C" i32 PcInputPlayerOnKeyboardMouse2(i32 player) {
    i32 port = NuPadGetPort(player);
    if (port == 10 || port == 12) {
        return 1;
    }
    return 0;
}

extern "C" i32 PcInputPlayerOnKeyboardPort(i32 player) {
    i32 port = NuPadGetPort(player);
    return port >= 10 && port <= 13;
}

extern "C" void PcInputSetStateInitializedCallback(void (*callback)(PC_INPUT_RUNTIME *)) {
    PcInputStateInitializedCallback = callback;
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" i32 PcInputFindActionForMasks(u32 buttons, u32 axes) {
    i32 action;
    i32 active;
    i32 axis;
    i32 button;
    i32 value;
    if (buttons == 0 && axes == 0) {
        return -2;
    }
    if (buttons != 0 && axes != 0) {
        return -3;
    }
    if (buttons != 0) {
        for (action = 0; action < 32; ++action) {
            if (((PC_INPUT_RUNTIME_CMDVIEW *)g_inputRemap)->GetCommand(action, &active, &axis, &button, &value) && button >= 0 &&
                (buttons & (1 << button))) {
                if (buttons & ~(1 << button)) {
                    return -4;
                }
                return action;
            }
        }
    } else {
        for (action = 0; action < 32; ++action) {
            i32 a = -1;
            if ((u32)action <= 0x1f) {
                a = *((i8 *)g_inputRemap + 0x66dd + action * 6);
            }
            if (a >= 0 && (axes & (1 << a))) {
                if (axes & ~(1 << a)) {
                    return -5;
                }
                return action;
            }
        }
    }
    return -1;
}

extern "C" i32 GamePadReadBackend(FRAME_PAD *pad, i32 ignored) {
    return NuPadRead(pad);
}

extern "C" void fun_006d6030(void) {
}

extern "C" i32 fun_006d6040(void) {
    return 0;
}

extern "C" i32 fun_006d6050(void) {
    return 0;
}

extern "C" PC_DI_MOUSE_STATE *PcMouseCurrentSample(void) {
    return &PcMouseSamples[PcMouseSampleIndex];
}

extern "C" PC_DI_MOUSE_STATE *PcMousePreviousSample(void) {
    return &PcMouseSamples[PcMouseSampleIndex ^ 1];
}

extern "C" i32 NuPad_Interface_GetMaxDevices(void) {
    return 14;
}

extern "C" void NuPadOpenPS(FRAME_PAD *pad) {
    pad->flags |= 4;
}

extern "C" void fun_006d60c0(void) {
}

extern "C" void NuPadClosePS(FRAME_PAD *pad) {
    pad->flags &= ~4;
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputSetDeadzone(i32 port, i32 value) {
    PC_INPUT_DEVICE *device = (PC_INPUT_DEVICE *)((u8 *)g_inputRemap + 0x4e2c) + port;
    if ((u32)(port - 10) > 3) {
        device->deadzone = value;
    } else {
        device->deadzone = 0;
    }
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputSetAlternateDeadzone(i32 port, i32 value) {
    PC_INPUT_DEVICE *device = (PC_INPUT_DEVICE *)((u8 *)g_inputRemap + 0x4e2c) + port;
    if ((u32)(port - 10) <= 3) {
        device->alternate_deadzone = value;
    } else {
        device->alternate_deadzone = 0;
    }
}

void NuPadInitPS(void) {
}

struct PadMotorView {
    char pad[0x20];
    i32 left_trigger;
    i16 right_trigger;
};

struct XVIB {
    u16 left;
    u16 right;
};

// from lb1 legogame/unk_0051e910.cpp
extern "C" void Unk00519860(i32 port, i32 motor0, i32 motor1) {
    PadMotorView *device = (PadMotorView *)((u8 *)g_inputRemap + 0x4e2c) + 0 * port;
    device = (PadMotorView *)((u8 *)g_inputRemap + (u32)port * 0x17c + 0x4e2c);
    if (port >= 0 && port < 4) {
        XVIB vibration;
        vibration.left = device->left_trigger * motor1 / 256;
        if (motor0 != 0) {
            motor0 = 1;
        }
        vibration.right = device->right_trigger * motor0;
        XInputSetState(port, (XINPUT_VIBRATION *)&vibration);
    }
}

// name is a pairing hint (saga-pc-guess): verify
i32 PcInputPlayerOnPadPort(i32 player) {
    return (u32)NuPadGetPort(player) <= 3u;
}

void Unk_00519930(void) {
}

void Unk_00519960(void) {
}

extern i32 g_unk009cb38c;

extern f32 FmvOverlayTimer;

extern i32 nu_keyboard_no_key_state;

extern "C" i32 PcKeyboardKeyAutoRepeat(i32 key) {
    if (nu_keyboard_key_index == 0 || key != nu_keyboard_key_index) {
        return 0;
    }
    if (nu_keyboard_no_key_state == 0) {
        FmvOverlayTimer = 0.5f;
        nu_keyboard_no_key_state = 1;
        return 1;
    }
    FmvOverlayTimer = FmvOverlayTimer - NuTimeGetFrameTime();
    if (FmvOverlayTimer <= 0.0f) {
        FmvOverlayTimer += 0.125;
        if (FmvOverlayTimer <= 0.0f) {
            FmvOverlayTimer = 0.0f;
        }
        return 1;
    }
    return 0;
}

static i8 g_nuKeyboardPageIndex = 0;

static u8 g_nuKeyboardPages[0x200] = {0};

extern "C" i32 NuKeyboard(i32 key) {
    return (i8)g_nuKeyboardPages[g_nuKeyboardPageIndex * 0x100 + key];
}

extern "C" i32 NuKeyboard_db(i32 key) {
    i32 page = g_nuKeyboardPageIndex;
    u8 current = g_nuKeyboardPages[(page << 8) + key];
    if (current != 0 && (current ^ g_nuKeyboardPages[((page ^ 1) << 8) + key]) != 0) {
        return 1;
    }
    return 0;
}

i32 Unk_00519a80(void) {
    return g_unk009cb38c;
}

extern i32 nu_keyboard_key_index;

i32 Unk_00519a90(void) {
    return nu_keyboard_key_index;
}

static i32 PcKeyboardPressedKey = 0;

struct RsKeyboardVt {
    char p0[0x1c];
    i32(__stdcall *fn1c)(void *);
    char p1c[0x24 - 0x20];
    i32(__stdcall *fn24)(void *, i32, void *);
    char p28[0x64 - 0x28];
    i32(__stdcall *fn64)(void *);
};

struct RsKeyboard {
    RsKeyboardVt *methods;
};

struct Unk009cbc88Obj {
    char p0[0x24];
    RsKeyboard *device;
    i32 poll_status;
    i32 key_count;
    u8 *Fnlb1x_51e_b90();
};

extern Unk009cbc88Obj g_unk009cbc88;

static i32 PcKeyboardHeldKey = 0;

static i32 PcKeyboardPreviousKey = 0;

void PcKeyboardReadKey(i32 *key, i32 *pressed, i32 *shift, i32 *repeat) {
    i8 page = g_nuKeyboardPageIndex;
    i32 i;
    PcKeyboardPreviousKey = PcKeyboardHeldKey;
    if (g_nuKeyboardPages[page * 0x100 + PcKeyboardHeldKey] == 0) {
        PcKeyboardHeldKey = 0;
    }
    for (i = 0; i < g_unk009cbc88.key_count; ++i) {
        if (i != 0x2a && i != 0x36 && g_nuKeyboardPages[page * 0x100 + i] != 0 && i != PcKeyboardPreviousKey) {
            PcKeyboardHeldKey = i;
            break;
        }
    }
    PcKeyboardPressedKey = PcKeyboardPreviousKey != PcKeyboardHeldKey ? PcKeyboardHeldKey : 0;
    if (shift != NULL) {
        *shift = g_nuKeyboardPages[page * 0x100 + 0x2a] != 0 || g_nuKeyboardPages[page * 0x100 + 0x36] != 0;
    }
    if (key != NULL) {
        *key = PcKeyboardHeldKey;
    }
    if (pressed != NULL) {
        *pressed = PcKeyboardPressedKey;
    }
    *repeat = PcKeyboardKeyAutoRepeat(PcKeyboardHeldKey) ? PcKeyboardHeldKey : 0;
}

// name is a pairing hint (saga-pc-guess): verify
extern "C" i32 QueueKeyPress(i32 scan_code, i32 modifiers) {
    if ((u8)(PcKeyQueueTail + 1) != PcKeyQueueHead) {
        PcKeyQueueScanCodes[PcKeyQueueTail] = (u8)scan_code;
        PcKeyQueueModifiers[PcKeyQueueTail] = (u8)modifiers;
        PcKeyQueueTail = PcKeyQueueTail + 1;
        return 1;
    }
    return 0;
}

//  from saga-pc nu2api/PCInput.cpp
extern "C" void PcKeyUp(i32 scan_code) {
    PcPressedScanCodes[scan_code] = 0;
}

extern "C" void NuKeyboardEnableAllDevices(void) {
    nu_keyboard_device_flags = 7;
}

extern "C" void NuKeyboardEnableKeyboardMouse(void) {
    nu_keyboard_device_flags = 3;
}

extern "C" void NuKeyboardDisableDevices(void) {
    nu_keyboard_device_flags = 0;
}

extern "C" {
    i8 TextInputLastDeviceIndex = 0;

    void PcInput_SetCtrlStringPlayer(i32 device) {
        TextInputLastDeviceIndex = (i8)device;
    }

    i32 PcInput_GetCtrlStringPlayer(void) {
        return TextInputLastDeviceIndex;
    }
}

extern "C" void PcKeyDown(i32 scan_code) {
    PcPressedScanCodes[scan_code] = 1;
    i32 modifiers = 0;
    if (PcPressedScanCodes[42] || PcPressedScanCodes[54]) {
        modifiers = 1;
    }
    if (PcPressedScanCodes[29] || PcPressedScanCodes[157]) {
        modifiers |= 2;
    }
    if (PcPressedScanCodes[184]) {
        modifiers |= 4;
    }
    switch (scan_code) {
        case 0x1d:
        case 0x2a:
        case 0x36:
        case 0x38:
        case 0x9d:
        case 0xb8:
            return;
    }
    QueueKeyPress(scan_code, modifiers);
}

// from lb1 legogame/unk_0051e910.cpp
void PcInputSuppressKeyOne(u8 key) {
    ((u8 *)g_inputRemap)[0x4e0a] = key;
}

extern "C" f32 PcInputRampCurve(f32 period, f32 time) {
    time /= period;
    return 1.0f - 1.0f / NuPow(2.0f, time);
}

extern "C" void PcInputSeekInt(i32 *value, i32 target, f32 rate) {
    i32 current = *value;
    f32 step = (target - current) * rate;
    step += current;
    *value = step;
}

extern "C" void PcInputSeekFloat(f32 *value, f32 target, f32 rate) {
    target -= *value;
    target *= rate;
    *value += target;
}

extern "C" {
    f32 PcMouseInterpolation = 0;
}

void PcMouseUpdateInterpolation(void) {
    f32 elapsed = NuTimeGetFrameTime();
    PcMouseInterpolation = 1.0f - 1.0f / NuPow(2.0f, (f32)(elapsed * 4.0));
}

extern "C" {
    volatile u8 PcKeyQueueHead = 0;
    volatile u8 PcKeyQueueTail = 0;
    volatile u8 PcKeyQueueScanCodes[256] = {0};
    volatile u8 PcKeyQueueModifiers[256] = {0};
}

void Unk_0051a220(void) {
}

struct PC_INPUT_BANKBIND {
    u8 kind;
    u8 pad1;
    u16 value;
};

struct PC_INPUT_RUNTIME_BANKVIEW {
    u8 pad0[0x635c - 0x0];
    PC_INPUT_BANKBIND auxiliary_bindings[4][32];
    i32 auxiliary_ports[4];
    void ClearOtherBankConflicts(i32 bank, i32 bank_count);
};

// from lb1 legogame/unk_0051e910.cpp
extern "C" void FUN_0051a250(i32 bank, i32 bank_count) {
    ((PC_INPUT_RUNTIME_BANKVIEW *)g_inputRemap)->ClearOtherBankConflicts(bank, bank_count);
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputSetMouseField(i32 value) {
    *(i32 *)((u8 *)g_inputRemap + 0x6358) = value;
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" i32 PcInput_RemapVirtualKeyboard(i32 port, i32 slot) {
    if (port < 10) {
        return port;
    }
    if (port >= 14) {
        return port;
    }
    if (slot != *(i32 *)((u8 *)g_inputRemap + 0x657c)) {
        port++;
    }
    if (slot >= 0) {
        port += slot * 2;
    }
    return port;
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputSetCapturedPort(i32 port) {
    *(i32 *)((u8 *)g_inputRemap + 0x657c) = port;
}

// from lb1 legogame/unk_0051e910.cpp
// (PCInput.h)
extern "C" i32 PcInputCapturedPort(void) {
    return *(i32 *)((u8 *)g_inputRemap + 0x657c);
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void Unk0051a2f0(void) {
    u8 *keyboard = (u8 *)g_inputRemap + 0x5d2c;
    for (i32 i = 4; i != 0; i--) {
        *keyboard = 0;
        keyboard += 0x17c;
    }
}

struct NuKbRecView {
    u8 active;
    char pad[0x17b];
};

struct NuKeyboardActionState {
    u8 pad0[0x4e54 - 0x0];
    NuKbRecView records[14];
    u8 pad631c[0x657c - 0x631c];
    i32 fallback_action;
};

// from lb1 legogame/unk_0051e910.cpp
void PcInput_EnableKeyboards(const i16 *keys, i32 count) {
    NuKeyboardActionState *state;
    i32 i;
    i32 recognized;

    state = (NuKeyboardActionState *)g_inputRemap;
    recognized = 0;
    for (i = 0; i < count; ++i) {
        i32 key;
        key = keys[i];
        if ((u32)(key - 10) <= 3) {
            recognized = 1;
            state->records[key].active = 1;
        }
    }
    if (!recognized) {
        i32 key = 10;
        if (state->fallback_action != 0) {
            key = 11;
        }
        state->records[key].active = 1;
    }
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputSetBlockedKeys(const char *keys) {
    char *blocked = (char *)g_inputRemap + 0x4e0b;
    *blocked = 0;
    if (keys != NULL) {
        NuStrCpy(blocked, keys);
    }
}

struct PC_INPUT_AVAILBIND {
    u8 kind;
    u8 pad1;
    i16 value;
};

struct PC_INPUT_RUNTIME_AVAILVIEW {
    u8 pad0[0x4e13 - 0x0];
    char blocked_keys[0x6358 - 0x4e13];
    u8 pad6358[0x635c - 0x6358];
    PC_INPUT_AVAILBIND auxiliary_bindings[4][32];
    i32 auxiliary_ports[4];
    i32 BindingAvailable(i32 bank, i32 bank_count, i32 kind, i32 value);
};

// from lb1 legogame/unk_0051e910.cpp
i32 PcInput_BindingAvailable(i32 bank, i32 bank_count, i32 kind, i32 value) {
    return ((PC_INPUT_RUNTIME_AVAILVIEW *)g_inputRemap)->BindingAvailable(bank, bank_count, kind, value);
}

extern "C" i32 NuKeyGet(u32 *modifiers) {
    i32 scan_code;
    if (PcKeyQueueTail != PcKeyQueueHead) {
        scan_code = PcKeyQueueScanCodes[PcKeyQueueHead];
        if (modifiers != NULL) {
            *modifiers = PcKeyQueueModifiers[PcKeyQueueHead];
        }
        PcKeyQueueHead = PcKeyQueueHead + 1;
        return scan_code;
    }
    return -1;
}

extern "C" void NuKeyFlush(void) {
    PcKeyQueueHead = PcKeyQueueTail;
}

void PC_INPUT_RUNTIME::WriteConfigText(const char *directory, PC_INPUT_CONFIG *config) {
    char name[64];
    char path[1024];
    char text[2048];
    if (!config->name[0]) {
        return;
    }
    SanitizeConfigName(config->name, name);
    sprintf(path, "%s%s_v%d.txt", directory, name, config->key);
    FILE *file = PcOpenPlatformFile(path, "", 0, "w");
    if (file != NULL) {
        FormatConfigText(text, config);
        i32 length = NuStrLen(text);
        fwrite(text, length, 1, file);
        fclose(file);
    }
}

void PC_INPUT_RUNTIME::ExportPortConfig(i32 port, PC_INPUT_CONFIG *config) {
    ExportConfig(port, config, 0, 0, 0);
}

PC_INPUT_CONFIG *PC_INPUT_RUNTIME::FindPortConfig(u8 mask, i32 port) {
    return FindConfig(mask, port, 0);
}

void PC_INPUT_RUNTIME::InstallConfigFor(u8 mask, i32 port, i32 key, i32 auxiliary, i32 auxiliary_port, i32 fallback) {
    PC_INPUT_CONFIG *config = FindConfig(mask, port, key);
    if (config == NULL) {
        if (!fallback) {
            return;
        }
        config = FindConfig(mask, port, -1);
        if (config == NULL) {
            return;
        }
    }
    InstallConfig(config, port, config->key, auxiliary, auxiliary_port);
}

i32 PC_INPUT_RUNTIME::SelectConfigurationKey(i32 key, i32 port) {
    return SelectConfiguration(port, key, key);
}

extern char g_pcInputName[];

class InputRemapClass;

// static in saga-pc too; also used by the PCSettingsManager code further down
static InputRemapClass *g_inputRemap = 0;

extern "C" char *TextInputActionLabel(int pad, int ctrl, int a3, int a4) {
    g_inputRemap->MakeCtrlStringEx(pad, ctrl, g_pcInputName, a3, a4, 1, 1, "()");
    return g_pcInputName;
}

extern "C" i32 PcInput_GetCtrlInputString(int pad, int ctrl, char *out) {
    InputRemapClass *remap = g_inputRemap;
    if (pad < 0) {
        pad = 0;
    }
    pad = NuPadGetPort(pad);
    if (ctrl >= 0) {
        return remap->MakeCtrlStringEx(pad, ctrl, out, 0, 0, 1, 1, "()");
    }
    *out = 0;
    return 0;
}

extern "C" u8 PcInput_SafeGetMapping(i32 port, i32 key, i32 auxiliary_index) {
    return nu_input_state->SelectConfiguration(port, key, auxiliary_index);
}

// from lb1 legogame/unk_0051e910.cpp
void PcInput_Call520220(i32 a, i32 b) {
    ((PC_INPUT_RUNTIME *)g_inputRemap)->ResolveAuxiliaryConflicts(a, b);
}

i32 PC_INPUT_RUNTIME::HasConfig(i32 port, u8 mask) {
    return FindConfig(mask, port, 0) != NULL;
}

void PC_INPUT_RUNTIME::SaveConfiguration() {
    char directory[1024];
    /* Retail passes only the folder; the two missing %s read the company and product arguments that
       PcGetUserFolder left on the stack (cdecl cleanup is deferred). */
    sprintf(directory, "%s\\%s\\%s\\", PcGetUserFolder(PcCompanyName, PcProductName));
    WriteConfiguration(primary, 64, directory);
}

struct BindCfgView {
    u8 pad0[0x6578 - 0x0];
    i32 preferred_key;
    void BindPreferredConfig(i32 mask, i32 port);
};

// from lb1 legogame/unk_0051e910.cpp
void BindCfgView::BindPreferredConfig(i32 mask, i32 port) {
    PC_INPUT_RUNTIME *runtime = (PC_INPUT_RUNTIME *)this;
    PC_INPUT_CONFIG *config = runtime->FindConfig((u8)mask, port, preferred_key);
    if (!config) {
        config = runtime->FindConfig((u8)mask, port, -1);
    }
    if (config) {
        runtime->InstallConfig(config, port, config->key, 0, 0);
    }
}

extern "C" void PcInputSavePlayerConfig(i32 player) {
    PC_INPUT_RUNTIME *state = nu_input_state;
    PC_INPUT_CONFIG config;
    i32 port = NuPadGetPort(player);
    state->ExportConfig(port, &config, 0, 0, 0);
    state->PromoteConfig(state->primary, 64, &config);
    state->SaveConfiguration();
}

extern "C" i32 NuPadReadOutputs(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry, u8 *l1, u8 *l2, u8 *r1, u8 *r2, u32 *buttons, u8 *unknown,
                                i32 *flags) {
    if (nu_input_state != NULL) {
        return nu_input_state->ReadSample(port, lx, ly, rx, ry, l1, l2, r1, r2, buttons, unknown, flags);
    }
    return 0;
}
