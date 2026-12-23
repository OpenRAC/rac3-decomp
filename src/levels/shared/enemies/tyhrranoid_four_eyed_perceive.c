#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"

typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
} TakeoverClassVtable;

/* localdecomp:start func_L13_003ADE00 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003ADE00;

typedef struct TyhrranoidPerceiveVars {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[0x8];
    u8 b3E;
    u8 pad3F[0x1F];
    u8 b5E;
    u8 b5F;
    u8 pad60[0x68];
    f32 fC8;
    f32 fCC;
    u8 padD0[0x2A0];
    s32 w370;
    f32 f374;
    s32 w378;
    f32 f37C;
    u8 pad380[0x44];
    f32 f3C4;
    u8 pad3C8[0x8];
    s32 w3D0;
    u8 pad3D4[0xC];
    u8 *p3E0;
    s32 w3E4;
    s32 w3E8;
} TyhrranoidPerceiveVars;

typedef struct TyhrranoidPerceiveMoby {
    u8 pad0[0x10];
    V_003ADE00 pos;
    u8 b20;
    u8 pad21[0x10];
    u8 b31;
    u8 pad32[0x36];
    TyhrranoidPerceiveVars *pv;
    u8 pad6C[0x3];
    u8 b6F;
    u8 pad70[0xC];
    u16 h7C;
    u8 pad7E[0x17];
    u8 b95;
    u8 pad96[0x2A];
    V_003ADE00 vC0;
    u8 padD0[0x10];
    V_003ADE00 vE0;
} TyhrranoidPerceiveMoby;

extern u8 D_L13_001E2140[];
extern f32 death_height_holostar;
extern s32 tyhrranoid_pack_puff_count;
extern f32 tyhrranoid_pack_puff_jitter;
extern f32 tyhrranoid_pack_puff_speed_min;
extern f32 tyhrranoid_pack_puff_speed_max;
extern u8 tyhrranoid_pack_center_puff_spec[] __attribute__((section(".sdata")));
extern u8 tyhrranoid_pack_side_puff_spec[] __attribute__((section(".sdata")));
__asm__(".extern D_L13_001DE760, 8");
__asm__(".extern D_L13_001DE778, 8");
__asm__(".extern D_L13_001DE790, 4");
__asm__(".extern D_L13_001DE794, 4");
__asm__(".extern D_L13_001DE7A0, 4");
__asm__(".extern D_L13_001DE7A4, 4");
__asm__(".extern D_L13_001DF1B0, 4");
__asm__(".extern D_L13_001D67C4, 4");
__asm__(".extern D_001D545C, 4");
extern s32 level_current;
extern s32 tyhrranoid_infected_kill_count;

extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void moby_l13_group_alert(u8 *);
extern void vec_set_length(void *, void *, f32);
extern void tyhrranoid_missile_spawn(void *, void *, void *);
extern void moby_remove(void *);
extern void moby_start_hit_reaction(void *, void *, void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void tyhrranoid_start_move_seq2(void *);
extern void tyhrranoid_die(u8 *);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_jitter(void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_type_56(void *, void *, void *, s32, s32);
extern s32 enemy_infection_update(void *, void *, s32);
extern void skill_point_award(s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void joint_layer_target_scale_by_flag(void *, void *, s32, f32, s32);

/* Runs the Tyhrranoid's common per-frame work: hits, losing the pack at low health, death, pack
   exhaust, infection, target search and joint layers. Returns 0 if it died this frame. */
