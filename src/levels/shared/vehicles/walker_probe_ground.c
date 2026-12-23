#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/walker_probe_ground.h"

typedef struct { u8 pad[0x10]; f32 x; f32 y; } WalkerMoby;
typedef struct {
    u8 pad[0xDC];
    f32 fDC;
    s16 hE0;
    s16 hE2;
    s16 hE4;
} MobyWalker;
typedef struct { u8 pad[16]; u8 sub[248 - 16]; f32 f; } S457;
typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L01_0045B538.c, which this file was cut from */
extern void walker_probe_ground(u8 *, u8 *, f32);
extern u8 *moby_reaction_vars(u8 *);
#define U8(p, o) (*(u8 *)((p) + (o)))
#define U16(p, o) (*(u16 *)((p) + (o)))
#define S32(p, o) (*(s32 *)((p) + (o)))
#define F32(p, o) (*(f32 *)((p) + (o)))

/* localdecomp:start func_L01_0045B6C8 */
#include "vu0.h"

typedef union { u128_t q; f32 f[4]; } WalkerProbePoint;
typedef struct { u8 pad0[0x18]; s32 m18; s32 m1C; u8 pad20[8]; f32 f28; } WalkerProbeHit;
extern WalkerProbeHit coll_result;
extern f32 coll_hit_normal[];
extern s32 coll_line(WalkerProbePoint *, WalkerProbePoint *, s32, u8 *, s32);
extern s32 collision_hit_material(void);
extern void vec_set_length(f32 *, f32 *, f32);

/* from rac2-decomp's func_002B5BC0 (rac3 adds the ground-type re-probe) */
/* Probes the ground under a walker, from its step-up height down to depth below the moby (or to
   its step-down depth when depth is 0), and records the ground height, moby, material and
   normal. Ground materials 0 and 3 are probed a second time with an extra flag. */
void walker_probe_ground(u8 *moby, u8 *walker, f32 depth) {
    WalkerProbePoint top;
    WalkerProbePoint bottom;
    s32 flags;
    u8 *zone;

    top.q = *(u128_t *)(moby + 0x10);
    top.f[2] += F32(walker, 8) + 0.1f;
    if (depth != 0.0f) {
        bottom.q = *(u128_t *)(moby + 0x10);
        bottom.f[2] -= depth;
    } else {
        bottom.q = *(u128_t *)(moby + 0x10);
        bottom.f[2] -= F32(walker, 0xC) + 0.1f;
        /* flags is only set on this path, yet the re-probe below reads it on both. */
        flags = 2;
    }
    if (coll_line(&top, &bottom, 2, moby, 0)) {
        F32(walker, 0x90) = coll_result.f28;
        S32(walker, 0x88) = coll_result.m18;
        S32(walker, 0x8C) = coll_result.m1C;
        S32(walker, 0xD8) = collision_hit_material();
        if (S32(walker, 0xD8) != -1) {
            zone = moby_reaction_vars(moby);
            if (zone != 0 && U8(zone, 0x49) != 0 && U16(zone, 0x4A) != 0 &&
                ((U16(zone, 0x4A) >> S32(walker, 0xD8)) & 1)) {
                if (0.3f < F32(moby, 0x18) - F32(walker, 0x90)) {
                    S32(walker, 0xD8) = -1;
                    F32(walker, 0x90) = 0.0f;
                    S32(walker, 0x88) = 0;
                    S32(walker, 0x8C) = 0;
                }
            } else if (S32(walker, 0xD8) == 0 || S32(walker, 0xD8) == 3) {
                if (coll_line(&top, &bottom, flags | 0x20, moby, 0)) {
                    F32(walker, 0x90) = coll_result.f28;
                    S32(walker, 0x88) = coll_result.m18;
                    S32(walker, 0x8C) = coll_result.m1C;
                    S32(walker, 0xD8) = collision_hit_material();
                } else {
                    F32(walker, 0x90) = 0.0f;
                    S32(walker, 0x88) = 0;
                    S32(walker, 0x8C) = 0;
                    S32(walker, 0xD8) = -1;
                    qzero(walker + 0x50);
                }
            }
        }
        vec_set_length((f32 *)(walker + 0x50), coll_hit_normal, 1.0f);
    } else {
        F32(walker, 0x90) = 0.0f;
        S32(walker, 0x88) = 0;
        S32(walker, 0x8C) = 0;
        S32(walker, 0xD8) = -1;
        qzero(walker + 0x50);
    }
}
/* localdecomp:end func_L01_0045B6C8 */
