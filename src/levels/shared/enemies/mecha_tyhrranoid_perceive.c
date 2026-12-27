#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/enemies/mecha_tyhrranoid_perceive.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/shared_enemies_records.h"
#include "structs/cuboid.h"

/* localdecomp:start func_L01_003A33C0 */
struct MechaTyhrranoidVars;
struct MechaTyhrranoidChildClass;
struct MechaTyhrranoidChildClass {
    u8 unk_00[0x10];
    s32 collision;
};
typedef struct {
    u8 unk_00[0x18];
    f32 unk_18;
    u8 unk_1C[0x4];
    u8 state;
    u8 group;
    u8 unk_22[0xF];
    u8 unk_31;
    u8 unk_32[0x36];
    struct MechaTyhrranoidVars * pvars;
    u8 unk_6C[0x3];
    u8 unk_6F;
    u8 unk_70[0xC];
    s16 unk_7C;
    u8 unk_7E[0x17];
    u8 sub_state;
    u8 unk_96[0x2];
    s32 unk_98;
    u8 unk_9C[0x16];
    s16 unk_B2;
    u8 unk_B4[0xC];
} MechaTyhrranoidMoby;
struct MechaTyhrranoidVars {
    u8 unk_00[0x30];
    f32 health;
    u8 unk_34[0xA];
    u8 unk_3E;
    u8 unk_3F[0x1F];
    u8 unk_5E;
    u8 unk_5F;
    u8 pad_60[0x1c0];
    vu0_v4 unk_220;
    s32 unk_230;
    s16 unk_234;
    u8 unk_236[0x9A];
    s32 unk_2D0;
    f32 unk_2D4;
    s32 unk_2D8;
    f32 unk_2DC;
    u8 unk_2E0[0x10];
    struct Moby * beam_a;
    struct Moby * beam_b;
    u8 unk_2F8[0xB8];
    s32 unk_3B0;
    u8 unk_3B4[0x4];
    u8 * unk_3B8;
    u8 unk_3BC[0x4];
    s32 unk_3C0;
    u8 unk_3C4[0x2C];
    struct Moby * unk_3F0[8];
    s32 unk_410;
    s32 unk_414;
    s32 hero_in_area;
    u8 unk_41C[0x8];
    s32 unk_424;
    u8 unk_428[0x4];
    s32 unk_42C;
    u8 unk_430[0x10];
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
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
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
    Cuboid *cuboid;
    struct MechaTyhrranoidPerceiveRatchet *ratchet;

