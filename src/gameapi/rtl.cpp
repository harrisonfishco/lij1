// gameapi/rtl.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include "editor/edlevelall.h"
#include "nu2api/nucore/NuDynamicLight.h"
#include <float.h>
#include <new>
#include <stdio.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {
    /* Endian swap of a loaded light file and the report of a debug menu that could not be made. Both
     * are compiled out on PC, like bgProcDataOversize; the callers know they preserve all registers. */
    // Not paired with a LIJ1 address: the functions here need it.
    void rtlSwapSetEndianess(...) {
        i32 length;
        i32 *out = &length;
        *out = 0;
    }
}

class RTLHelper : public EdClassInterface { // size 0xc
  public:
    RTLHelper();

    virtual void Flush() {
        set = NULL;
    }

    virtual i32 GetNumObjects();
    virtual void *GetNextObject(void *object);
    virtual void *CreateObject(void *data, i32 guid, i32 flags);

    virtual void DestroyObject(void *object, i32) {
        rtlFree(static_cast<RTL_LIGHT *>(object));
    }

    virtual void Process(void *object, EdInputContext &input);
    virtual void Render(void *object, i32 selected);
    virtual void EnterEditor();
    virtual void PreLoadInitialisation(MemoryBuffer *, MemoryBuffer *);

    virtual void PostLoadInitialisation(MemoryBuffer *, MemoryBuffer *) {
        curr_set = NULL;
    }

    virtual void PreSaveInitialisation() {
        curr_set = set;
    }

    virtual void PostSaveInitialisation() {
        curr_set = NULL;
    }

    virtual void AddMenuItems(eduimenu_s *menu);
    RTL_SET *GetIndexedSet();
    void Initialise();

    RTL_SET *set; // 0x8
};

extern "C" {}

/* EdClassInterface for the fog volumes of the current light set. */
class FogHelper : public EdClassInterface { // size 0x8
  public:
    FogHelper();

    virtual void Flush() {
    }

    virtual i32 GetNumObjects();
    virtual void *GetNextObject(void *object);
    virtual void *CreateObject(void *data, i32 guid, i32 flags);

    virtual void DestroyObject(void *object, i32) {
        fogFree(static_cast<RTL_FOG_MIGRATION *>(object));
    }

    virtual void Render(void *object, i32 selected);
    void Initialise();
};

/* Editor member references into a light. member_offset carries a pseudo id
 * (0x80000002 up) instead of a byte offset. */
class EdRefRTL : public EdRef {
  public:
    static void *operator new(size_t size) {
        return theMemoryManager.AllocPool(size, 1);
    }

    EdRefRTL(char *type_name, char *member_name, i32 offset, i32 member_size, i32 member_attributes, EdControl *member_control)
        : EdRef(type_name, member_name, offset, member_size, member_attributes, member_control, 0) {
    }

    virtual void GetMemberData(void *object, i32 requested_type, void *data, i32 data_size);
    virtual void SetMemberData(void *object, i32 requested_type, void *data, i32 data_size, i16 *);
};

extern "C" {}

/* Editor member references into a fog zone; colours are edited as 0..1
 * vectors, alphas and the low-quality density as 0..1 against 128. */
class EdRefFog : public EdRef {
  public:
    static void *operator new(size_t size) {
        return theMemoryManager.AllocPool(size, 1);
    }

    EdRefFog(char *type_name, char *member_name, i32 offset, i32 member_size, i32 member_attributes, EdControl *member_control)
        : EdRef(type_name, member_name, offset, member_size, member_attributes, member_control, 0) {
    }

    virtual void GetMemberData(void *object, i32 requested_type, void *data, i32 data_size);
    virtual void SetMemberData(void *object, i32 requested_type, void *data, i32 data_size, i16 *);
};

