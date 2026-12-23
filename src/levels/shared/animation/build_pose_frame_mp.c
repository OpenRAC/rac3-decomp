#include "common.h"

/* localdecomp:start func_L39_006445F8 */
/* from this repo's func_L01_004E5520 (same code in level 1) */
typedef unsigned long u64l;
typedef struct {
    u64l a;
    u64l b;
    u64l c;
    u64l d;
} E_006445F8;
typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 hA;
    s16 hC;
    s16 hE;
    u64l x10;
    u64l data[1];
} H_006445F8;
extern E_006445F8 D_L39_002FA500[];
extern E_006445F8 D_L39_002FA508[];
extern E_006445F8 D_L39_002FA510[];
extern u64l func_L01_0040E8B0(u8 *, f32);

/* Builds a one-frame animation pose in out from the joints in a negative-terminated list (read
   from entry 1): rotations first, followed by extra_rotations identity rotations, then the
   scales that are not 1 and the translations that differ from the class's joint offsets. */
void func_L39_006445F8(s32 a0, s32 *joints, H_006445F8 *out, u8 *class_data, s32 extra_rotations) {
    u64l *p;
    u64l *q;
    s32 n, scale_count, translation_count, j, k, sz, i, tot;
    u64l v;

    out->x10 = 0x7FFF000000000000;
    p = out->data;
    for (n = 1; joints[n] >= 0; n++) {
        *p++ = D_L39_002FA500[joints[n]].a;
    }
    for (i = 0; i < extra_rotations; i++, n++) {
        *p++ = 0x7FFF000000000000;
    }
    scale_count = 0;
    k = 1;
    sz = n * 8;
    for (; joints[k] >= 0; k++) {
        u64l w = D_L39_002FA508[joints[k]].a;
        if (w != 0x100010001000) {
            *p = w;
            scale_count++;
            ((u16 *)p)[3] = k | 0x8000;
            p++;
        }
    }
    tot = n + scale_count;
    translation_count = 0;
    for (j = 1; joints[j] >= 0; j++) {
        v = D_L39_002FA510[joints[j]].a;
        if (v != (func_L01_0040E8B0(*(u8 **)(class_data + 24) + j * 16, 1.0f) & 0xFFFFFFFFFFFF)) {
            *p = v;
            translation_count++;
            ((u16 *)p)[3] = j;
            p++;
        }
    }
    if ((s32)p & 0xF) {
        *p++ = 0;
    }
    out->h0 = 0;
    out->h2 = 0;
    out->h4 = 0;
    q = p - 2;
    out->h6 = ((s32)q - (s32)out) >> 4;
    out->h8 = sz;
    out->hA = scale_count;
    out->hC = tot * 8;
    out->hE = translation_count;
}
/* localdecomp:end func_L39_006445F8 */
