#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "vu0.h"

/* localdecomp:start func_L04_003D3228 */
typedef struct {
    u8 pad0[0x84];
    s32 w84;
    u8 pad88[8];
    s32 w90;
    u8 pad94[4];
    s32 w98;
    u8 pad9C[0x1C];
    f32 base_height;
    u8 padBC[0x18];
    s32 wD4;
    u8 padD8[0x18];
    u8 padF0[0x48];
    f32 f138;
    u8 pad13C[0x7C];
    f32 f1B8;
} TurretDamageVars;

typedef struct {
    u8 pad0[0x19E0];
    u8 *p19E0;
    u8 pad19E4[0xFFC];
} TurretDamageHeroView;

extern u8 *moby_array;
__asm__(".extern D_L04_001DFD9C, 4");
extern f32 turret_retract_depth;
__asm__(".extern D_L04_001DEB80, 4");
extern f32 turret_gunner_damage_scale;
__asm__(".extern D_L04_001DEBB4, 4");
extern TurretDamageHeroView hero;
extern void moby_colour_pulse_update(void *, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void damage_queue_add_unpushed(void *, void *, s32, void *, f32);
extern s32 timer_tick(void *);
extern void hero_death_done(void);
extern void moby_set_triggered(void *, s32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern u8 *damage_queue_get(void *, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern void turret_wreck_smoke(void *, void *);
extern void turret_destroy(void *, void *);

/* Update for the mountable object: handles its wrecked state (5), then incoming hits. Returns 0
   once it has no health left or is in the wrecked state, otherwise 1. */
s32 turret_damage_update(u8 *moby, u8 *pvars) {
    TurretDamageVars *st = (TurretDamageVars *)pvars;
    u8 *linked_moby;
    u8 *hit;
    s32 anim_seq;
    s32 idx;
    f32 value;

    moby_colour_pulse_update(moby, pvars + 0x1F0);
    if (moby[0x20] == 5) {
        *(s32 *)(moby + 0x78) = 0;
        anim_seq = moby[0x43];
        if ((u32)(anim_seq - 1) < 2 || (u8)anim_seq == 5 || (u8)anim_seq == 4) {
            if (moby[0x60] & 2) {
                moby_anim_blend(moby, 0, 0, 5);
            }
        }
        if (st->wD4 != 0) {
            idx = *(s32 *)(*(u8 **)(st->wD4 + 0x68) + 0x50);
            if (idx == -1) {
                st->wD4 = 0;
            } else {
                linked_moby = moby_array + (idx << 8);
                if (linked_moby == 0 || linked_moby[0x20] == 0xFE || linked_moby[0x20] == 0xFD) {
                    st->wD4 = 0;
                } else {
                    damage_queue_add_unpushed(linked_moby, moby, 0x10001, moby + 0x10, 9999.0f);
                }
            }
        }
        if (st->w90 != 0) {
            if (st->w98 != 0) {
                if (timer_tick(&st->w98) != 0) {
                    hero_death_done();
                    moby_set_triggered(moby, 0);
                    st->w98 = 0;
                }
            }
        } else {
            st->f138 = st->f138 + 0.008726646f;
            value = st->f138;
            if (0.6981317f < st->f138) {
                st->f138 = 0.6981317f;
            }
            st->f1B8 = st->f138;
            joint_layer_drive(moby, pvars + 0xF0, 2, 0.0432f, 0.43200004f);
            joint_layer_drive(moby, pvars + 0x170, 3, 0.0432f, 0.43200004f);
        }
        *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + (st->base_height - turret_retract_depth - *(f32 *)(moby + 0x18)) * 0.11f;
        turret_wreck_smoke(moby, pvars);
        return 0;
    }
    hit = damage_queue_get(moby, 1, 0);
    if (hit != 0) {
        if (timer_tick(pvars + 0x84) != 0) {
            if (moby[0x20] == 3) {
                *(f32 *)(hit + 0x2C) = *(f32 *)(hit + 0x2C) * turret_gunner_damage_scale;
            }
            value = *(f32 *)(pvars + 0x30) - *(f32 *)(hit + 0x2C);
            *(f32 *)(pvars + 0x30) = value;
            if (value < 0.0f) {
                *(f32 *)(pvars + 0x30) = 0.0f;
            }
            pvars[0x1F7] = 0xFF;
            moby_hit_flash_start_front(moby, pvars + 0x1F0);
            if (hero.p19E0 == moby) {
                *(s16 *)((u8 *)&hero + 0x21C) = 0xF;
            }
            st->w84 = 0x1E;
        }
        moby[0xA8] = 0xFF;
        if (*(f32 *)(pvars + 0x30) == 0.0f) {
            turret_destroy(moby, pvars);
            return 0;
        }
        return 1;
    }
    timer_tick(pvars + 0x84);
    return 1;
}
/* localdecomp:end func_L04_003D3228 */