extern "C" { // GLOBAL: LEGOINDY 0x00932350
    static i32 rtl_dynamic_lights_enabled = 1;
    // GLOBAL: LEGOINDY 0x00932354
    static i32 curr_version = 5;
    // GLOBAL: LEGOINDY 0x00932358
    static f32 rtl_shadow_blend_rate = 2.0f;
    // GLOBAL: LEGOINDY 0x0093235c
    static NUVEC rtl_shadow_flicker = {0.1f, 0.1f, 0.1f};
    // GLOBAL: LEGOINDY 0x00932368
    static u16 rtl_uid = 1;
    // GLOBAL: LEGOINDY 0x00a31ee0
    static i32 rtl_dynamic_cnt = 0;
    // NOLINTNEXTLINE(readability-identifier-naming) -- the unit's public state name.
    // GLOBAL: LEGOINDY 0x00a31ed0
    BURN_SET *edrtl_edit_burnset = 0;
    // GLOBAL: LEGOINDY 0x00a31ed8
    NULSTHDR *rtl_dynamic_pool = 0;
    // GLOBAL: LEGOINDY 0x00a31edc
    i32 rtl_dynamic_max = 0;
    f32 RtlModifierIndexZero = 1.0f;
    // GLOBAL: LEGOINDY 0x00a31e90
    RTL_SET *curr_set = NULL;
    // GLOBAL: LEGOINDY 0x00932380
    i32 modifier_cnt = 1;
    static char *default_modifier_names[1] = {"default"};
    // GLOBAL: LEGOINDY 0x00932378
    f32 *modifiers = &RtlModifierIndexZero;
    // GLOBAL: LEGOINDY 0x0093237c
    char **modifier_names = default_modifier_names;
    // GLOBAL: LEGOINDY 0x009323c8
    static char *userid_names[16] = {"NO ID", "ID 1", "ID 2",  "ID 3",  "ID 4",  "ID 5",  "ID 6",  "ID 7",
                                     "ID 8",  "ID 9", "ID 10", "ID 11", "ID 12", "ID 13", "ID 14", "ID 15"};
    /* Camera direction names, in their own section to keep the data layout. */
    // GLOBAL: LEGOINDY 0x00932388
    static char *camdir_id_names[16] = {"ID 0", "ID 1", "ID 2",  "ID 3",  "ID 4",  "ID 5",  "ID 6",  "ID 7",
                                        "ID 8", "ID 9", "ID 10", "ID 11", "ID 12", "ID 13", "ID 14", "ID 15"};
}

extern "C" {
    /* nu2 helper; VC8 inlines it here and also keeps an out-of-line copy. The shared pointer it
       leaves keeps ambient in EBX. */
    // Not paired with a LIJ1 address: the functions here need it.
    static __inline void NuVecClear(NUVEC *v) {
        v->x = v->y = v->z = 0.0f;
    }
}

/* The engine's VuVec helpers (the same header edlevelall.cpp uses). VC8 inlines them here and keeps
 * out-of-line copies; the Rtl names keep them apart from edlevelall's. */
// Not paired with a LIJ1 address: the functions here need it.
static inline void RtlVuVecCopy(VuVec &destination, const VuVec &source) {
    destination.x = source.x;
    destination.y = source.y;
    destination.z = source.z;
    destination.w = source.w;
}

/* Sets the translation row; the row is a point, so w is forced to 1. */
// Not paired with a LIJ1 address: the functions here need it.
static void fun_00634150(VuMtx &matrix, const VuVec &translation) {
    RtlVuVecCopy(matrix.GetRow(3), translation);
    matrix.GetRow(3).w = 1.0f;
}

// FUNCTION: LEGOINDY 0x0057f260
void VuMtx::SetTranslation(const VuVec &translation) {
    fun_00634150(*this, translation);
}

// FUNCTION: LEGOINDY 0x0057f880
FogHelper::FogHelper() {
}

