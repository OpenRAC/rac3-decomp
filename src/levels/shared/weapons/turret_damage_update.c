#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "pvars/shared_effects.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L04_003D3228 */
typedef struct {
    u8 pad0[0x84];
    s32 unk_84;
    u8 pad88[8];
    s32 unk_90;
    u8 pad94[4];
    s32 unk_98;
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


extern u8 *moby_array;
__asm__(".extern D_L04_001DFD9C, 4");
extern f32 turret_retract_depth;
__asm__(".extern D_L04_001DEB80, 4");
extern f32 turret_gunner_damage_scale;
__asm__(".extern D_L04_001DEBB4, 4");
extern struct Hero hero;
extern void moby_colour_pulse_update(void *, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void damage_queue_add_unpushed(void *, void *, s32, void *, f32);
extern s32 timer_tick(void *);
extern void hero_death_done(void);
extern void moby_set_triggered(void *, s32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern void turret_wreck_smoke(void *, void *);
extern void turret_destroy(void *, void *);


/* Update for the mountable object: handles its wrecked state (5), then incoming hits. Returns 0
   once it has no health left or is in the wrecked state, otherwise 1. */
s32 turret_damage_update(struct Moby *moby, struct TurretVars *pvars) {
    TurretDamageVars *st = (TurretDamageVars *)pvars;
    struct Moby *linked_moby;
    struct MobyHit *hit;
    s32 anim_seq;
    s32 idx;
    f32 value;

    moby_colour_pulse_update(moby, &pvars->reaction);
    if (moby->state == 5) {
        moby->glow_color = 0;
        anim_seq = moby->cur_seq;
        if ((u32)(anim_seq - 1) < 2 || (u8)anim_seq == 5 || (u8)anim_seq == 4) {
            if (moby->anim_flags & 2) {
                moby_anim_blend(moby, 0, 0, 5);
            }
        }
        if (st->unk_D4 != 0) {
            idx = ((TurretDamageUpdateVars *)((struct Moby *)st->unk_D4)->pvar)->unk_50;
            if (idx == -1) {
                st->unk_D4 = 0;
            } else {
                linked_moby = moby_array + (idx << 8);
                if (linked_moby == 0 || linked_moby->state == 0xFE || linked_moby->state == 0xFD) {
                    st->unk_D4 = 0;
                } else {
                    damage_queue_add_unpushed(linked_moby, moby, 0x10001, &moby->position, 9999.0f);
                }
            }
        }
        if (st->unk_90 != 0) {
            if (st->unk_98 != 0) {
                if (timer_tick(&st->unk_98) != 0) {
                    hero_death_done();
                    moby_set_triggered(moby, 0);
                    st->unk_98 = 0;
                }
            }
        } else {
            st->unk_138 = st->unk_138 + 0.008726646f;
            value = st->unk_138;
            if (0.6981317f < st->unk_138) {
                st->unk_138 = 0.6981317f;
            }
            st->unk_1B8 = st->unk_138;
            joint_layer_drive(moby, &pvars->layer_F0, 2, 0.0432f, 0.43200004f);
            joint_layer_drive(moby, &pvars->layer_170, 3, 0.0432f, 0.43200004f);
        }
        moby->position.z = moby->position.z + (st->base_height - turret_retract_depth - moby->position.z) * 0.11f;
        turret_wreck_smoke(moby, pvars);
        return 0;
    }
    hit = damage_queue_get(moby, 1, 0);
    if (hit != 0) {
        if (timer_tick(pvars->unk_84) != 0) {
            if (moby->state == 3) {
                hit->damage = hit->damage * turret_gunner_damage_scale;
            }
            value = pvars->unk_30 - hit->damage;
            pvars->unk_30 = value;
            if (value < 0.0f) {
                pvars->unk_30 = 0.0f;
            }
            pvars->reaction.pulse.to[0] = 0xFF;
            moby_hit_flash_start_front(moby, &pvars->reaction);
            if (hero.vehicle_moby == moby) {
                hero.unk_21C = 0xF;
            }
            st->unk_84 = 0x1E;
        }
        moby->hit = 0xFF;
        if (pvars->unk_30 == 0.0f) {
            turret_destroy(moby, pvars);
            return 0;
        }
        return 1;
    }
    timer_tick(pvars->unk_84);
    return 1;
}
/* localdecomp:end func_L04_003D3228 */
