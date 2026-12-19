#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) VolumeVector;
typedef int VolumeQuad __attribute__((mode(TI)));
extern u8 *D_00244060;
extern void func_00280448_0027BBB8(void *, void *, void *);

/* localdecomp:start func_0027BBB8 */
s32 func_0027BBB8(void *a, s32 idx, VolumeQuad *out) {
    VolumeVector v;
    VolumeVector r;
    u8 *e;
    VolumeQuad p, q, t;
    if (idx == -1) {
        return 0;
    }
    e = D_00244060 + idx * 0x80;
    __asm__("lqc2 %0, %1" : "=j"(p) : "m"(*(VolumeVector *)a));
    __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(VolumeVector *)(e + 0x30)));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(t) : "j"(p), "j"(q));
    __asm__("sqc2 %1, %0" : "=m"(v) : "j"(t));
    v.w = 0.0f;
    func_00280448_0027BBB8(&r, &v, e + 0x40);
    if (out != 0) {
        *out = *(VolumeQuad *)&r;
    }
    if (r.x >= -1.0f && r.x <= 1.0f && r.y >= -1.0f && r.y <= 1.0f && r.z >= -1.0f && r.z <= 1.0f) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_0027BBB8 */
