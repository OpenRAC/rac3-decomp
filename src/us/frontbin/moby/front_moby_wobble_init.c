#include "common.h"
#include "names/us/frontbin.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/moby_types.h"

/*
 * NTSC-U version of `moby_get_reaction_values` in
 * src/boot_elf/text/moby/moby_get_reaction_values.c: (frontbin), with a 60 Hz angular scale.
 */

extern const WobbleAxisValues D_U_001D9220;
extern const WobbleAxisValues D_U_001D9230;
extern const WobbleAxisValues D_U_001D9240;
extern const WobbleAxisValues D_U_001D9250;
extern const WobbleAxisValues D_U_001D9260;
extern const WobbleAxisValues D_U_001D9270;
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 rand_angle(void);
/* localdecomp:start func_U_003C1130 */
void front_moby_wobble_init(void *o_, void *c_, s32 pos_, s32 dir_, void *amp_, void *rate_, void *k48_, void *k54_, void *k6C_, void *k60_, void *k78_) {
    struct Moby *o = o_;
    MobyWobbleInitState *c = c_;
    vu0_v4 *pos = (vu0_v4 *)pos_;
    vu0_v4 *dir = (vu0_v4 *)dir_;
    f32 *amp = amp_, *rate = rate_, *k48 = k48_, *k54 = k54_, *k6C = k6C_, *k60 = k60_, *k78 = k78_;
    WobbleAxisValues l0, l10, l20, l30, l40, l50, l60;
    s32 i;
    l0 = D_U_001D9220;
    l10 = D_U_001D9230;
    l20 = D_U_001D9240;
    l30 = D_U_001D9250;
    l40 = D_U_001D9260;
    l50 = D_U_001D9250;
    l60 = D_U_001D9270;
    o->mode_flags |= 0x100;
    if (pos != 0) {
        vec_rotate_by_matrix(c, pos, o->matrix);
        __asm__(
            "lqc2 $vf1, %1\n"
            "lqc2 $vf2, %2\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "=m"(c->position) : "m"(c->position), "m"(o->position) : "vf1", "vf2");
        c->unk_10 = *pos;
    } else {
        c->position = o->position;
    }
    if (dir != 0) {
        c->rotation = *dir;
    } else {
        c->rotation = o->rotation;
    }
    if (amp == 0) amp = l50.v;
    if (rate == 0) rate = l60.v;
    if (k78 == 0) k78 = l30.v;
    if (k60 == 0) k60 = l40.v;
    if (k48 == 0) k48 = l0.v;
    if (k54 == 0) k54 = l10.v;
    if (k6C == 0) k6C = l20.v;
    for (i = 0; i < 3; i++) {
        c->unk_78[i] = k78[i];
        c->unk_48[i] = k48[i];
        c->unk_60[i] = k60[i];
        c->unk_54[i] = k54[i];
        c->unk_6C[i] = k6C[i];
        c->unk_84[i] = rand_angle();
        c->unk_9C[i] = amp[i];
        c->unk_90[i] = rate[i] * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
    }
}
/* localdecomp:end func_U_003C1130 */
