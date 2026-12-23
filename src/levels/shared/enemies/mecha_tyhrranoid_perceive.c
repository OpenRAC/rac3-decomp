#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/enemies/mecha_tyhrranoid_perceive.h"
#include "vu0.h"

/* localdecomp:start func_L01_003A33C0 */
struct MechaTyhrranoidVars;
struct MechaTyhrranoidChildClass;
typedef struct {
    u8 p0[0x24];
    struct MechaTyhrranoidChildClass * f24;
    u8 p28[0x70];
    s32 f98;
    u8 p9C[0xE];
    s16 hAA;
} MechaTyhrranoidChildMoby;
struct MechaTyhrranoidChildClass {
    u8 p0[0x10];
    s32 f10;
};
typedef struct {
    u8 p0[0x18];
    f32 f18;
    u8 p1C[0x4];
    u8 state;
    u8 b21;
    u8 p22[0xF];
    u8 b31;
    u8 p32[0x36];
    struct MechaTyhrranoidVars * f68;
    u8 p6C[0x3];
    u8 b6F;
    u8 p70[0xC];
    s16 h7C;
    u8 p7E[0x17];
    u8 sub_state;
    u8 p96[0x2];
    s32 f98;
    u8 p9C[0x16];
    s16 hB2;
    u8 pB4[0xC];
} MechaTyhrranoidMoby;
struct MechaTyhrranoidVars {
    u8 p0[0x30];
    f32 health;
    u8 p34[0xA];
    u8 b3E;
    u8 p3F[0x1F];
    u8 b5E;
    u8 b5F;
    u8 p60[0x1D0];
    s32 f230;
    s16 h234;
    u8 p236[0x9A];
    s32 f2D0;
    f32 f2D4;
    s32 f2D8;
    f32 f2DC;
    u8 p2E0[0x10];
    MechaTyhrranoidChildMoby * beam_a;
    MechaTyhrranoidChildMoby * beam_b;
    u8 p2F8[0xB8];
    s32 f3B0;
    u8 p3B4[0x4];
    u8 * f3B8;
    u8 p3BC[0x4];
    s32 f3C0;
    u8 p3C4[0x2C];
    MechaTyhrranoidChildMoby * f3F0[8];
    s32 f410;
    s32 f414;
    s32 hero_in_area;
    u8 p41C[0x8];
    s32 f424;
    u8 p428[0x4];
    s32 f42C;
    u8 p430[0x10];
};
typedef struct MechaTyhrranoidVars MechaTyhrranoidVars;
extern u8 *level_cuboids_l01;
__asm__(".extern D_L01_001E0100_003A33C0, 4");
extern s32 level_current;
extern s32 frame_counter;
extern u8 camera_transform[];
extern u8 zero_vector[8];
extern u8 hero_position[];
extern s32 mecha_tyhrranoid_init(MechaTyhrranoidMoby *);
extern void moby_update_bounds(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void refractor_set_incoming_beam(void *, s32, s32, void *, void *, s32);
extern void moby_remove(void *);
extern void moby_play_sound(s32, s32, void *);
extern void alert_group_e81e0(s32, s32);
extern void mecha_tyhrranoid_alert_group(void *);
extern void mecha_tyhrranoid_die(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, f32, f32, s32, s32, f32, s32, s32, s32);
extern s32 point_in_shape_group(void *, s32);

/* Perception and damage pass of the Mecha-Tyhrranoid: handles incoming hits and infection, joins
   the enemy roster, looks for a target every 8 frames and notes when the hero is inside its
   area. Returns 1 when it has died or been removed, so the caller should stop updating it, else
   0. */
s32 mecha_tyhrranoid_perceive(MechaTyhrranoidMoby *moby) {
    MechaTyhrranoidVars *pvars;
    s32 n;
    s32 m;
    s32 hit;
    u8 *cuboid;
    u8 *ratchet;

    pvars = moby->f68;
    if (moby->state == 0) {
        if (mecha_tyhrranoid_init(moby) != 0) return 1;
    }
    if (pvars->f3B0 != -1) {
        cuboid = level_cuboids_l01 + (pvars->f3B0 << 7);
        if (moby->f18 < *(f32 *)(cuboid + 0x38) && 4.0f < fabs_asm(moby->f18 - *(f32 *)(cuboid + 0x38))) pvars->f3B0 = -1;
    }
    if (0.0f < pvars->health) {
        for (n = 0; n < 8; n++) {
            if (pvars->f3F0[n] != 0) {
                pvars->f3F0[n]->f98 = pvars->f3F0[n]->f24->f10;
                moby_update_bounds(pvars->f3F0[n]);
            }
        }
    }
    if (pvars->f3C0 != 0 || pvars->f42C != 0) {
        if (level_current == 1) moby->h7C = 0;
    }
    if (pvars->f3B8 != 0) {
        if (pvars->f3B8[0x20] == 0xFE) pvars->f3B8 = 0;
        else if (pvars->f3B8[0x20] == 0xFD) pvars->f3B8 = 0;
    }
    if (moby->b31 != 0) {
        if (vec_distance_squared(camera_transform, (u8 *)moby + 0x10) < 4096.0f) {
            moby_ground_probe(moby);
            moby->b6F = 0x3C;
        }
    }
    if (pvars->b3E == 2) {
        mecha_tyhrranoid_die(moby);
        return 1;
    }
    hit = func_L01_00452FB0(moby, (u8 *)pvars + 0x160, 0, 0, 0);
    if (hit != 0) {
        if (hit >= 2) {
            if (pvars->beam_a != 0 && pvars->beam_a->hAA == 0x1939) {
                refractor_set_incoming_beam(pvars->beam_a, 0, 0, zero_vector, zero_vector, 0x2F2020FF);
                moby_remove(pvars->beam_a);
                pvars->beam_a = 0;
            }
            if (pvars->beam_b != 0 && pvars->beam_b->hAA == 0x1939) {
                refractor_set_incoming_beam(pvars->beam_b, 0, 0, zero_vector, zero_vector, 0x2F2020FF);
                moby_remove(pvars->beam_b);
                pvars->beam_b = 0;
            }
        }
        moby_play_sound(6, 0, moby);
        for (m = 0; m < 8; m++) {
            if (pvars->f3F0[m] != 0) {
                pvars->f3F0[m]->f98 = 0;
                moby_update_bounds(pvars->f3F0[m]);
            }
        }
        if (moby->b21 != 0xFF) alert_group_e81e0(moby->b21, 0);
        mecha_tyhrranoid_alert_group(moby);
    }
    if (pvars->b5E != 0) {
        mecha_tyhrranoid_die(moby);
        return 1;
    }
    enemy_infection_update(moby, (u8 *)pvars + 0x30, 0);
    if (!((*(unsigned long *)((u8 *)moby + 0x30) & 0x104100000000UL) == 0x4100000000UL && moby->f98 == 0) && 0.0f < pvars->health) {
        if (pvars->b5F != 0) {
            enemy_roster_add(moby, 5);
        } else if (level_current != 9 || moby->hB2 == 0xC8 || moby->sub_state == 2 || moby->sub_state == 4) {
            enemy_roster_add(moby, 3);
        }
    }
    if ((moby->hB2 + 8) % 8 == frame_counter % 8) {
        if (pvars->b5F != 0) {
            if (moby->sub_state == 0) {
                enemy_find_target(moby, pvars->f2D0, 0, 0, 0, pvars->f2D4, 10.0f, 0, 3, 1.0f, 0, 0, 0);
            } else {
                enemy_find_target(moby, pvars->f2D8, 0, 0, 0, pvars->f2DC, 10.0f, 0, 3, 1.0f, 0, 0, 0);
            }
        } else if (moby->sub_state == 0) {
            enemy_find_target(moby, pvars->f2D0, 0, 0, 0, pvars->f2D4, 10.0f, 0, 1, 1.0f, pvars->f424 != 0, 0, 0);
            if (pvars->h234 == 1) {
                enemy_find_target(moby, pvars->f2D0, 0, 0, 0, pvars->f2D4, 10.0f, 0, 1, 1.0f, pvars->f424 != 0, 0, 0);
            }
        } else {
            enemy_find_target(moby, pvars->f2D8, 0, 0, 0, pvars->f2DC, 10.0f, 0, 1, 1.0f, pvars->f424 != 0, 0, 0);
        }
    }
    if (pvars->f410 != -1 && pvars->f414 != -1) {
        if (pvars->h234 != 1 || level_current == 0x1D) {
            if (moby->sub_state == 0 || moby->sub_state == 3 || moby->sub_state == 1 || (level_current == 0x1D && moby->sub_state == 2)) {
                if (point_in_shape_group(hero_position, pvars->f410) != 0) {
                    pvars->hero_in_area = 1;
                    ratchet = hero_position - 0x80;
                    pvars->f230 = *(s32 *)(ratchet + 0x25C0);
                    *(vu0_v4 *)((u8 *)pvars + 0x220) = *(vu0_v4 *)(ratchet + 0xD0);
                } else {
                    pvars->hero_in_area = 0;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003A33C0 */
