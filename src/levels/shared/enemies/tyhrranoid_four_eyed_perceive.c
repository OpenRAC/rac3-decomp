#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/enemies_types.h"


/* localdecomp:start func_L13_003ADE00 */
#include "vu0.h"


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
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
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
s32 tyhrranoid_four_eyed_perceive(struct Moby *moby) {
    TyhrranoidPerceiveVars *pvars = moby->pvar;
    s32 was_hit;
    s32 zone;
    f32 radius;
    vu0_v4 pos;
    vu0_v4 vec;
    vu0_v4 pack_matrix[4];
    vu0_v4 offset;

    if (moby->in_view != 0 && vec_distance_squared(D_L13_001E2140, &moby->position) < 1024.0f) {
        moby_ground_probe(moby);
        moby->shadow_range = 30;
    }
    if (moby->behavior == 1) {
        pvars->reaction.heavy_hit_share = 0.2f;
        pvars->reaction.light_hit_share = 0.75f;
        if (enemy_take_hit(moby, &pvars->reaction.pulse.timer, 0, 0, 0) != 0) {
            pvars->unk_3E4 = 1;
            moby_l13_group_alert((u8 *)moby);
        }
    } else {
        pvars->reaction.heavy_hit_share = 2.0f;
        pvars->reaction.light_hit_share = 2.0f;
        was_hit = 0;
        if (enemy_take_hit(moby, &pvars->reaction.pulse.timer, 0, 0, 1) != 0) {
            was_hit = 1;
        }
        if (moby->behavior == 0 && 0.0f < pvars->damage.health) {
            if (pvars->damage.health <= (f32)pvars->damage.max_health * pvars->unk_3C4) {
                if (pvars->unk_3E0 != 0) {
                    vec_set_length(&pos, &moby->matrix[2], 0.40000004f);
                    vec = ((TyhrranoidPerceiveVarsUnk3E0 *)pvars->unk_3E0)->dir;
                    tyhrranoid_missile_spawn(moby, &vec, &pos);
                    moby_remove(pvars->unk_3E0);
                    pvars->unk_3E0 = 0;
                }
                vec_set_length(&pos, &moby->matrix[0], -1.0f);
                moby_start_hit_reaction(moby, &pvars->reaction.pulse.timer, &pos, 3, -1);
                moby_set_state(moby, 16, 1);
            }
        } else if (moby->behavior == 2 && 0.0f < pvars->damage.health && was_hit != 0) {
            tyhrranoid_start_move_seq2(moby);
            moby_set_state(moby, 22, -1);
        }
    }
    if (pvars->damage.swallowed != 0) {
        tyhrranoid_die((u8 *)moby);
        return 0;
    }
    if (moby->position.z < death_height_holostar - 5.0f) {
        tyhrranoid_die((u8 *)moby);
        return 0;
    }
    if (pvars->damage.life_state == 2) {
        tyhrranoid_die((u8 *)moby);
        return 0;
    }
    if (pvars->unk_3E0 != 0) {
        moby_attach_to_joint(moby, pvars->unk_3E0, 4, 0);
        moby_joint_matrix(pvars->unk_3E0, 0, pack_matrix);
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
    enemy_infection_update(moby, &pvars->damage.health, 0);
    if (pvars->damage.infected != 0) {
        if (level_current == 22 && pvars->unk_3E8 == 0) {
            pvars->unk_3E8 = 1;
            if (++tyhrranoid_infected_kill_count >= 15) {
                skill_point_award(23);
            }
        }
        enemy_roster_add(moby, 5);
        zone = moby->state >= 8 ? pvars->unk_378 : pvars->unk_370;
        radius = moby->state >= 8 ? pvars->unk_37C : pvars->unk_374;
        enemy_find_target(moby, zone, 0, 0, 0, 0, 3, 0, 0, 0, radius, 10.0f, 1.0f);
    } else {
        enemy_roster_add(moby, 3);
        zone = moby->state >= 8 ? pvars->unk_378 : pvars->unk_370;
        radius = moby->state >= 8 ? pvars->unk_37C : pvars->unk_374;
        enemy_find_target(moby, zone, 0, 0, 0, 0, 1, pvars->unk_3D0 != 0, 0, 0, radius, 10.0f, 1.0f);
    }
    moby->bangles |= 0xE0;
    joint_layer_drive(moby, pvars->unk_270, 0, 0.0432f, 0.43200004f);
    joint_layer_drive(moby, pvars->unk_2F0, 1, 0.0432f, 0.43200004f);
    joint_layer_target_scale_by_flag(moby, pvars->unk_3F0, 5, 2.5f, 1);
    joint_layer_target_scale_by_flag(moby, pvars->unk_470, 6, 2.5f, 1);
    joint_layer_target_scale_by_flag(moby, pvars->unk_4F0, 7, 2.5f, 1);
    joint_layer_target_scale_by_flag(moby, pvars->unk_570, 8, 2.5f, 1);
    return 1;
}
/* localdecomp:end func_L13_003ADE00 */
