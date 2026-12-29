#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_ui_records.h"
#include "common.h"
#include "version.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/ui_types.h"
#include "structs/globals_network.h"
#include "structs/particle.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_00376B88 */
#include "vu0.h"
#include "structs/weapon.h"
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern u8 D_L01_001E2A40_00376B88[];
extern u8 sound_slots_base_us[];
extern struct Hero hero_us;
extern struct CollResult coll_result_us;
extern u8 light_slots_us[];
extern u8 game_camera_us[];
extern u8 hero_position_us[];
extern u8 item_xp_us[];
extern u8 *particle_type_textures_us[];
extern s32 level_custom_gravity_us;
extern s32 hero_max_health_us[4];
extern s32 ball_touched_mobys_us[];


/* Updates a Holo Shield in the world. State 0 flies until it hits something, 1 takes one of the
   four shield slots, 2 unfolds the wall, 3 stands, 4 reacts to a hit (using up durability and
   giving XP to the glove), and 5 folds away. The glove's level adds sparks, bolts and pulses. It
   ends by queuing the model's bounds update. */
void holo_shield_update_us(struct Moby *obj) {
    extern void blob_shadow_add(f32);
    extern void vec_set_length_us(f32, void *, void *);
    extern f32 vec_distance_squared(void *, void *);
    extern s32 hero_ground_carry_check(void);
    extern void carry_pose_unless_flag(void *, void *, void *, void *);
    extern void mat3_from_euler_vu0_us(void *, void *);
    extern void projectile_curve_update(void *, void *, s32);
    extern void projectile_gravity(void *, void *, f32);
    extern void light_remove(s32);
    extern void sound_stop_us(s32);
    extern s32 func_L01_0037B650_00376B88(s32);
    extern s32 coll_line_us(void *, void *, s32, void *, s32);
    extern s32 ball_damage_us(void *, s32, void *, void *, f32);
    extern void moby_set_state(void *, s32, s32);
    extern void gravity_up(void *, void *);
    extern void vec_scale_us(void *, void *, f32);
    extern void vec3_cross_us(void *, void *, void *);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
    extern s32 sphere_frustum_classify_us(void *, f32);
    extern void draw_callback_add(void *, void *);
    extern void holo_unfold_sparks_us(void *, void *, void *);
    extern s32 func_L01_0037B618_00376B88(void);
    extern void func_L01_0037B5E0_00376B88(s32);
    extern s32 moby_play_sound_us(s32, s32, void *);
    extern s32 sound_slot_active_for_moby(void *, s32);
    extern f32 fast_atan2_us(f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern s32 rand_int_us(s32, s32);
    extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern s32 rand_below_us(s32);
    extern f32 rand_range_us(f32, f32);
    extern void vec3_lerp_us(void *, void *, void *, f32);
    extern void moby_point_position_us(void *, s32, void *);
    extern void lightning_bolt_spawn_us(void *, s32, void *, void *, s32);
    extern void holo_pulse_spawn(void *, void *, void *, f32);
    extern void target_claim(void *, void *, s32);
    extern s32 target_claimed_free(void *, void *);
    extern f32 *moby_damage_record_us(void *);
    extern s32 timer_tick_us(void *);
    extern void target_claims_release(void *);
    extern void projectile_curve_release(void *);
    extern void moby_remove_us(void *);
    extern void ReleaseDeadOrExpiredSlots(void *);
    extern void moby_set_colour(void *, s32, s32, s32);
    extern u32 colour_lerp_us(u32, u32, f32);
    extern void moby_update_bounds_us(void *);
    extern void holo_shield_flight_draw(void);
    extern void holo_wall_draw_v3(void);
    extern void holo_wall_draw_v1(void);
    extern void holo_hit_draw_v1(void);
    extern void holo_hit_draw_v3(void);
    extern void holo_fold_draw_v3(void);
    extern void holo_fold_draw_v1(void);
    extern void holo_links_update_us(void *);
    extern void holo_drain_update_us(void);
    s32 wt;
    Vec4f old_pos, p10, p20, p30, p40, hit[3];
    struct Moby *o;
    struct DamageRecord *hp;
    struct HoloVars *v;
    u8 *hero;
    struct Moby *ht1;
    struct Moby *ht2;
    struct Hero *h0;
    struct Hero *h2;
    struct GameCameraMp *e2;
    struct Hero *h3;
    struct GameCameraMp *e3;
    struct ItemXpRecord *pd;
    struct Moby *tgt;
    u8 *cls;
    struct Particle *prt;
    f32 x, y, z, a, rr, rr2;
    s32 n, i, j, k, idx, life, rint, r1, r2, count, skip_8598;
    s32 col;
    struct Hero *hl;
    struct Hero *hx;
    u8 *pp, *pq;
    s32 idx_c4, idx_d;
    u32 col_c3;
    u32 col_c4;
    struct HoloShieldNearby *o_b11;
    s32 i_b1;
    struct DamageRecord *hp_b29;
    s32 count_b18;
    s32 r1_b15;
    s32 n_b9;
    s32 i_b2;
    s32 r2_c3;
    s32 life_c3;
    s32 rint_c3;
    s32 life_c3a;
    s32 life_c2;
    s32 j_c3;
    s32 i_c3;
    s32 n_c3a, n_c4a;
    s32 r1_c3, k_c3;
    f32 rr_c3, rr2_c3;
    KOREA_ONLY(f32 speed;)
    s32 i_c2;
    s32 n_c5;
    struct Particle *prt_c2;

    v = obj->pvar;
    idx = item_weapon_rows_us[0x67];
    wt = weapon_table_l01_us[idx].level;
    blob_shadow_add(0.7f);
    if (hero_ground_carry_check() != 0) {
        carry_pose_unless_flag(&obj->position, &obj->position, &obj->rotation, &obj->rotation);
        mat3_from_euler_vu0_us(&obj->matrix[0], &obj->rotation);
        vec_set_length_us(v->unk_18, &obj->matrix[1], &obj->matrix[1]);
        vec_set_length_us(v->unk_1C, &obj->matrix[2], &obj->matrix[2]);
    }
    switch (obj->state) {
    case 0:
        *(vu0_q *)&old_pos = *(vu0_q *)&obj->position;
        projectile_curve_update(v->unk_60, v, 0);
        projectile_gravity(&obj->position, v, 0.00305555575f);
        vec_add_ab(&obj->position, v, &obj->position);
        if (obj->position.x < 2.0f || obj->position.x > 1021.0f || obj->position.y < 2.0f || obj->position.y > 1021.0f || obj->position.z < 2.0f || obj->position.z > 1021.0f) {
            s32 ci;
            struct HoloShieldRecord *co;
            if (v->slot != -1) light_remove(v->slot);
            ci = v->unk_5C;
            v->slot = -1;
            if (ci != -1) {
                co = (sound_slots_base_us + ci * 0x80);
                if (co->unk_DC == obj && co->unk_D0 != 0) sound_stop_us(ci);
            }
            v->unk_5C = -1;
            func_L01_0037B650_00376B88(obj);
            if (wt >= 4) target_claims_release(obj);
            projectile_curve_release(v->unk_60);
            moby_remove_us(obj);
            return;
        }
        v->n_c = v->n_c + 1;
        h0 = &hero_us;
        ht1 = h0->body_moby;
        ht1->collision = 0;
        i = coll_line_us(&old_pos, &obj->position, 0x10, v->unk_58, 0);
        ht2 = h0->body_moby;
        ht2->collision = ht2->pclass->collision;
        if (i != 0) {
            tgt = coll_result_us.moby;
            if (tgt != 0) {
                cls = tgt->pclass;
                if (cls == 0 || cls[0x46] != 5) {
                    v->position = tgt->position;
                    v->moby = coll_result_us.moby;
                }
            }
            *(vu0_q *)&obj->position = *(vu0_q *)&old_pos;
            *(vu0_q *)&v->unk_70 = *(vu0_q *)&old_pos;
            gravity_up(&obj->position, &p10);
            vec_scale_us(&p10, &p10, -0.25f);
            vec_add_ab(&v->unk_70, &v->unk_70, &p10);
            v->n_c = 0;
            moby_set_state(obj, 1, -1);
            if (level_custom_gravity_us != 0) {
                gravity_up(&obj->position, &p20);
                vec_sub_ab(&p30, D_L01_001E2A40_00376B88, &obj->position);
                vec_set_length_us(1.0f, &p30, &p30);
                vec3_cross_us(&p30, &p30, &p20);
                vec3_cross_us(&p40, &p30, &p20);
                *(vu0_q *)&obj->matrix[0] = *(vu0_q *)&p40;
                *(vu0_q *)&obj->matrix[1] = *(vu0_q *)&p30;
                *(vu0_q *)&obj->matrix[2] = *(vu0_q *)&p20;
            }
            vec_set_length_us(v->unk_18, &obj->matrix[1], &obj->matrix[1]);
            vec_set_length_us(v->unk_1C, &obj->matrix[2], &obj->matrix[2]);
            *(vu0_q *)&p20 = *(vu0_q *)&v->velocity;
            vec_scale_us(&p20, &p20, 3.0f);
            p20.w = 5627.9248f;
            damage_info_fill(&hit[0], obj, 0x10000, 5.0f, &p20);
            ((u8 *)&hit[0])[0x18] = 0;
            ((u8 *)&hit[0])[0x19] = 1;
            ((HoloShieldUpdateHit *)(&hit[0]))->oclass = obj->oclass;
            ball_damage_us((&coll_result_us.pos), 0, obj, &hit[0], 1.0f);
        }
        if (v->slot == -1) {
            v->slot = light_add_floats(&obj->position, 5.0f, 0.0f, 0.125f, 0.25f, 0.5f);
        } else {
            struct HoloShieldRecord *lo = light_slots_us + v->slot * 32;
            lo->position = obj->position;
            lo->position.w = 5.0f;
            lo->unk_00 = 0.125f;
            lo->unk_04 = 0.25f;
            lo->unk_08 = 0.5f;
            lo->unk_0C = 0;
        }
        *(vu0_q *)&p10 = *(vu0_q *)&obj->position;
        p10.w = 4.0f;
        if (sphere_frustum_classify_us(&p10, 80.0f) < 0) goto tail;
        draw_callback_add(holo_shield_flight_draw, obj);
        *(vu0_q *)&p20 = *(vu0_q *)&obj->position;
        holo_unfold_sparks_us(obj, &p20, &old_pos);
        goto tail;
    case 1:
        if (func_L01_0037B618_00376B88() == 0) func_L01_0037B5E0_00376B88((s32)obj);
        v->unk_44 = 0;
        v->unk_48 = 0;
        v->unk_4C = 0;
        v->unk_34 = 0;
        v->unk_38 = 0;
        v->unk_3C = 0;
        v->unk_40 = 0;
        moby_play_sound_us(2, 0, obj);
        moby_set_state(obj, 2, -1);
        goto tail;
    case 2:
        h2 = &hero_us;
        e2 = game_camera_us;
        for (i_c2 = 0; i_c2 < 4; i_c2++) {
            a = fast_atan2_us(h2->pos.x - e2->x,
                              h2->pos.y - e2->y);
            rand_range_signed_us(1.0f, 2.0f);
            p10.x = obj->position.x + rand_range_signed_us(0.0f, 0.15f);
            p10.y = obj->position.y + rand_range_signed_us(0.0f, 0.15f);
            p10.z = obj->position.z;
            a = angle_add_us(a, rand_range_signed_us(0.0f, -DEG_TO_RAD(360.0f)));
            p20.x = fast_cos_us(a) * 0.0500000045f;
            p20.y = fast_sin_us(a) * 0.0500000045f;
            p20.z = 0.0f;
            life_c2 = rand_int_us(10, 30);
            /* BUG: the limits are the wrong way round, so this is always -2, here and below. */
            rint = rand_int_us(-2, -4);
            prt_c2 = particle_spawn_sprite_us(&p10, &p20, life_c2, 0x804020, rint, 0x7F, 0, 210000.0f, 84000.0f, 0.00166666671f, 0);
            if (prt_c2 != 0) {
                prt_c2->texture = *particle_type_textures_us[23];
                prt_c2->blend = rand_below_us(8) != 0 ? 0x48 : 0x44;
            }
        }
        if (obj->position.x < 2.0f || obj->position.x > 1021.0f || obj->position.y < 2.0f || obj->position.y > 1021.0f || obj->position.z < 2.0f || obj->position.z > 1021.0f) {
            s32 ci;
            struct HoloShieldRecord *co;
            if (v->slot != -1) light_remove(v->slot);
            ci = v->unk_5C;
            v->slot = -1;
            if (ci != -1) {
                co = (struct HoloShieldRecord *)(sound_slots_base_us + ci * 0x80);
                if (co->unk_DC == obj && co->unk_D0 != 0) sound_stop_us(ci);
            }
            v->unk_5C = -1;
            func_L01_0037B650_00376B88((s32)obj);
            projectile_curve_release(v->unk_60);
            moby_remove_us(obj);
            return;
        }
        if (v->slot == -1) {
            v->slot = light_add_floats(&obj->position, 5.0f, 0.0f, 0.125f, 0.25f, 0.5f);
        } else {
            struct HoloShieldRecord *lo = light_slots_us + v->slot * 32;
            lo->position = obj->position;
            lo->position.w = 5.0f;
            lo->unk_00 = 0.125f;
            lo->unk_04 = 0.25f;
            lo->unk_08 = 0.5f;
            lo->unk_0C = 0;
        }
        if (v->unk_18 >= 2.0f && v->unk_1C >= 1.2f) {
            moby_set_state(obj, 3, -1);
        } else {
            if (v->unk_1C < 1.2f) {
                v->unk_18 = v->unk_18 + 0.06f;
                v->unk_1C = v->unk_1C + 0.04f;
            } else {
                v->unk_18 = v->unk_18 + 0.06f;
            }
            vec_set_length_us(v->unk_18, &obj->matrix[1], &obj->matrix[1]);
            vec_set_length_us(v->unk_1C, &obj->matrix[2], &obj->matrix[2]);
            gravity_up(&obj->position, &p10);
            vec_scale_us(&p10, &p10, 0.032f);
            vec_add_ab(&obj->position, &obj->position, &p10);
        }
        *(vu0_q *)&p10 = *(vu0_q *)&obj->position;
        p10.w = 4.0f;
        if (sphere_frustum_classify_us(&p10, 80.0f) < 0) goto tail;
        if (wt >= 2) draw_callback_add(holo_wall_draw_v3, obj);
        else draw_callback_add(holo_wall_draw_v1, obj);
        *(vu0_q *)&p20 = *(vu0_q *)&obj->position;
        holo_unfold_sparks_us(obj, &p20, &old_pos);
        goto tail;
    case 3:
        n_c3a = v->n_c + 1;
        v->n_c = n_c3a;
        if (n_c3a >= 901 || v->unk_26 == 0 || vec_distance_squared(&obj->position, hero_position_us) > 1225.0f) {
            v->n_c = 0;
            moby_set_state(obj, 5, -1);
        }
        if (sound_slot_active_for_moby(obj, v->unk_5C) == 0) v->unk_5C = moby_play_sound_us(0, 4, obj);
        *(vu0_q *)&p10 = *(vu0_q *)&obj->position;
        p10.w = 4.0f;
        if (sphere_frustum_classify_us(&p10, 80.0f) < 0) goto tail;
        h3 = (struct Hero *)&hero_us;
        e3 = game_camera_us;
        for (i_c3 = 0; i_c3 < 2; i_c3++) {
            a = fast_atan2_us(h3->pos.x - e3->x,
                              h3->pos.y - e3->y);
            rand_range_signed_us(1.0f, 2.0f);
            p20.x = v->unk_70.x + rand_range_signed_us(0.0f, 0.15f);
            p20.y = v->unk_70.y + rand_range_signed_us(0.0f, 0.15f);
            p20.z = v->unk_70.z;
            a = angle_add_us(a, rand_range_signed_us(0.0f, -DEG_TO_RAD(360.0f)));
#ifdef VERSION_KR
            speed = 5.0f;
            rr = fast_cos_us(a) * NTSC_FRAME_TIME;
            p30.x = rr * speed;
            rr = fast_sin_us(a) * NTSC_FRAME_TIME;
            p30.y = rr * speed;
#else
            p30.x = fast_cos_us(a) * 0.0833333358f;
            p30.y = fast_sin_us(a) * 0.0833333358f;
#endif
            p30.z = 0.0f;
            life_c3a = rand_int_us(10, 30);
            rint_c3 = rand_int_us(-2, -4);
            prt = particle_spawn_sprite_us(&p20, &p30, life_c3a, 0x804020, rint_c3, 0x5F, 0, 210000.0f, 84000.0f, 0.0f, 0);
            if (prt != 0) prt->texture = *particle_type_textures_us[23];
        }
        if (wt > 0) {
            n = (s16)v->unk_24;
            if (n >= 5) n = 4;
            col_c3 = 0x204080;
            if (wt == 1) {
                col_c3 = 0x804020;
                n = 1;
            }
            for (j_c3 = 0; j_c3 < n; j_c3++) {
                r1_c3 = (s32)rand_range_signed_us(2.0f, 5.0f);
                r2_c3 = rand_int_us(1, 12);
                k_c3 = r2_c3 + 1;
                if (r2_c3 == 12) k_c3 = 1;
                moby_point_position_us(obj, r2_c3, &p40);
                moby_point_position_us(obj, k_c3, &hit[0]);
                rr_c3 = rand_range_us(0.0f, 1.0f);
                vec3_lerp_us(&p20, &p40, &hit[0], rr_c3);
                vec_sub_ab(&p30, &obj->position, &p20);
                rr_c3 = rand_range_us(1.5f, 2.0f);
                vec_set_length_us(rr_c3 * NTSC_FRAME_TIME, &p30, &p30);
                life_c3 = rand_int_us(20, 25);
                rr2_c3 = rand_range_us(0.04f, 0.06f);
                particle_spawn_sprite_us(&p20, &p30, life_c3, col_c3, r1_c3, 0, 0x7F, 23100.0f, rr2_c3 * 210000.0f, 0.0f, 6);
            }
        }
        if (wt >= 2) draw_callback_add(holo_wall_draw_v3, obj);
        else draw_callback_add(holo_wall_draw_v1, obj);
        if (wt >= 4) ReleaseDeadOrExpiredSlots(obj);
        goto tail;
    case 4:
        n_c4a = v->n_c + 1;
        v->n_c = n_c4a;
        if (n_c4a >= 901) {
            v->n_c = 0;
            moby_set_state(obj, 5, -1);
        }
        if (v->timer == 30) {
            idx_c4 = item_weapon_rows_us[0x67];
            pp = (u8 *)weapon_table_l01_us;
            r1_b15 = pp[idx_c4 * 0xF0 + 1] + 0x67;
            pd = item_xp_us;
            pd->unk_19C = pd->unk_19C +
                (((HoloShieldUpdateDataEntry *)pp)[r1_b15].unk_68 << 5) / 150;
            v->unk_24 = v->unk_24 + 1;
            n_b9 = (u16)v->unk_26 - v->unk_54;
            v->unk_26 = n_b9;
            if ((s32)(n_b9 << 16) < 0) v->unk_26 = 0;
            moby_play_sound_us(1, 0, obj);
        }
        if (wt >= 4 && v->timer % 10 == 0) {
            o_b11 = (struct HoloShieldNearby *)&hero_us;
            count_b18 = ball_damage_us(&obj->position, 1, o_b11->body_moby, 0, 16.0f);
            hl = (struct Hero *)&hero_us;
            for (i_b1 = 0; i_b1 < count_b18; i_b1++) {
                o_b11 = (struct HoloShieldNearby *)ball_touched_mobys_us[i_b1];
                hp_b29 = moby_damage_record_us(o_b11);
                if (o_b11 == (u8 *)hl->body_moby) continue;
                if (o_b11 == 0) continue;
                if (o_b11->unk_20 == 0xFE) continue;
                if (o_b11->unk_20 == 0xFD) continue;
                cls = o_b11->cls;
                if (cls == 0) continue;
                if (cls[0x46] != 5) continue;
                if (!(o_b11->unk_34 & 0x1000)) continue;
                if (target_claimed_free(obj, o_b11) == 0) continue;
                if (hp_b29 == 0) continue;
                if (0.0f < hp_b29->health) {
                    if (o_b11->unk_34 & 2) continue;
                    gravity_up(&obj->position, &p10);
                    vec_set_length_us(hp_b29->aim_height, &p10, &p10);
                    vec_add_ab(&p10, &o_b11->unk_10, &p10);
                    vec_sub_ab(&p20, &p10, &obj->position);
                    vec_set_length_us(1.25f, &p20, &p20);
                    target_claim(obj, o_b11, 0x23);
                    pq = (u8 *)weapon_table_l01_us;
                    idx_d = item_weapon_rows_us[0x67];
                    *(vu0_q *)&p30 = *(vu0_q *)&obj->position;
                    holo_pulse_spawn(obj, &p30, &p20,
                        0.25f * ((HoloShieldUpdateDataEntry2 *)pq)[idx_d].unk_6C);
                    break;
                }
            }
        } else if ((u32)(wt - 2) < 2 && v->timer == 15) {
            hx = (struct Hero *)&hero_us;
            count = ball_damage_us(&obj->position, 1, (void *)hx->body_moby, 0, 7.5f);
            for (i_b2 = 0; i_b2 < count; i_b2++) {
                o = (struct Moby *)ball_touched_mobys_us[i_b2];
                hp = moby_damage_record_us(o);
                hl = (struct Hero *)&hero_us;
                if (o == (u8 *)hl->body_moby) continue;
                if (o == 0) continue;
                if (o->state == 0xFE) continue;
                if (o->state == 0xFD) continue;
                cls = o->pclass;
                if (cls == 0) continue;
                if (cls[0x46] != 5) continue;
                if (!(o->mode_flags & 0x1000)) continue;
                if (hp == 0) continue;
                if (0.0f < hp->health) {
                    if (o->mode_flags & 2) continue;
                    gravity_up(&obj->position, &p10);
                    vec_set_length_us(hp->aim_height, &p10, &p10);
                    vec_add_ab(&p10, &o->position, &p10);
                    vec_sub_ab(&p20, &p10, &obj->position);
                    vec_set_length_us(1.0f, &p20, &p20);
                    lightning_bolt_spawn_us(o, 0x804020, &p10, obj, 0);
                    v->unk_24 = 0;
                    break;
                }
            }
        }
        if (timer_tick_us(&v->timer) != 0) {
            moby_play_sound_us(2, 0, obj);
            moby_set_state(obj, 2, -1);
            v->unk_40 = 0;
            v->timer = 30;
        }
        *(vu0_q *)&p10 = *(vu0_q *)&obj->position;
        p10.w = 4.0f;
        if (sphere_frustum_classify_us(&p10, 80.0f) < 0) goto tail;
        if (wt > 0) {
            n = (s16)v->unk_24;
            if (n >= 5) n = 4;
            col_c4 = 0x204080;
            if (wt == 1) {
                col_c4 = 0x804020;
                n = 1;
            }
            for (j = 0; j < n; j++) {
                r1 = (s32)rand_range_signed_us(2.0f, 5.0f);
                r2 = rand_int_us(1, 12);
                k = r2 + 1;
                if (r2 == 12) k = 1;
                moby_point_position_us(obj, r2, &p40);
                moby_point_position_us(obj, k, &hit[0]);
                rr = rand_range_us(0.0f, 1.0f);
                vec3_lerp_us(&p20, &p40, &hit[0], rr);
                vec_sub_ab(&p30, &obj->position, &p20);
                rr = rand_range_us(1.5f, 2.0f);
                vec_set_length_us(rr * NTSC_FRAME_TIME, &p30, &p30);
                life = rand_int_us(20, 25);
                rr2 = rand_range_us(0.04f, 0.06f);
                particle_spawn_sprite_us(&p20, &p30, life, col_c4, r1, 0, 0x7F, 23100.0f, rr2 * 210000.0f, 0.0f, 6);
            }
        }
        if (wt >= 2) draw_callback_add(holo_hit_draw_v3, obj);
        else draw_callback_add(holo_hit_draw_v1, obj);
        goto tail;
    case 5:
        n_c5 = v->n_c + 1;
        v->n_c = n_c5;
        if (n_c5 >= 21) {
            s32 ci;
            struct HoloShieldRecord *co;
            if (v->slot != -1) light_remove(v->slot);
            ci = v->unk_5C;
            v->slot = -1;
            if (ci != -1) {
                co = (struct HoloShieldRecord *)(sound_slots_base_us + ci * 0x80);
                if (co->unk_DC == obj && co->unk_D0 != 0) sound_stop_us(ci);
            }
            v->unk_5C = -1;
            func_L01_0037B650_00376B88((s32)obj);
            if (wt >= 4) target_claims_release(obj);
            projectile_curve_release(v->unk_60);
            moby_remove_us(obj);
            return;
        }
        if (wt >= 2) draw_callback_add(holo_fold_draw_v3, obj);
        else draw_callback_add(holo_fold_draw_v1, obj);
        goto tail;
    default:
        goto tail;
    }
tail:
    if (obj->state == 3 && v->n_c >= 0x295) {
        v->angle = angle_add_us(v->angle, DEG_TO_RAD(240.0f) * NTSC_FRAME_TIME);
        rr = fast_sin_us(v->angle) * 0.5f + 0.5f;
        col = colour_lerp_us(0x7F808080, 0x7F103080, rr);
        { s32 cb = (col >> 16) & 0xFF; s32 cg = (col >> 8) & 0xFF; moby_set_colour(obj, col & 0xFF, cg, cb); }
    }
    if ((u8 *)(void *)v->moby != 0 && hero_ground_carry_check() == 0) {
        vec_sub_ab(&p10, (u8 *)v->moby + 0x10, &v->position);
        *(vu0_q *)&v->position = ((HoloVarsMoby *)v->moby)->unk_10;
        vec_add_ab(&obj->position, &obj->position, &p10);
    }
    if (wt > 0 && v->unk_26 > 0 && hero_us.health < hero_max_health_us[0]) {
        holo_links_update_us(obj);
        draw_callback_add(holo_drain_update_us, obj);
    }
    rr = v->unk_18;
    a = obj->scale;
    obj->hit = 0xFF;
    obj->scale = rr * a;
    obj->collision = obj->pclass->collision;
    moby_update_bounds_us(obj);
    obj->scale = a;
    obj->collision = 0;
    return;
}
/* localdecomp:end func_L01_00376B88 */