// FUNCTION: LEGOINDY 0x005807b0
void EdRefFog::SetMemberData(void *object, i32 requested_type, void *data, i32, i16 *) {
    RTL_FOG_MIGRATION *fog = static_cast<RTL_FOG_MIGRATION *>(object);
    CheckType(requested_type);
    switch (member_offset) {
        case EDREF_FOG_FOG_COLOUR: {
            NUVEC *colour = static_cast<NUVEC *>(data);
            fog->colour = (fog->colour & 0xff000000) |
                          (((static_cast<u32>(colour->z * 255.0f) & 0xff) << 8 | (static_cast<u32>(colour->y * 255.0f) & 0xff)) << 8) |
                          (static_cast<u32>(colour->x * 255.0f) & 0xff);
            break;
        }
        case EDREF_FOG_FOG_ALPHA:
            fog->colour_bytes[3] = 0;
            fog->colour |= static_cast<u32>(*static_cast<f32 *>(data) * 128.0f) << 24;
            break;
        case EDREF_FOG_HAZE_COLOUR: {
            NUVEC *colour = static_cast<NUVEC *>(data);
            fog->low_quality_colour =
                (fog->low_quality_colour & 0xff000000) |
                (((static_cast<u32>(colour->z * 255.0f) & 0xff) << 8 | (static_cast<u32>(colour->y * 255.0f) & 0xff)) << 8) |
                (static_cast<u32>(colour->x * 255.0f) & 0xff);

            break;
        }
        case EDREF_FOG_HAZE_DENSITY:
            fog->low_quality_colour_bytes[3] = 0;
            fog->low_quality_colour |= static_cast<u32>(*static_cast<f32 *>(data) * 128.0f) << 24;
            break;
        case EDREF_FOG_BLUR_DENSITY:
            fog->low_quality_density = static_cast<i32>(*static_cast<f32 *>(data) * 128.0f);
            break;
        case EDREF_FOG_DOF_F_STOP:
            fog->depth_of_field_fstop = static_cast<u8>(*static_cast<f32 *>(data) * 10.0f);
            break;
        case EDREF_FOG_POSITION:
            fog->position = *static_cast<NUVEC *>(data);
            break;
    }
}

