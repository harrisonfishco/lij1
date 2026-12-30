// gameapi/unk_005c57b0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/ai/aisys_alloc.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

struct Unklb1x_5e2_2c0Inner {
    i32 id;
    char pad[8];
    u8 b0c;
    u8 b0d;
};

struct Unklb1x_5e2_2c0 {
    char pad0[0x3ec];
    i32 f3ec;
    u8 f3f0;
    char pad1[0x15d0 - 0x3f1];
    Unklb1x_5e2_2c0Inner *inner;
};

struct Unk5e2220Entry {
    i32 id;

    union {
        char pad[8];
        i32 target;
    };

    u8 b0c;
    u8 b0d;
    char pad0e[6];
};

struct Unk5c58f0Table {
    i16 f0;
    i16 count;
    Unk5e2220Entry *entries;
};

typedef i32 (*Unk5e2220Cb)(Unk5e2220Entry *, Unklb1x_5e2_2c0 *, i32, u8, u8);

struct Unk5e20e0Buf {
    u16 count;
    void *data;
};

Unk5e20e0Buf *FUN_005c57b0(void *cursor, void *end, i32 n) {
    Unk5e20e0Buf *b = 0;
    if (n != 0) {
        b = (Unk5e20e0Buf *)AISysBufferAlloc((VARIPTR *)cursor, (VARIPTR *)end, 8);
        if (b != 0) {
            b->data = AISysBufferAlloc((VARIPTR *)cursor, (VARIPTR *)end, n * 20);
            if (b->data != 0) {
                b->count = (u16)n;
            }
        }
    }
    return b;
}

#include <string.h>
#include "lb1/nu2api/numath/nutrig_unk.h"

struct Unk5e2130Buf {
    unsigned short pad0;
    short count;
    void *data;
};

extern "C" void (*AIPathCnxHelperSysInitFn)(void *);
struct WORLDINFO_s;

void AIPathCnxHelperSysReset(WORLDINFO_s *ctx, Unk5e2130Buf *b) {
    if (b != 0) {
        if (b->count != 0) {
            memset(b->data, 0, b->count * 20);
            b->count = 0;
        }
        if (AIPathCnxHelperSysInitFn != 0) {
            AIPathCnxHelperSysInitFn(ctx);
        }
    }
}

Unk5e2220Entry *FUN_005c5850(Unk5c58f0Table *t, i32 id, u8 b, i32 c, u8 d) {
    Unk5e2220Entry *helper = NULL;
    if (t != NULL) {
        if (t->count < t->f0 && id != 0) {
            Unk5e2220Entry *existing = t->entries;
            i32 index;
            for (index = 0; index < t->count; ++index, ++existing) {
                if (existing->id == id && d == existing->b0d && c == existing->target) {
                    if (existing->b0c != b) {
                        existing->b0c = 0xff;
                    }
                    return existing;
                }
            }
            helper = &t->entries[t->count];
            t->count++;
            helper->id = id;
            helper->b0c = b;
            helper->target = c;
            helper->b0d = d;
        }
    }
    return helper;
}

Unk5e2220Entry *FUN_005c58f0(Unk5c58f0Table *t, Unklb1x_5e2_2c0 *p, i32 id, u8 a, u8 b, Unk5e2220Cb cb) {
    if (id == 0 && p != 0) {
        id = p->f3ec;
        a = p->f3f0;
    }
    if (t != 0 && id != 0) {
        Unk5e2220Entry *e = t->entries;
        for (i32 i = 0; i < t->count; i++, e++) {
            if (e->id == id && (e->b0c == 0xff || e->b0c == a) && b == e->b0d) {
                if (cb == 0 || !cb(e, p, id, a, b)) {
                    return e;
                }
            }
        }
    }
    return 0;
}

struct Unk5e22c0Inner {
    i32 id;
    char pad[8];
    u8 b0c;
    u8 b0d;
};

struct Unk5e22c0 {
    u8 pad0[0x3ec - 0x0];
    i32 f3ec;
    u8 f3f0;
    u8 pad3f1[0x1530 - 0x3f1];
    Unk5e22c0Inner *inner;
};

// from lb1 gameapi/unk_005e20c0.cpp
i32 FUN_005c5990(struct Ai445Obj *p_, u8 v) {
    Unk5e22c0 *p = (Unk5e22c0 *)p_;
    Unk5e22c0Inner *in = p->inner;
    if (in != 0 && p->f3ec == in->id && (in->b0c == 0xff || p->f3f0 == in->b0c)) {
        return v == in->b0d;
    }
    return 0;
}

struct Unk005c6330Obj {
    u8 pad0[0x5a - 0x0];
    u16 angle;
    u8 pad5c[0x190 - 0x5c];
    f32 f190, f194, f198;
    u8 pad19c[0x94c - 0x19c];
    f32 f94c, f950, f954;
    u8 pad958[0x13a4 - 0x958];
    f32 f13a4, f13a8, f13ac;
};

extern f32 g_unk00934828;

// from lb1 gameapi/unk_005e23d0.cpp
i32 FUN_005c6330(Unk005c6330Obj *o) {
    o->f13a4 = (NuSinApprox(o->angle) * g_unk00934828 + o->f94c - o->f190) * 10.0;
    o->f13ac = (NuCosApprox(o->angle) * g_unk00934828 + o->f954 - o->f198) * 10.0;
    o->f13a8 = (o->f950 - o->f194) * 10.0;
    return 1;
}