s32 tyhrranoid_four_eyed_perceive(TyhrranoidPerceiveMoby *moby) {
    TyhrranoidPerceiveVars *pvars = moby->pv;
    s32 was_hit;
    s32 zone;
    f32 radius;
    V_003ADE00 pos;
    V_003ADE00 vec;
    V_003ADE00 pack_matrix[4];
    V_003ADE00 offset;

    if (moby->b31 != 0 && vec_distance_squared(D_L13_001E2140, &moby->pos) < 1024.0f) {
        moby_ground_probe(moby);
        moby->b6F = 30;
    }
    if (moby->b95 == 1) {
        pvars->fCC = 0.2f;
        pvars->fC8 = 0.75f;
        if (func_L01_00452FB0(moby, (u8 *)pvars + 0x70, 0, 0, 0) != 0) {
            pvars->w3E4 = 1;
            moby_l13_group_alert((u8 *)moby);
        }
    } else {
        pvars->fCC = 2.0f;
        pvars->fC8 = 2.0f;
        was_hit = 0;
        if (func_L01_00452FB0(moby, (u8 *)pvars + 0x70, 0, 0, 1) != 0) {
            was_hit = 1;
        }
        if (moby->b95 == 0 && 0.0f < pvars->f30) {
            if (pvars->f30 <= (f32)pvars->h34 * pvars->f3C4) {
                if (pvars->p3E0 != 0) {
                    vec_set_length(&pos, &moby->vE0, 0.40000004f);
                    vec = *(V_003ADE00 *)(pvars->p3E0 + 0x10);
                    tyhrranoid_missile_spawn(moby, &vec, &pos);
                    moby_remove(pvars->p3E0);
                    pvars->p3E0 = 0;
                }
                vec_set_length(&pos, &moby->vC0, -1.0f);
                moby_start_hit_reaction(moby, (u8 *)pvars + 0x70, &pos, 3, -1);
                moby_set_state(moby, 16, 1);
            }
        } else if (moby->b95 == 2 && 0.0f < pvars->f30 && was_hit != 0) {
            tyhrranoid_start_move_seq2(moby);
            moby_set_state(moby, 22, -1);
        }
    }
    if (pvars->b5E != 0) {
        tyhrranoid_die((u8 *)moby);
        return 0;
    }
    if (moby->pos.z < death_height_holostar - 5.0f) {
        tyhrranoid_die((u8 *)moby);
        return 0;
    }
    if (pvars->b3E == 2) {
        tyhrranoid_die((u8 *)moby);
        return 0;
    }
    if (pvars->p3E0 != 0) {
        moby_attach_to_joint(moby, pvars->p3E0, 4, 0);
        moby_joint_matrix(pvars->p3E0, 0, pack_matrix);
        pos = pack_matrix[3];
        {
            s32 i;
            for (i = 0; i < tyhrranoid_pack_puff_count; i++) {
                vec_jitter(&pos, tyhrranoid_pack_puff_jitter);
                vec_set_length(&vec, &pack_matrix[2], rand_range(tyhrranoid_pack_puff_speed_min, tyhrranoid_pack_puff_speed_max) * 0.020000001f);
                particle_spawn_type_56(&pos, &vec, tyhrranoid_pack_center_puff_spec, rand_below(2), rand_below(3) - 1);
            }
        }
        vec_set_length(&offset, &pack_matrix[0], 0.5f);
        vec_add_ab(&pos, &offset, &pack_matrix[3]);
        {
            s32 i;
            for (i = 0; i < tyhrranoid_pack_puff_count; i++) {
                vec_jitter(&pos, tyhrranoid_pack_puff_jitter);
                vec_set_length(&vec, &pack_matrix[2], rand_range(tyhrranoid_pack_puff_speed_min, tyhrranoid_pack_puff_speed_max) * 0.020000001f);
                particle_spawn_type_56(&pos, &vec, tyhrranoid_pack_side_puff_spec, rand_below(2), rand_below(3) - 1);
            }
        }
        vec_set_length(&offset, &pack_matrix[0], -0.5f);
        vec_add_ab(&pos, &offset, &pack_matrix[3]);
        {
            s32 i;
            for (i = 0; i < tyhrranoid_pack_puff_count; i++) {
                vec_jitter(&pos, tyhrranoid_pack_puff_jitter);
                vec_set_length(&vec, &pack_matrix[2], rand_range(tyhrranoid_pack_puff_speed_min, tyhrranoid_pack_puff_speed_max) * 0.020000001f);
                particle_spawn_type_56(&pos, &vec, tyhrranoid_pack_side_puff_spec, rand_below(2), rand_below(3) - 1);
            }
        }
    }
    enemy_infection_update(moby, (u8 *)pvars + 0x30, 0);
    if (pvars->b5F != 0) {
        if (level_current == 22 && pvars->w3E8 == 0) {
            pvars->w3E8 = 1;
            if (++tyhrranoid_infected_kill_count >= 15) {
                skill_point_award(23);
            }
        }
        enemy_roster_add(moby, 5);
        zone = moby->b20 >= 8 ? pvars->w378 : pvars->w370;
        radius = moby->b20 >= 8 ? pvars->f37C : pvars->f374;
        enemy_find_target(moby, zone, 0, 0, 0, 0, 3, 0, 0, 0, radius, 10.0f, 1.0f);
    } else {
        enemy_roster_add(moby, 3);
        zone = moby->b20 >= 8 ? pvars->w378 : pvars->w370;
        radius = moby->b20 >= 8 ? pvars->f37C : pvars->f374;
        enemy_find_target(moby, zone, 0, 0, 0, 0, 1, pvars->w3D0 != 0, 0, 0, radius, 10.0f, 1.0f);
    }
    moby->h7C |= 0xE0;
    joint_layer_drive(moby, (u8 *)pvars + 0x270, 0, 0.0432f, 0.43200004f);
    joint_layer_drive(moby, (u8 *)pvars + 0x2F0, 1, 0.0432f, 0.43200004f);
    joint_layer_target_scale_by_flag(moby, (u8 *)pvars + 0x3F0, 5, 2.5f, 1);
    joint_layer_target_scale_by_flag(moby, (u8 *)pvars + 0x470, 6, 2.5f, 1);
    joint_layer_target_scale_by_flag(moby, (u8 *)pvars + 0x4F0, 7, 2.5f, 1);
    joint_layer_target_scale_by_flag(moby, (u8 *)pvars + 0x570, 8, 2.5f, 1);
    return 1;
}
/* localdecomp:end func_L13_003ADE00 */