    pvars = moby->pvars;
    if (moby->state == 0) {
        if (mecha_tyhrranoid_init(moby) != 0) return 1;
    }
    if (pvars->unk_3B0 != -1) {
        cuboid = level_cuboids_l01 + (pvars->unk_3B0 << 7);
        if (moby->unk_18 < cuboid->position.z && 4.0f < fabs_asm(moby->unk_18 - cuboid->position.z)) pvars->unk_3B0 = -1;
    }
    if (0.0f < pvars->health) {
        for (n = 0; n < 8; n++) {
            if (pvars->unk_3F0[n] != 0) {
                pvars->unk_3F0[n]->collision = ((struct MechaTyhrranoidChildClass *)pvars->unk_3F0[n]->pclass)->collision;
                moby_update_bounds(pvars->unk_3F0[n]);
            }
        }
    }
    if (pvars->unk_3C0 != 0 || pvars->unk_42C != 0) {
        if (level_current == 1) moby->unk_7C = 0;
    }
    if (pvars->unk_3B8 != 0) {
        if (pvars->unk_3B8[0x20] == 0xFE) pvars->unk_3B8 = 0;
        else if (pvars->unk_3B8[0x20] == 0xFD) pvars->unk_3B8 = 0;
    }
    if (moby->unk_31 != 0) {
        if (vec_distance_squared(camera_transform, (u8 *)moby + 0x10) < 4096.0f) {
            moby_ground_probe(moby);
            moby->unk_6F = 0x3C;
        }
    }
    if (pvars->unk_3E == 2) {
        mecha_tyhrranoid_die(moby);
        return 1;
    }
    hit = enemy_take_hit(moby, (u8 *)pvars + 0x160, 0, 0, 0);
    if (hit != 0) {
        if (hit >= 2) {
            if (pvars->beam_a != 0 && pvars->beam_a->oclass == 0x1939) {
                refractor_set_incoming_beam(pvars->beam_a, 0, 0, zero_vector, zero_vector, 0x2F2020FF);
                moby_remove(pvars->beam_a);
                pvars->beam_a = 0;
            }
            if (pvars->beam_b != 0 && pvars->beam_b->oclass == 0x1939) {
                refractor_set_incoming_beam(pvars->beam_b, 0, 0, zero_vector, zero_vector, 0x2F2020FF);
                moby_remove(pvars->beam_b);
                pvars->beam_b = 0;
            }
        }
        moby_play_sound(6, 0, moby);
        for (m = 0; m < 8; m++) {
            if (pvars->unk_3F0[m] != 0) {
                pvars->unk_3F0[m]->collision = 0;
                moby_update_bounds(pvars->unk_3F0[m]);
            }
        }
        if (moby->group != 0xFF) alert_group_e81e0(moby->group, 0);
        mecha_tyhrranoid_alert_group(moby);
    }
    if (pvars->unk_5E != 0) {
        mecha_tyhrranoid_die(moby);
        return 1;
    }
    enemy_infection_update(moby, (u8 *)pvars + 0x30, 0);
    if (!((*(unsigned long *)&moby->unk_22[14] & 0x104100000000UL) == 0x4100000000UL && moby->unk_98 == 0) && 0.0f < pvars->health) {
        if (pvars->unk_5F != 0) {
            enemy_roster_add(moby, 5);
        } else if (level_current != 9 || moby->unk_B2 == 0xC8 || moby->sub_state == 2 || moby->sub_state == 4) {
            enemy_roster_add(moby, 3);
        }
    }
    if ((moby->unk_B2 + 8) % 8 == frame_counter % 8) {
        if (pvars->unk_5F != 0) {
            if (moby->sub_state == 0) {
                enemy_find_target(moby, pvars->unk_2D0, 0, 0, 0, pvars->unk_2D4, 10.0f, 0, 3, 1.0f, 0, 0, 0);
            } else {
                enemy_find_target(moby, pvars->unk_2D8, 0, 0, 0, pvars->unk_2DC, 10.0f, 0, 3, 1.0f, 0, 0, 0);
            }
        } else if (moby->sub_state == 0) {
            enemy_find_target(moby, pvars->unk_2D0, 0, 0, 0, pvars->unk_2D4, 10.0f, 0, 1, 1.0f, pvars->unk_424 != 0, 0, 0);
            if (pvars->unk_234 == 1) {
                enemy_find_target(moby, pvars->unk_2D0, 0, 0, 0, pvars->unk_2D4, 10.0f, 0, 1, 1.0f, pvars->unk_424 != 0, 0, 0);
            }
        } else {
            enemy_find_target(moby, pvars->unk_2D8, 0, 0, 0, pvars->unk_2DC, 10.0f, 0, 1, 1.0f, pvars->unk_424 != 0, 0, 0);
        }
    }
    if (pvars->unk_410 != -1 && pvars->unk_414 != -1) {
        if (pvars->unk_234 != 1 || level_current == 0x1D) {
            if (moby->sub_state == 0 || moby->sub_state == 3 || moby->sub_state == 1 || (level_current == 0x1D && moby->sub_state == 2)) {
                if (point_in_shape_group(hero_position, pvars->unk_410) != 0) {
                    pvars->hero_in_area = 1;
                    ratchet = (struct MechaTyhrranoidPerceiveRatchet *)(hero_position - 0x80);
                    pvars->unk_230 = ratchet->unk_25C0;
                    pvars->unk_220 = ratchet->unk_D0;
                } else {
                    pvars->hero_in_area = 0;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003A33C0 */