extern "C" {
    // NOLINTNEXTLINE(readability-identifier-naming) -- the subsystem's public name.
    // FUNCTION: LEGOINDY 0x00581120
    void edrtlInitBurnset(BURN_SET *set) {
        i32 i;
        set->parameters.enabled = 1;
        set->parameters.start_angle = 0.0f;
        set->parameters.min_intensity = 0.0f;
        set->parameters.end_angle = 180.0f;
        set->parameters.max_intensity = 1.0f;
        set->parameters.intensity = 0.0f;
        set->parameters.intensity_mode = 0;
        set->parameters.dispersion = 0.0f;
        set->parameters.fragment_glow = 4.0f;
        set->parameters.threshold = 0.0f;
        set->parameters.source_available = 0;
        set->parameters.source_direction_x = 0.577f;
        set->parameters.source_direction_y = 0.577f;
        set->parameters.source_direction_z = 0.577f;
        set->parameters.source_inner_radius = 0.0f;
        set->parameters.source_inner_intensity = 1.0f;
        set->parameters.source_outer_radius = 180.0f;
        set->parameters.source_outer_intensity = 0.0f;
        set->parameters.source_falloff_power = 1.0f;
        set->parameters.source_fade_start = 0.0f;
        set->parameters.source_fade_end = 0.0f;
        set->parameters_copy = set->parameters;
        set->overshooting_up = 0;
        set->overshooting_down = 0;
        set->settling = 0;
        set->snap_next = 1;
        set->normal_rate = 1.0f;
        set->overshoot_rate = 4.0f;
        set->overshoot_cutin = 0.2f;
        set->overshoot_amount = 0.5f;
        set->overbright_cap = 1.9f;
        set->overdark_cap = 0.0f;
        set->active_count = 0;
        set->selected_index = -1;
        set->default_radius = 1.0f;
        set->default_falloff = 0.2f;
        set->loaded = 0;
        for (i = 0; i < 32; ++i) {
            set->burnouts[i].active = 0;
        }
    }

    // FUNCTION: LEGOINDY 0x00581230
    void rtlSetAssocName(i32 index, char *name) {
        if (index < 16) {
            camdir_id_names[index] = name;
        }
    }

    // FUNCTION: LEGOINDY 0x00581250
    void rtlSetUserIdName(i32 index, char *name) {
        if (index < 16 && index > 0) {
            userid_names[index] = name;
        }
    }

    // FUNCTION: LEGOINDY 0x00581270
    i32 rtlFindByUserId(RTL_SET *set, i32 user_id) {
        i32 index;
        if (set != NULL) {
            for (index = 0; index < 128; ++index) {
                if (set->lights[index].type != 0 && set->lights[index].user_id == user_id) {
                    return index;
                }
            }
        }
        return -1;
    }

    // FUNCTION: LEGOINDY 0x005812b0
    i32 rtlGetDirection(RTL_SET *set, i32 index, NUVEC **out) {
        if (set == NULL || out == NULL || (u32)index > 128u) {
            return 0;
        }
        /* Index 128 is accepted: it reads the first fog entry's bytes behind the light table. */
        *out = &set->lights[index].direction;
        return 1;
    }

    // FUNCTION: LEGOINDY 0x005813f0
    void rtlDynamicFree(i32 id) {
        NULNKHDR *light;
        if (rtl_dynamic_pool != NULL && id >= 0 && id < rtl_dynamic_max) {
            light = NuLstGetByIdx(rtl_dynamic_pool, id);
            if (light != NULL) {
                NuLstFree(light);
                --rtl_dynamic_cnt;
            }
        }
    }

    // FUNCTION: LEGOINDY 0x00581430
    i32 rtlDynamicAllocTemplate(RTL_SET *set, i32 user_id) {
        i32 template_id;
        i32 id;
        RTL_LIGHT *light;
        template_id = rtlFindByUserId(set, user_id);
        if (template_id >= 0) {
            id = rtlDynamicAlloc();
            if (id >= 0) {
                light = (RTL_LIGHT *)NuLstGetByIdx(rtl_dynamic_pool, id);
                *light = set->lights[template_id];
                return id;
            }
        }
        return -1;
    }

    // FUNCTION: LEGOINDY 0x005814e0
    i32 rtlDynamicSetPos(i32 id, NUVEC *position) {
        RTL_LIGHT *light;
        if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
            return 0;
        }
        light = (RTL_LIGHT *)NuLstGetByIdx(rtl_dynamic_pool, id);
        if (light == NULL || position == NULL) {
            return 0;
        }
        light->position = *position;
        return 1;
    }

    // FUNCTION: LEGOINDY 0x00581580
    i32 rtlDynamicSetRadii(i32 id, f32 inner, f32 outer) {
        RTL_LIGHT *light;
        if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
            return 0;
        }
        light = (RTL_LIGHT *)NuLstGetByIdx(rtl_dynamic_pool, id);
        if (light != NULL) {
            light->inner_radius = inner;
            light->outer_radius = inner > outer ? inner : outer;
            return 1;
        }
        return 0;
    }

    // FUNCTION: LEGOINDY 0x005815f0
    i32 rtlDynamicSetColours(i32 id, NUVEC *colour, NUVEC *secondary) {
        RTL_LIGHT *light;
        if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
            return 0;
        }
        light = (RTL_LIGHT *)NuLstGetByIdx(rtl_dynamic_pool, id);
        if (light == NULL || (colour == NULL && secondary == NULL)) {
            return 0;
        }
        if (colour != NULL) {
            light->colour = *colour;
        }
        if (secondary != NULL) {
            light->secondary_colour = *secondary;
        }
        return 1;
    }

    // FUNCTION: LEGOINDY 0x00581660
    i32 rtlDynamicEnable(i32 id, i32 enabled) {
        RTL_LIGHT *light;
        i32 previous;
        if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
            return 0;
        }
        light = (RTL_LIGHT *)NuLstGetByIdx(rtl_dynamic_pool, id);
        if (light != NULL) {
            previous = !light->disabled;
            light->disabled = enabled == 0;
            return previous;
        }
        return 0;
    }

    // FUNCTION: LEGOINDY 0x005816b0
    i32 rtlDynamicSetDirection(i32 id, NUVEC *direction) {
        RTL_LIGHT *light;
        if (rtl_dynamic_pool == NULL || id < 0 || id >= rtl_dynamic_max) {
            return 0;
        }
        light = (RTL_LIGHT *)NuLstGetByIdx(rtl_dynamic_pool, id);
        if (light != NULL && direction != NULL) {
            light->direction = *direction;
            return 1;
        }
        return 0;
    }

    // FUNCTION: LEGOINDY 0x00581890
    i32 rtlDynamicMasterEnable(i32 enabled) {
        i32 old = rtl_dynamic_lights_enabled;
        rtl_dynamic_lights_enabled = enabled;
        return old;
    }

    // FUNCTION: LEGOINDY 0x005818a0
    i32 rtlResetDynamic(void) {
        if (rtl_dynamic_pool != NULL) {
            NULNKHDR *entry = NuLstGetNext(rtl_dynamic_pool, NULL);
            while (entry != NULL) {
                NULNKHDR *next = NuLstGetNext(rtl_dynamic_pool, entry);
                NuLstFree(entry);
                entry = next;
            }
            rtl_dynamic_cnt = 0;
        }
        return rtl_dynamic_max;
    }

    // FUNCTION: LEGOINDY 0x005818f0
    i32 rtlInitDynamic(VARIPTR *buffer, VARIPTR end, i32 max_lights) {
        rtl_dynamic_pool = NuLstCreateBuff(max_lights, sizeof(RTL_LIGHT), buffer, end, 0x10);
        rtl_dynamic_max = max_lights;
        rtl_dynamic_cnt = 0;
        return max_lights;
    }

    // FUNCTION: LEGOINDY 0x00581b80
    void rtlSetShadowFlickerScale(NUVEC *scale) {
        rtl_shadow_flicker = *scale;
    }

    // FUNCTION: LEGOINDY 0x00581ba0
    void rtlSetShadowFlickerBlendTime(f32 time) {
        if (time != 0.0f) {
            rtl_shadow_blend_rate = 1.0f / time;
        } else {
            rtl_shadow_blend_rate = 10000.0f;
        }
    }

    // FUNCTION: LEGOINDY 0x00581bd0
    void rtlSwapEndianess32(void) {
    }

    // FUNCTION: LEGOINDY 0x00581be0
    void IndexLights(RTL_SET *set, VARIPTR *buffer, i32 buffer_end) {
        RTL_LIGHT *light;
        f32 minimum_x;
        f32 maximum_x;
        f32 maximum_z;
        f32 minimum_z;
        i32 column;
        i32 row;
        i32 index;
        i32 count;
        RTL_INDEX *grid;
        f32 size_x;
        f32 size_z;
        i8 *indices;

        grid = (RTL_INDEX *)buffer->void_ptr;
        buffer->addr += sizeof(RTL_INDEX);
        memset(grid, 0, sizeof(*grid));
        minimum_x = FLT_MAX;
        maximum_x = -FLT_MAX;
        minimum_z = FLT_MAX;
        maximum_z = -FLT_MAX;
        for (light = set->lights; light->type != 0; ++light) {
            minimum_x = MIN(minimum_x, light->position.x - light->outer_radius);
            maximum_x = MAX(maximum_x, light->position.x + light->outer_radius);
            minimum_z = MIN(minimum_z, light->position.z - light->outer_radius);
            maximum_z = MAX(maximum_z, light->position.z + light->outer_radius);
        }

        if (minimum_x > maximum_x || minimum_z > maximum_z) {
            return;
        }
        grid->offset_x = -minimum_x;
        grid->offset_z = -minimum_z;
        size_x = maximum_x - minimum_x;
        size_z = maximum_z - minimum_z;
        if (size_x <= 0.0f || size_z <= 0.0f) {
            return;
        }
        if (size_x > size_z) {
            grid->width = 16;
            count = (i32)((size_z * 16.0f) / size_x) + 1;
            grid->depth = count > 16 ? 16 : count;
            grid->scale = 16.0f / size_x;
        } else {
            grid->depth = 16;
            count = (i32)((size_x * 16.0f) / size_z) + 1;
            grid->width = count > 16 ? 16 : count;
            grid->scale = 16.0f / size_z;
        }

        grid->cells = (i8 **)((buffer->addr + 3) & ~3u);
        buffer->addr = (buffer->addr + 3) & ~3u;
        buffer->addr += grid->width * grid->depth * sizeof(char *);

        for (row = 0; row < grid->depth; ++row) {
            minimum_z = (f32)(row) / grid->scale - grid->offset_z;
            maximum_z = (f32)(row + 1) / grid->scale - grid->offset_z;
            for (column = 0; column < grid->width; ++column) {
                grid->cells[row * grid->width + column] = (i8 *)buffer->void_ptr;
                ++buffer->addr;
                indices = grid->cells[row * grid->width + column];
                *indices = 0;
                minimum_x = (f32)(column) / grid->scale - grid->offset_x;
                maximum_x = (f32)(column + 1) / grid->scale - grid->offset_x;
                light = set->lights;
                index = 0;
                while (light->type != 0) {
                    if (light->type != RTL_LIGHT_CAMDIR) {
                        if (light->position.x + light->outer_radius < minimum_x) {
                            ++index;
                            ++light;
                            continue;
                        }
                        if (light->position.x - light->outer_radius > maximum_x) {
                            ++index;
                            ++light;
                            continue;
                        }
                        if (light->position.z + light->outer_radius < minimum_z) {
                            ++index;
                            ++light;
                            continue;
                        }
                        if (light->position.z - light->outer_radius > maximum_z) {
                            ++index;
                            ++light;
                            continue;
                        }
                    }
                    ++indices[0];
                    indices[indices[0]] = (i8)index;
                    ++buffer->addr;
                    ++index;
                    ++light;
                }
            }
        }
        grid->enabled = 1;
    }

    // FUNCTION: LEGOINDY 0x00581f10
    RTL_SET *rtlLoadSet(char *path, VARIPTR *buffer, VARIPTR buffer_end) {
        RTL_SET *set;
        i32 i;
        buffer->addr = (buffer->addr + 3) & ~3u;
        set = (RTL_SET *)buffer->void_ptr;
        memset(set, 0, sizeof(*set));
        NuFileLoadBuffer(path, buffer->void_ptr, buffer_end.addr - buffer->addr);
        switch (set->header) {
            case 1:
                rtlSwapSetEndianess(path);
                break;
            case 2:
                set->legacy_fog[0].radius = 10.0f;
                NuVecClear(&set->legacy_fog[0].position);
                set->legacy_fog[0].type = 1;
                for (i = 1; i < 32; ++i) {
                    set->legacy_fog[i].type = 0;
                }
            case 3:
                i = 32;
                while (i--) {
                    set->fog[i] = set->legacy_fog[i];
                }
                for (i = 64; i < 128; ++i) {
                    set->lights[i].type = 0;
                }
            case 4:
                for (i = 0; i < 128; ++i) {
                    set->lights[i].next_index = -1;
                    set->lights[i].previous_index = -1;
                    set->lights[i].modifier = 0;
                    set->lights[i].intensity = 1.0f;
                }
            default:
                for (i = 0; i < 128; ++i) {
                    set->lights[i].uid = rtl_uid++;
                    if (rtl_uid == 0) {
                        rtl_uid = 1;
                    }
                    set->lights[i].chain_lights = set->lights;
                }
                break;
        }
        set->header = curr_version;
        buffer->addr += sizeof(*set);
        IndexLights(set, buffer, buffer_end.addr);
        return set;
    }

    // FUNCTION: LEGOINDY 0x00582090
    void rtlSaveSet(char *path, RTL_SET *set) {
        NUFILE file = NuFileOpen(path, 1);
        if (file != 0) {
            NuFileWrite(file, set, sizeof(RTL_SET));
            NuFileClose(file);
        }
    }

    // FUNCTION: LEGOINDY 0x005820d0
    RTL_SET *rtlGetCurrentSet(void) {
        return curr_set;
    }

    // FUNCTION: LEGOINDY 0x00582260
    void rtlReset(RTL_DATA *data) {
        rtlResetEx(data, 0);
    }

    // FUNCTION: LEGOINDY 0x00582580
    void rtlSetModifiers(f32 *values, char **names, i32 count) {
        modifiers = values;
        modifier_names = names;
        modifier_cnt = count > 32 ? 32 : count;
    }

    // NOLINTNEXTLINE(readability-identifier-naming) -- the subsystem's public name.
    // FUNCTION: LEGOINDY 0x005847f0
    void edrtlCalculateBurnout(BURN_SET *set, f32 *threshold, f32 *intensity, f32 *dispersion, NUVEC *camera_position, f32 frame_time) {
        i32 i;
        f32 nearest_distance = -1.0f;
        i32 nearest_index = -1;
        f32 desired_threshold;
        f32 desired_intensity;
        f32 desired_dispersion;
        if (set == NULL) {
            set = edrtl_edit_burnset;
        }
        if (set == NULL) {
            *threshold = 0.0f;
            *intensity = 0.0f;
            *dispersion = 0.0f;
            return;
        }

        for (i = 0; i < 32; ++i) {
            if (set->burnouts[i].active) {
                f32 distance = NuVecDist(camera_position, &set->burnouts[i].position, NULL);
                if (distance < set->burnouts[i].radius + set->burnouts[i].falloff &&
                    (nearest_distance < 0.0f || distance < nearest_distance)) {
                    nearest_index = i;
                    nearest_distance = distance;
                }
            }
        }

        if (nearest_index != -1) {
            if (nearest_distance > set->burnouts[nearest_index].radius) {
                f32 fraction = (nearest_distance - set->burnouts[nearest_index].radius) / set->burnouts[nearest_index].falloff;
                desired_threshold = (set->burnouts[nearest_index].threshold * (1.0f - fraction)) + (set->parameters.threshold * fraction);
                desired_intensity = set->burnouts[nearest_index].intensity * (1.0f - fraction) + set->parameters.intensity * fraction;
                desired_dispersion = set->burnouts[nearest_index].flare * (1.0f - fraction) + set->parameters.dispersion * fraction;
            } else {
                desired_threshold = set->burnouts[nearest_index].threshold;
                desired_intensity = set->burnouts[nearest_index].intensity;
                desired_dispersion = set->burnouts[nearest_index].flare;
            }
        } else {
            desired_threshold = set->parameters.threshold;
            desired_intensity = set->parameters.intensity;
            desired_dispersion = set->parameters.dispersion;
        }

        if (set->snap_next) {
            set->parameters_copy.threshold = desired_threshold;
            *threshold = set->parameters_copy.threshold;
            set->parameters_copy.intensity = desired_intensity;
            *intensity = set->parameters_copy.intensity;
            set->parameters_copy.dispersion = desired_dispersion;
            *dispersion = set->parameters_copy.dispersion;
            set->snap_next = 0;
            return;
        } else {
            f32 step = set->normal_rate * frame_time;
            if (desired_threshold > set->parameters_copy.threshold) {
                set->parameters_copy.threshold = (set->parameters_copy.threshold + step) > desired_threshold
                                                     ? desired_threshold
                                                     : (set->parameters_copy.threshold + step);
            } else if (desired_threshold < set->parameters_copy.threshold) {
                set->parameters_copy.threshold = desired_threshold > (set->parameters_copy.threshold - step)
                                                     ? desired_threshold
                                                     : (set->parameters_copy.threshold - step);
            }
            if (desired_dispersion > set->parameters_copy.dispersion) {
                set->parameters_copy.dispersion = desired_dispersion > (set->parameters_copy.dispersion + step)
                                                      ? desired_dispersion
                                                      : (set->parameters_copy.dispersion + step);
            } else if (desired_dispersion < set->parameters_copy.dispersion) {
                set->parameters_copy.dispersion = (set->parameters_copy.dispersion - step) > desired_dispersion
                                                      ? desired_dispersion
                                                      : (set->parameters_copy.dispersion - step);
            }

            if (!set->settling && !set->overshooting_up && !set->overshooting_down) {
                if (desired_intensity >= set->overshoot_cutin + set->parameters_copy.intensity) {
                    set->overshooting_up = 1;
                } else if (set->parameters_copy.intensity - set->overshoot_cutin >= desired_intensity) {
                    set->overshooting_down = 1;
                }
            }

            if (set->overshooting_up || set->overshooting_down) {
                f32 intensity_target;
                step = set->overshoot_rate * frame_time;
                if (set->overshooting_up) {
                    intensity_target = desired_intensity + set->overshoot_amount;
                    if (intensity_target > set->overbright_cap) {
                        intensity_target = desired_intensity > set->overbright_cap ? desired_intensity : set->overbright_cap;
                    }
                } else {
                    intensity_target = desired_intensity - set->overshoot_amount;
                    if (intensity_target < set->overdark_cap) {
                        intensity_target = set->overdark_cap > desired_intensity ? desired_intensity : set->overdark_cap;
                    }
                }
                desired_intensity = intensity_target;
            }
            if (desired_intensity > set->parameters_copy.intensity) {
                set->parameters_copy.intensity = (set->parameters_copy.intensity + step) > desired_intensity
                                                     ? desired_intensity
                                                     : (set->parameters_copy.intensity + step);
            } else if (desired_intensity < set->parameters_copy.intensity) {
                set->parameters_copy.intensity = desired_intensity > (set->parameters_copy.intensity - step)
                                                     ? desired_intensity
                                                     : (set->parameters_copy.intensity - step);
            }
            if (set->settling && desired_intensity == set->parameters_copy.intensity) {
                set->settling = 0;
            }
            if ((set->overshooting_up || set->overshooting_down) && desired_intensity == set->parameters_copy.intensity) {
                set->overshooting_up = 0;
                set->overshooting_down = 0;
                set->settling = 1;
            }
        }
        *threshold = set->parameters_copy.threshold;
        *intensity = set->parameters_copy.intensity;
        *dispersion = set->parameters_copy.dispersion;
    }

    // NOLINTNEXTLINE(readability-identifier-naming) -- the subsystem's public name.
    // FUNCTION: LEGOINDY 0x00584c60
    void edrtlCalculateBurnoutEx(BURN_SET *set, BURN_PARAMETERS *parameters, NUVEC *camera_position, f32 frame_time) {
        memcpy(parameters, &set->parameters, sizeof(*parameters));
        edrtlCalculateBurnout(set, &parameters->threshold, &parameters->intensity, &parameters->dispersion, camera_position, frame_time);
    }
}
extern "C" {
    // NOLINTNEXTLINE(readability-identifier-naming) -- the subsystem's public name.
    // FUNCTION: LEGOINDY 0x00584f20
    BURN_SET *edrtlBurnoutLoad(char *filename, VARIPTR *buffer, i32 unused_end) {
        BURN_SET *set;
        buffer->addr = (buffer->addr + 3) & ~3u;
        set = (BURN_SET *)buffer->addr;
        edrtlInitBurnset(set);
        set->loaded = edrtlBurnoutLoadSet(filename, set);
        edrtl_edit_burnset = set;
        buffer->addr += sizeof(BURN_SET);
        return set;
    }
}

extern "C" {}
