#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/hero.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `turret_damage_update`. Constants changed from PAL to NTSC-U: 5 -> 6; 0.0432
 * -> 0.03; 0.432 -> 0.3; 15 -> 18.
 */
#include "vu0.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L04_003D1350 */
typedef struct {
    u8 pad0[0x84];
    s32 unk_84;
    u8 pad88[8];
    s32 unk_90;
    u8 pad94[4];
    s32 timer;
    u8 pad9C[0x1C];
    f32 base_height;
    u8 padBC[0x18];
    s32 unk_D4;
    u8 padD8[0x18];
    u8 padF0[0x48];
    f32 unk_138;
    u8 pad13C[0x7C];
    f32 unk_1B8;
} TurretDamageVars;


extern u8 *moby_array_base_marcadia_us;
__asm__(".extern D_L04_001DFE1C, 4");
extern f32 D_L04_001DEBC0_003D1350;
__asm__(".extern D_L04_001DEBC0_003D1350, 4");
extern f32 turret_gunner_damage_scale_us;
__asm__(".extern D_L04_001DEBF4, 4");
extern struct Hero hero_us;
extern void moby_colour_pulse_update_us(void *, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void damage_queue_add_unpushed(void *, void *, s32, void *, f32);
extern s32 timer_tick_us(void *);
extern void hero_death_done_us(void);
extern void moby_set_triggered(void *, s32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern void func_003BF4F8(void *, void *);
extern void turret_wreck_smoke_us(void *, void *);
extern void turret_destroy(void *, void *);


/* Update for the mountable object: handles its wrecked state (5), then incoming hits. Returns 0
   once it has no health left or is in the wrecked state, otherwise 1. */
s32 turret_damage_update_us(struct Moby *o, struct TurretVars *s) {
    TurretDamageVars *st = (TurretDamageVars *)s;
    struct Moby *a;
    struct MobyHit *h;
    s32 b;
    s32 idx;
    f32 f;

    moby_colour_pulse_update_us(o, &s->reaction);
    if (o->state == 5) {
        o->glow_color = 0;
        b = o->cur_seq;
        if ((u32)(b - 1) < 2 || (u8)b == 5 || (u8)b == 4) {
            if (o->anim_flags & 2) {
                moby_anim_blend_us(o, 0, 0, 6);
            }
        }
        if (st->unk_D4 != 0) {
            idx = ((TurretDamageUpdateVars *)((struct Moby *)st->unk_D4)->pvar)->unk_50;
            if (idx == -1) {
                st->unk_D4 = 0;
            } else {
                a = moby_array_base_marcadia_us + (idx << 8);
                if (a == 0 || a->state == 0xFE || a->state == 0xFD) {
                    st->unk_D4 = 0;
                } else {
                    damage_queue_add_unpushed(a, o, 0x10001, &o->position, 9999.0f);
                }
            }
        }
        if (st->unk_90 != 0) {
            if (st->timer != 0) {
                if (timer_tick_us(&st->timer) != 0) {
                    hero_death_done_us();
                    moby_set_triggered(o, 0);
                    st->timer = 0;
                }
            }
        } else {
            st->unk_138 = st->unk_138 + DEG_TO_RAD(0.5f);
            f = st->unk_138;
            if (DEG_TO_RAD(40.0f) < st->unk_138) {
                st->unk_138 = DEG_TO_RAD(40.0f);
            }
            st->unk_1B8 = st->unk_138;
            joint_layer_drive(o, &s->layer_F0, 2, 0.0299999993f, 0.300000012f);
            joint_layer_drive(o, &s->layer_170, 3, 0.0299999993f, 0.300000012f);
        }
        o->position.z = o->position.z + (st->base_height - D_L04_001DEBC0_003D1350 - o->position.z) * 0.11f;
        turret_wreck_smoke_us(o, s);
        return 0;
    }
    h = damage_queue_get(o, 1, 0);
    if (h != 0) {
        if (timer_tick_us(s->unk_84) != 0) {
            if (o->state == 3) {
                h->damage = h->damage * turret_gunner_damage_scale_us;
            }
            f = s->health - h->damage;
            s->health = f;
            if (f < 0.0f) {
                s->health = 0.0f;
            }
            s->reaction.pulse.to[0] = 0xFF;
            func_003BF4F8(o, &s->reaction);
            if (hero_us.vehicle_moby == o) {
                hero_us.unk_21C = 0x12;
            }
            st->unk_84 = 0x1E;
        }
        o->hit = 0xFF;
        if (s->health == 0.0f) {
            turret_destroy(o, s);
            return 0;
        }
        return 1;
    }
    timer_tick_us(s->unk_84);
    return 1;
}
/* localdecomp:end func_L04_003D1350 */
