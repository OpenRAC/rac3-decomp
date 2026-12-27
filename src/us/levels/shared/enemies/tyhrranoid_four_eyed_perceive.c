#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/enemies_types.h"

/*
 * NTSC-U version of `tyhrranoid_four_eyed_perceive`. Constants changed from PAL to NTSC-U: 0.4 ->
 * 0.333333; 0.02 -> 0.0166667; 0.0432 -> 0.03; 0.432 -> 0.3.
 */
/* localdecomp:start func_L13_003AC018 */
#include "vu0.h"


extern u8 D_L13_001E21C0[];
extern f32 death_height_holostar_us;
extern s32 tyhrranoid_pack_puff_count_us;
extern f32 D_L13_001DE7C4_003AC018;
extern f32 tyhrranoid_pack_puff_speed_min_us;
extern f32 tyhrranoid_pack_puff_speed_max_us;
extern u8 D_L13_001DE790_003AC018[] __attribute__((section(".sdata")));
extern u8 tyhrranoid_pack_side_puff_spec_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L13_001DE790_003AC018, 8");
__asm__(".extern D_L13_001DE7A8, 8");
__asm__(".extern D_L13_001DE7C0, 4");
__asm__(".extern D_L13_001DE7C4_003AC018, 4");
__asm__(".extern D_L13_001DE7D0, 4");
__asm__(".extern D_L13_001DE7D4, 4");
__asm__(".extern D_L13_001DF230, 4");
__asm__(".extern D_L13_001D67C4_003AC018, 4");
__asm__(".extern D_001D545C, 4");
extern s32 level_current_us;
extern s32 D_L13_001D67C4_003AC018;

extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern s32 enemy_take_hit_us(void *, void *, s32, s32, s32);
extern void moby_l13_group_alert(u8 *);
extern void vec_set_length_us(void *, void *, f32);
extern void tyhrranoid_missile_spawn(void *, void *, void *);
extern void moby_remove_us(void *);
extern void moby_start_hit_reaction_us(void *, void *, void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void tyhrranoid_start_move_seq2_us(void *);
extern void tyhrranoid_die(u8 *);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern void moby_joint_matrix_us(void *, s32, void *);
extern void vec_jitter_us(void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern u8 *particle_spawn_type_56(void *, void *, void *, s32, s32);
extern s32 enemy_infection_update_us(void *, void *, s32);
extern void skill_point_award(s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void joint_layer_target_scale_by_flag_us(void *, void *, s32, f32, s32);


/* Runs the Tyhrranoid's common per-frame work: hits, losing the pack at low health, death, pack
   exhaust, infection, target search and joint layers. Returns 0 if it died this frame. */
s32 tyhrranoid_four_eyed_perceive_us(struct Moby *m) {
    TyhrranoidPerceiveVars *p = m->pvar;
    s32 hit;
    s32 anim;
    f32 speed;
    vu0_v4 pos;
    vu0_v4 dir;
    vu0_v4 mat[4];
    vu0_v4 off;

    if (m->in_view != 0 && vec_distance_squared(D_L13_001E21C0, &m->position) < 1024.0f) {
        moby_ground_probe(m);
        m->shadow_range = 30;
    }
    if (m->behavior == 1) {
        p->reaction.heavy_hit_share = 0.2f;
        p->reaction.light_hit_share = 0.75f;
        if (enemy_take_hit_us(m, &p->reaction.pulse.timer, 0, 0, 0) != 0) {
            p->unk_3E4 = 1;
            moby_l13_group_alert((u8 *)m);
        }
    } else {
        p->reaction.heavy_hit_share = 2.0f;
        p->reaction.light_hit_share = 2.0f;
        hit = 0;
        if (enemy_take_hit_us(m, &p->reaction.pulse.timer, 0, 0, 1) != 0) {
            hit = 1;
        }
        if (m->behavior == 0 && 0.0f < p->damage.health) {
            if (p->damage.health <= (f32)p->damage.max_health * p->unk_3C4) {
                if (p->unk_3E0 != 0) {
                    vec_set_length_us(&pos, &m->matrix[2], 0.333333343f);
                    dir = ((TyhrranoidPerceiveVarsUnk3E0 *)p->unk_3E0)->dir;
                    tyhrranoid_missile_spawn(m, &dir, &pos);
                    moby_remove_us(p->unk_3E0);
                    p->unk_3E0 = 0;
                }
                vec_set_length_us(&pos, &m->matrix[0], -1.0f);
                moby_start_hit_reaction_us(m, &p->reaction.pulse.timer, &pos, 3, -1);
                moby_set_state(m, 16, 1);
            }
        } else if (m->behavior == 2 && 0.0f < p->damage.health && hit != 0) {
            tyhrranoid_start_move_seq2_us(m);
            moby_set_state(m, 22, -1);
        }
    }
    if (p->damage.swallowed != 0) {
        tyhrranoid_die((u8 *)m);
        return 0;
    }
    if (m->position.z < death_height_holostar_us - 5.0f) {
        tyhrranoid_die((u8 *)m);
        return 0;
    }
    if (p->damage.life_state == 2) {
        tyhrranoid_die((u8 *)m);
        return 0;
    }
    if (p->unk_3E0 != 0) {
        moby_attach_to_joint(m, p->unk_3E0, 4, 0);
        moby_joint_matrix_us(p->unk_3E0, 0, mat);
        pos = mat[3];
        {
            s32 i;
            for (i = 0; i < tyhrranoid_pack_puff_count_us; i++) {
                vec_jitter_us(&pos, D_L13_001DE7C4_003AC018);
                vec_set_length_us(&dir, &mat[2], rand_range_us(tyhrranoid_pack_puff_speed_min_us, tyhrranoid_pack_puff_speed_max_us) * 0.0166666675f);
                particle_spawn_type_56(&pos, &dir, D_L13_001DE790_003AC018, rand_below_us(2), rand_below_us(3) - 1);
            }
        }
        vec_set_length_us(&off, &mat[0], 0.5f);
        vec_add_ab(&pos, &off, &mat[3]);
        {
            s32 i;
            for (i = 0; i < tyhrranoid_pack_puff_count_us; i++) {
                vec_jitter_us(&pos, D_L13_001DE7C4_003AC018);
                vec_set_length_us(&dir, &mat[2], rand_range_us(tyhrranoid_pack_puff_speed_min_us, tyhrranoid_pack_puff_speed_max_us) * 0.0166666675f);
                particle_spawn_type_56(&pos, &dir, tyhrranoid_pack_side_puff_spec_us, rand_below_us(2), rand_below_us(3) - 1);
            }
        }
        vec_set_length_us(&off, &mat[0], -0.5f);
        vec_add_ab(&pos, &off, &mat[3]);
        {
            s32 i;
            for (i = 0; i < tyhrranoid_pack_puff_count_us; i++) {
                vec_jitter_us(&pos, D_L13_001DE7C4_003AC018);
                vec_set_length_us(&dir, &mat[2], rand_range_us(tyhrranoid_pack_puff_speed_min_us, tyhrranoid_pack_puff_speed_max_us) * 0.0166666675f);
                particle_spawn_type_56(&pos, &dir, tyhrranoid_pack_side_puff_spec_us, rand_below_us(2), rand_below_us(3) - 1);
            }
        }
    }
    enemy_infection_update_us(m, &p->damage.health, 0);
    if (p->damage.infected != 0) {
        if (level_current_us == 22 && p->unk_3E8 == 0) {
            p->unk_3E8 = 1;
            if (++D_L13_001D67C4_003AC018 >= 15) {
                skill_point_award(23);
            }
        }
        enemy_roster_add(m, 5);
        anim = m->state >= 8 ? p->unk_378 : p->unk_370;
        speed = m->state >= 8 ? p->unk_37C : p->unk_374;
        enemy_find_target(m, anim, 0, 0, 0, 0, 3, 0, 0, 0, speed, 10.0f, 1.0f);
    } else {
        enemy_roster_add(m, 3);
        anim = m->state >= 8 ? p->unk_378 : p->unk_370;
        speed = m->state >= 8 ? p->unk_37C : p->unk_374;
        enemy_find_target(m, anim, 0, 0, 0, 0, 1, p->unk_3D0 != 0, 0, 0, speed, 10.0f, 1.0f);
    }
    m->bangles |= 0xE0;
    joint_layer_drive(m, p->unk_270, 0, 0.0299999993f, 0.300000012f);
    joint_layer_drive(m, p->unk_2F0, 1, 0.0299999993f, 0.300000012f);
    joint_layer_target_scale_by_flag_us(m, p->unk_3F0, 5, 2.5f, 1);
    joint_layer_target_scale_by_flag_us(m, p->unk_470, 6, 2.5f, 1);
    joint_layer_target_scale_by_flag_us(m, p->unk_4F0, 7, 2.5f, 1);
    joint_layer_target_scale_by_flag_us(m, p->unk_570, 8, 2.5f, 1);
    return 1;
}
/* localdecomp:end func_L13_003AC018 */
