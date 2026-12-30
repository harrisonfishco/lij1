#pragma once

#include "nu2api/nucore/nuvuvectype.h"
#include "nu2api/numath/numtx.h"

typedef struct VuMtx VuMtx;

struct __declspec(align(16)) VuMtx { // size 0x40

    NUMTX matrix; // 0x00
#ifdef __cplusplus
    VuMtx() {
    }

    VuMtx(f32 xx, f32 xy, f32 xz, f32 xw, f32 yx, f32 yy, f32 yz, f32 yw, f32 zx, f32 zy, f32 zz, f32 zw, f32 tx, f32 ty, f32 tz, f32 tw) {
        VuVecSet(&GetRow(0), xx, xy, xz, xw);
        VuVecSet(&GetRow(1), yx, yy, yz, yw);
        VuVecSet(&GetRow(2), zx, zy, zz, zw);
        VuVecSet(&GetRow(3), tx, ty, tz, tw);
    }

    VuMtx(const NUMTX *other);

    VuMtx(const NUMTX &other) : matrix(other) {
    }

    VuMtx &Set(const NUMTX *other);
    VuMtx &operator=(const NUMTX &other);
    VuMtx &operator=(const VuMtx &other);
    void SetTranslation(const VuVec &translation);

    VuVec &GetRow(i32 row) {
        return reinterpret_cast<VuVec *>(&matrix)[row];
    }

    VuVec &operator[](i32 row) {
        return GetRow(row);
    }

    VuMtx operator*(const VuMtx &other) const;
    VuVec fun_005c1eb0(i32 column) const;
    void SetScale(const VuVec &scale);
#endif
};
