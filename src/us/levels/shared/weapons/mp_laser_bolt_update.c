#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00561FF8 (src/levels/shared/L39_00561FF8.c) */
/* localdecomp:start func_L39_00561500 */
#include "vu0.h"

typedef struct { u8 *g; s32 pad; f32 v[4]; } MpLaserBoltHit;

extern u8 *mp_player_objects_us[] __attribute__((section(".sdata")));
extern MpLaserBoltHit coll_hit_moby_mp_us;
extern u8 zero_vector_mp_us[] __attribute__((section(".sdata")));
extern u8 mp_local_heroes_us[];
extern s32 moby_state_entered(void *);
extern s32 func_00388398(void *);
extern void func_003BD360(void *);
extern f32 func_00388770(void *);
extern void func_00388830(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void player_moby_lists_coll_on(s32);
extern s32 func_003CE740(void *, void *, s32, void *, void *);
extern void player_moby_lists_coll_off(void);
extern f32 func_003887C8(void *, void *);
extern void laser_bolt_impact_fx(void *);
extern void mp_laser_bolt_impact_embers_us(void *, void *);
extern void draw_callback_add(void *, void *);
extern void laser_bolt_draw(void *);

static __inline__ void step_00561FF8(vu0_v4 *out, u8 *pos, u8 *vel) {
    if (*(f32 *)(vel + 0x20) < func_00388770(vel)) {
        vec_add_ab(out, pos, vel);
    } else {
        func_00388830(out, vel, *(f32 *)(vel + 0x20));
        vec_add_ab(out, out, pos);
    }
}

static __inline__ s32 coll_00561FF8(void *from, void *to, s32 flags, void *ign, void *info, s32 player) {
    u8 *p = mp_player_objects_us[player];
    s32 hit;

    player = -1;
    if (p != 0) {
        player = *(s32 *)(p + 0x2548);
    }
    player_moby_lists_coll_on(player);
    hit = func_003CE740(from, to, flags, ign, info);
    player_moby_lists_coll_off();
    return hit;
}

void mp_laser_bolt_update_us(u8 *o) {
    u8 *st = *(u8 **)(o + 0x68);
    vu0_v4 old;
    vu0_v4 v;
    u8 b[0x30] __attribute__((aligned(16)));
    s32 hit;
    s32 n;
    f32 f;

    old = *(vu0_v4 *)(o + 0x10);
    if (o[0x20] == 0) {
        if (moby_state_entered(o) == 0) {
            vec_add_ab(o + 0x10, o + 0x10, st);
        }
        if (func_00388398(st + 0x24) != 0) {
            func_003BD360(o);
            return;
        }
        if (*(s32 *)(st + 0x30) == 0) {
            step_00561FF8(&v, o + 0x10, st);
            damage_info_fill(b, o, 0x10001, *(f32 *)(st + 0x34), zero_vector_mp_us);
            *(s32 *)(b + 0x28) = *(s32 *)(st + 0x44);
            hit = coll_00561FF8(o + 0x10, &v, 0x10, *(void **)(o + 0xB8), b, *(s32 *)(st + 0x40));
            if (hit != 0) {
                *(s32 *)(st + 0x30) = 1;
                *(vu0_v4 *)(st + 0x10) = *(vu0_v4 *)coll_hit_moby_mp_us.v;
                f = func_003887C8(o + 0x10, st + 0x10) / func_00388770(st);
                n = (s32)f;
                *(s32 *)(st + 0x24) = n;
                *(f32 *)(st + 0x28) = 1.0f / n;
                if (coll_hit_moby_mp_us.g == 0) {
                    laser_bolt_impact_fx(o);
                } else {
                    mp_laser_bolt_impact_embers_us(st + 0x10, mp_local_heroes_us);
                }
            }
        }
        draw_callback_add(laser_bolt_draw, o);
    }
    if (*(f32 *)(o + 0x10) < 2.0f || 1021.0f < *(f32 *)(o + 0x10) ||
        *(f32 *)(o + 0x14) < 2.0f || 1021.0f < *(f32 *)(o + 0x14) ||
        *(f32 *)(o + 0x18) < 2.0f || 1021.0f < *(f32 *)(o + 0x18)) {
        func_003BD360(o);
    }
}
/* localdecomp:end func_L39_00561500 */
