// legoapi/bolts.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include "legoapi/core/input/qrand.h"
#include "legoapi/items/collect/torpedo.h"
#include "nu2api/nufile/nufpar.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* Bolts unit: bolts.c and the bolt runtime are one translation unit, so
   private helpers inline into their callers. C entry points keep C linkage
   via extern "C". */

extern "C" {
    typedef i32 (*BOLT_HIT_PART_FN)(BOLT *, PART *);
}
extern "C" {
    void BT_damage(NUFPAR *parser);

    void BT_duration(NUFPAR *parser);

    void BT_radius(NUFPAR *parser);

    void BT_rand_angle(NUFPAR *parser);

    void BT_scale(NUFPAR *parser);

    void BT_speed(NUFPAR *parser);
}
extern "C" {}
extern "C" {}
extern "C" {}

// FUNCTION: LEGOINDY 0x005cca70
extern "C" void Bolt_Reflect(NUVEC *normal, NUVEC *incoming, NUVEC *out) {
    f32 twice_dot = (normal->x * incoming->x + normal->y * incoming->y + normal->z * incoming->z) * 2.0f;
    out->x = incoming->x - normal->x * twice_dot;
    out->y = incoming->y - normal->y * twice_dot;
    out->z = incoming->z - normal->z * twice_dot;
}

extern "C" {}
extern "C" {}
extern "C" { // GLOBAL: LEGOINDY 0x00ac9558
    static BOLTTYPE *BT_bolttype = 0;

    // FUNCTION: LEGOINDY 0x005cd040
    void BT_speed(NUFPAR *parser) {
        BT_bolttype->speed = NuFParGetFloat(parser);
    }

    // FUNCTION: LEGOINDY 0x005cd060
    void BT_duration(NUFPAR *parser) {
        BT_bolttype->lifetime = NuFParGetFloat(parser);
    }

    // FUNCTION: LEGOINDY 0x005cd080
    void BT_radius(NUFPAR *parser) {
        BT_bolttype->radius = NuFParGetFloat(parser);
    }

    // FUNCTION: LEGOINDY 0x005cd0a0
    void BT_scale(NUFPAR *parser) {
        BT_bolttype->scale = NuFParGetFloat(parser);
    }

    // FUNCTION: LEGOINDY 0x005cd0c0
    void BT_rand_angle(NUFPAR *parser) {
        BT_bolttype->spread = (i32)((f64)NuFParGetFloat(parser) * (f64)(65536.0f / 360.0f));
    }

    // FUNCTION: LEGOINDY 0x005cd4b0
    void BT_damage(NUFPAR *parser) {
        BT_bolttype->damage = (u8)(NuFParGetInt(parser));
    }

    // FUNCTION: LEGOINDY 0x005cd830
    void Bolt_GetShootOrigin_Default(GAMEOBJECT *object, NUVEC *position) {
        *position = object->collision_position;
    }

    // FUNCTION: LEGOINDY 0x005cd8b0
    f32 Bolt_ObjTargetPosYAdjust(GAMEOBJECT *object) {
        f32 height = object->collision_half_height;
        f64 random = qrand();
        return (f32)(random * ((height * 2.0f) / 65535.0) - height);
    }
}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}

// Private rotation leaves take the matrix in EAX and angle in ECX (VC8 internal ABI).

extern "C" {}
