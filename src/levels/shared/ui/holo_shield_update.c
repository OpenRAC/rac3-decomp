#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/ui/holo_shield_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_ui_records.h"
#include "structs/vector.h"
#include "structs/globals_gameplay.h"
#include "structs/ui_types.h"
#include "structs/globals_network.h"
#include "structs/particle.h"
#include "structs/enemy.h"


/* localdecomp:start func_L01_00377C38 */
#include "vu0.h"
#include "structs/weapon.h"
extern struct WeaponRow weapon_table_l01[];
extern u8 item_weapon_rows[];
extern u8 camera_position[];
extern u8 sound_slots_base[];
extern struct Hero hero;
extern struct CollResult coll_result;
extern u8 light_slots[];
extern u8 game_camera[];
extern u8 hero_position[];
extern u8 item_xp[];
extern u8 *particle_type_textures[];
extern s32 level_custom_gravity;
extern s32 hero_max_health[4];
extern s32 ball_touched_mobys[];


/* Updates a Holo Shield in the world. State 0 flies until it hits something, 1 takes one of the
   four shield slots, 2 unfolds the wall, 3 stands, 4 reacts to a hit (using up durability and
   giving XP to the glove), and 5 folds away. The glove's level adds sparks, bolts and pulses. It
   ends by queuing the model's bounds update. */
void holo_shield_update(struct Moby *obj) {
    extern void blob_shadow_add(f32);
    extern void vec_set_length(f32, void *, void *);
    extern f32 vec_distance_squared(void *, void *);
    extern s32 hero_ground_carry_check(void);
    extern void carry_pose_unless_flag(void *, void *, void *, void *);
    extern void mat3_from_euler_vu0(void *, void *);
    extern void projectile_curve_update(void *, void *, s32);
    extern void projectile_gravity(void *, void *, f32);
    extern void light_remove(s32);
    extern void sound_stop(s32);
    extern s32 holo_shield_slot_remove(s32);
    extern s32 coll_line(void *, void *, s32, void *, s32);
    extern s32 ball_damage(void *, s32, void *, void *, f32);
    extern void moby_set_state(void *, s32, s32);
    extern void gravity_up(void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
    extern s32 sphere_frustum_classify(void *, f32);
    extern void draw_callback_add(void *, void *);
    extern void holo_unfold_sparks(void *, void *, void *);
    extern s32 holo_shield_slots_full(void);
    extern void holo_shield_slot_add(s32);
    extern s32 moby_play_sound(s32, s32, void *);
    extern s32 sound_slot_active_for_moby(void *, s32);
    extern f32 fast_atan2(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern s32 rand_int(s32, s32);
    extern struct Particle *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern s32 rand_below(s32);
    extern f32 rand_range(f32, f32);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern void moby_point_position(void *, s32, void *);
    extern void lightning_bolt_spawn(void *, s32, void *, void *, s32);
    extern void holo_pulse_spawn(void *, void *, void *, f32);
    extern void target_claim(void *, void *, s32);
    extern s32 target_claimed_free(void *, void *);
    extern f32 *moby_damage_record(void *);
    extern s32 timer_tick(void *);
    extern void target_claims_release(void *);
    extern void projectile_curve_release(void *);
    extern void moby_remove(void *);
    extern void ReleaseDeadOrExpiredSlots(void *);
    extern void moby_set_colour(void *, s32, s32, s32);
    extern u32 colour_lerp(u32, u32, f32);
    extern void moby_update_bounds(void *);
    extern void holo_shield_flight_draw(void);
    extern void holo_wall_draw_v3(void);
    extern void holo_wall_draw_v1(void);
    extern void holo_hit_draw_v1(void);
    extern void holo_hit_draw_v3(void);
    extern void holo_fold_draw_v3(void);
    extern void holo_fold_draw_v1(void);
    extern void holo_links_update(void *);
    extern void holo_drain_update(void);
    s32 level;
    Vec4f old_pos, p10, p20, p30, p40, hit[3];
    struct Moby *enemy;
    struct DamageRecord *enemy_record;
    struct HoloVars *pvars;
    u8 *ratchet;
    struct Moby *ht1;
    struct Moby *ht2;
    struct Hero *hero_base;
    struct Hero *hero_base2;
    struct GameCameraMp *camera;
    struct Hero *hero_base3;
    struct GameCameraMp *camera3;
    struct ItemXpRecord *xp;
    struct Moby *hit_moby;
    u8 *cls;
    struct Particle *particle;
    f32 x, y, z, a, rr, rr2;
    s32 n, i, j, k, weapon_row, life, rint, r1, r2, count, skip_8598;
    s32 tint;
    struct Hero *hl;
    struct Hero *hx;
    u8 *pp, *pq;
    s32 idx_c4, idx_d;
    u32 spark_colour;
    u32 hit_spark_colour;
    struct HoloShieldNearby *nearby;
    s32 i_b1;
    struct DamageRecord *nearby_record;
    s32 nearby_count;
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
    s32 i_c2;
    s32 n_c5;
    struct Particle *prt_c2;

    pvars = obj->pvar;
    weapon_row = item_weapon_rows[0x67];
    level = weapon_table_l01[weapon_row].level;
    blob_shadow_add(0.7f);
    if (hero_ground_carry_check() != 0) {
        carry_pose_unless_flag(&obj->position, &obj->position, &obj->rotation, &obj->rotation);
        mat3_from_euler_vu0(&obj->matrix[0], &obj->rotation);
        vec_set_length(pvars->unk_18, &obj->matrix[1], &obj->matrix[1]);
        vec_set_length(pvars->unk_1C, &obj->matrix[2], &obj->matrix[2]);
    }
    switch (obj->state) {
    case 0:
        *(vu0_q *)&old_pos = *(vu0_q *)&obj->position;
        projectile_curve_update(pvars->unk_60, pvars, 0);
        projectile_gravity(&obj->position, pvars, 0.0044f);
        vec_add_ab(&obj->position, pvars, &obj->position);
        if (obj->position.x < 2.0f || obj->position.x > 1021.0f || obj->position.y < 2.0f || obj->position.y > 1021.0f || obj->position.z < 2.0f || obj->position.z > 1021.0f) {
            s32 ci;
            struct HoloShieldRecord *co;
            if (pvars->slot != -1) light_remove(pvars->slot);
            ci = pvars->unk_5C;
            pvars->slot = -1;
            if (ci != -1) {
                co = (struct HoloShieldRecord *)(sound_slots_base + ci * 0x80);
                if (co->unk_DC == obj && co->unk_D0 != 0) sound_stop(ci);
            }
            pvars->unk_5C = -1;
            holo_shield_slot_remove((s32)obj);
            if (level >= 4) target_claims_release(obj);
            projectile_curve_release(pvars->unk_60);
            moby_remove(obj);
            return;
        }
        pvars->n_c = pvars->n_c + 1;
        hero_base = &hero;
        ht1 = hero_base->body_moby;
        ht1->collision = 0;
        i = coll_line(&old_pos, &obj->position, 0x10, pvars->unk_58, 0);
        ht2 = hero_base->body_moby;
        ht2->collision = ht2->pclass->collision;
        if (i != 0) {
            hit_moby = coll_result.moby;
            if (hit_moby != 0) {
                cls = hit_moby->pclass;
                if (cls == 0 || cls[0x46] != 5) {
                    pvars->position = hit_moby->position;
                    pvars->moby = coll_result.moby;
                }
            }
            *(vu0_q *)&obj->position = *(vu0_q *)&old_pos;
            *(vu0_q *)&pvars->unk_70 = *(vu0_q *)&old_pos;
            gravity_up(&obj->position, &p10);
            vec_scale(&p10, &p10, -0.25f);
            vec_add_ab(&pvars->unk_70, &pvars->unk_70, &p10);
            pvars->n_c = 0;
            moby_set_state(obj, 1, -1);
            if (level_custom_gravity != 0) {
                gravity_up(&obj->position, &p20);
                vec_sub_ab(&p30, camera_position, &obj->position);
                vec_set_length(1.0f, &p30, &p30);
                vec3_cross(&p30, &p30, &p20);
                vec3_cross(&p40, &p30, &p20);
                *(vu0_q *)&obj->matrix[0] = *(vu0_q *)&p40;
                *(vu0_q *)&obj->matrix[1] = *(vu0_q *)&p30;
                *(vu0_q *)&obj->matrix[2] = *(vu0_q *)&p20;
            }
            vec_set_length(pvars->unk_18, &obj->matrix[1], &obj->matrix[1]);
            vec_set_length(pvars->unk_1C, &obj->matrix[2], &obj->matrix[2]);
            *(vu0_q *)&p20 = *(vu0_q *)&pvars->velocity;
            vec_scale(&p20, &p20, 3.0f);
            p20.w = 5627.9248f;
            damage_info_fill(&hit[0], obj, 0x10000, 5.0f, &p20);
            ((u8 *)&hit[0])[0x18] = 0;
            ((u8 *)&hit[0])[0x19] = 1;
            ((HoloShieldUpdateHit *)(&hit[0]))->oclass = obj->oclass;
            ball_damage((&coll_result.pos), 0, obj, &hit[0], 1.0f);
        }
        if (pvars->slot == -1) {
            pvars->slot = light_add_floats(&obj->position, 5.0f, 0.0f, 0.125f, 0.25f, 0.5f);
        } else {
            struct HoloShieldRecord *lo = light_slots + pvars->slot * 32;
            lo->position = obj->position;
            lo->position.w = 5.0f;
            lo->unk_00 = 0.125f;
            lo->unk_04 = 0.25f;
            lo->unk_08 = 0.5f;
            lo->unk_0C = 0;
        }
        *(vu0_q *)&p10 = *(vu0_q *)&obj->position;
        p10.w = 4.0f;
        if (sphere_frustum_classify(&p10, 80.0f) < 0) goto tail;
        draw_callback_add(holo_shield_flight_draw, obj);
        *(vu0_q *)&p20 = *(vu0_q *)&obj->position;
        holo_unfold_sparks(obj, &p20, &old_pos);
        goto tail;
    case 1:
        if (holo_shield_slots_full() == 0) holo_shield_slot_add(obj);
        pvars->unk_44 = 0;
        pvars->unk_48 = 0;
        pvars->unk_4C = 0;
        pvars->unk_34 = 0;
        pvars->unk_38 = 0;
        pvars->unk_3C = 0;
        pvars->unk_40 = 0;
        moby_play_sound(2, 0, obj);
        moby_set_state(obj, 2, -1);
        goto tail;
    /* Unfolding: the width and height grow each frame until they reach 2.0 and 1.2. */
    case 2:
        hero_base2 = &hero;
        camera = game_camera;
        for (i_c2 = 0; i_c2 < 4; i_c2++) {
            a = fast_atan2(hero_base2->pos.x - camera->x,
                              hero_base2->pos.y - camera->y);
            rand_range_signed(1.0f, 2.0f);
            p10.x = obj->position.x + rand_range_signed(0.0f, 0.15f);
            p10.y = obj->position.y + rand_range_signed(0.0f, 0.15f);
            p10.z = obj->position.z;
            a = angle_add(a, rand_range_signed(0.0f, -6.2831855f));
            p20.x = fast_cos(a) * 0.0600000024f;
            p20.y = fast_sin(a) * 0.0600000024f;
            p20.z = 0.0f;
            life_c2 = rand_int(10, 30) * 5;
            life_c2 = life_c2 + 2;
            life_c2 = life_c2 / 6;
            /* BUG: the limits are the wrong way round, so this is always -2, here and below. */
            rint = rand_int(-2, -4);
            prt_c2 = particle_spawn_sprite(&p10, &p20, life_c2, 0x804020, rint, 0x7F, 0, 210000.0f, 84000.0f, 0.0024f, 0);
            if (prt_c2 != 0) {
                prt_c2->texture = *particle_type_textures[23];
                prt_c2->blend = rand_below(8) != 0 ? 0x48 : 0x44;
            }
        }
        if (obj->position.x < 2.0f || obj->position.x > 1021.0f || obj->position.y < 2.0f || obj->position.y > 1021.0f || obj->position.z < 2.0f || obj->position.z > 1021.0f) {
            s32 ci;
            struct HoloShieldRecord *co;
            if (pvars->slot != -1) light_remove(pvars->slot);
            ci = pvars->unk_5C;
            pvars->slot = -1;
            if (ci != -1) {
                co = (struct HoloShieldRecord *)(sound_slots_base + ci * 0x80);
                if (co->unk_DC == obj && co->unk_D0 != 0) sound_stop(ci);
            }
            pvars->unk_5C = -1;
            holo_shield_slot_remove((s32)obj);
            projectile_curve_release(pvars->unk_60);
            moby_remove(obj);
            return;
        }
        if (pvars->slot == -1) {
            pvars->slot = light_add_floats(&obj->position, 5.0f, 0.0f, 0.125f, 0.25f, 0.5f);
        } else {
            struct HoloShieldRecord *lo = light_slots + pvars->slot * 32;
            lo->position = obj->position;
            lo->position.w = 5.0f;
            lo->unk_00 = 0.125f;
            lo->unk_04 = 0.25f;
            lo->unk_08 = 0.5f;
            lo->unk_0C = 0;
        }
        if (pvars->unk_18 >= 2.0f && pvars->unk_1C >= 1.2f) {
            moby_set_state(obj, 3, -1);
        } else {
            if (pvars->unk_1C < 1.2f) {
                pvars->unk_18 = pvars->unk_18 + 0.06f;
                pvars->unk_1C = pvars->unk_1C + 0.04f;
            } else {
                pvars->unk_18 = pvars->unk_18 + 0.06f;
            }
            vec_set_length(pvars->unk_18, &obj->matrix[1], &obj->matrix[1]);
            vec_set_length(pvars->unk_1C, &obj->matrix[2], &obj->matrix[2]);
            gravity_up(&obj->position, &p10);
            vec_scale(&p10, &p10, 0.032f);
            vec_add_ab(&obj->position, &obj->position, &p10);
        }
        *(vu0_q *)&p10 = *(vu0_q *)&obj->position;
        p10.w = 4.0f;
        if (sphere_frustum_classify(&p10, 80.0f) < 0) goto tail;
        if (level >= 2) draw_callback_add(holo_wall_draw_v3, obj);
        else draw_callback_add(holo_wall_draw_v1, obj);
        *(vu0_q *)&p20 = *(vu0_q *)&obj->position;
        holo_unfold_sparks(obj, &p20, &old_pos);
        goto tail;
    /* Standing: it folds after 750 frames, when its durability is gone, or when the hero is more
       than 35 units away. */
    case 3:
        n_c3a = pvars->n_c + 1;
        pvars->n_c = n_c3a;
        if (n_c3a >= 751 || pvars->unk_26 == 0 || vec_distance_squared(&obj->position, hero_position) > 1225.0f) {
            pvars->n_c = 0;
            moby_set_state(obj, 5, -1);
        }
        if (sound_slot_active_for_moby(obj, pvars->unk_5C) == 0) pvars->unk_5C = moby_play_sound(0, 4, obj);
        *(vu0_q *)&p10 = *(vu0_q *)&obj->position;
        p10.w = 4.0f;
        if (sphere_frustum_classify(&p10, 80.0f) < 0) goto tail;
        hero_base3 = (struct Hero *)&hero;
        camera3 = game_camera;
        for (i_c3 = 0; i_c3 < 2; i_c3++) {
            a = fast_atan2(hero_base3->pos.x - camera3->x,
                              hero_base3->pos.y - camera3->y);
            rand_range_signed(1.0f, 2.0f);
            p20.x = pvars->unk_70.x + rand_range_signed(0.0f, 0.15f);
            p20.y = pvars->unk_70.y + rand_range_signed(0.0f, 0.15f);
            p20.z = pvars->unk_70.z;
            a = angle_add(a, rand_range_signed(0.0f, -6.2831855f));
            p30.x = fast_cos(a) * 0.100000009f;
            p30.y = fast_sin(a) * 0.100000009f;
            p30.z = 0.0f;
            life_c3a = rand_int(10, 30) * 5;
            life_c3a = life_c3a + 2;
            life_c3a = life_c3a / 6;
            rint_c3 = rand_int(-2, -4);
            particle = particle_spawn_sprite(&p20, &p30, life_c3a, 0x804020, rint_c3, 0x5F, 0, 210000.0f, 84000.0f, 0.0f, 0);
            if (particle != 0) particle->texture = *particle_type_textures[23];
        }
        if (level > 0) {
            n = (s16)pvars->unk_24;
            if (n >= 5) n = 4;
            spark_colour = 0x204080;
            if (level == 1) {
                spark_colour = 0x804020;
                n = 1;
            }
            for (j_c3 = 0; j_c3 < n; j_c3++) {
                r1_c3 = (s32)rand_range_signed(2.0f, 5.0f);
                r2_c3 = rand_int(1, 12);
                k_c3 = r2_c3 + 1;
                if (r2_c3 == 12) k_c3 = 1;
                moby_point_position(obj, r2_c3, &p40);
                moby_point_position(obj, k_c3, &hit[0]);
                rr_c3 = rand_range(0.0f, 1.0f);
                vec3_lerp(&p20, &p40, &hit[0], rr_c3);
                vec_sub_ab(&p30, &obj->position, &p20);
                rr_c3 = rand_range(1.5f, 2.0f);
                vec_set_length(rr_c3 * 0.0200000014f, &p30, &p30);
                life_c3 = (rand_int(20, 25) * 5 + 2) / 6;
                rr2_c3 = rand_range(0.04f, 0.06f);
                particle_spawn_sprite(&p20, &p30, life_c3, spark_colour, r1_c3, 0, 0x7F, 23100.0f, rr2_c3 * 210000.0f, 0.0f, 6);
            }
        }
        if (level >= 2) draw_callback_add(holo_wall_draw_v3, obj);
        else draw_callback_add(holo_wall_draw_v1, obj);
        if (level >= 4) ReleaseDeadOrExpiredSlots(obj);
        goto tail;
    /* struct CollResult reaction: the hit is counted on the first frame of a 25-frame timer. */
    case 4:
        n_c4a = pvars->n_c + 1;
        pvars->n_c = n_c4a;
        if (n_c4a >= 751) {
            pvars->n_c = 0;
            moby_set_state(obj, 5, -1);
        }
        if (pvars->timer == 25) {
            idx_c4 = item_weapon_rows[0x67];
            pp = (u8 *)weapon_table_l01;
            r1_b15 = pp[idx_c4 * 0xF0 + 1] + 0x67;
            xp = item_xp;
            xp->unk_19C = xp->unk_19C +
                (((HoloShieldUpdateDataEntry *)pp)[r1_b15].unk_68 << 5) / 150;
            pvars->unk_24 = pvars->unk_24 + 1;
            n_b9 = (u16)pvars->unk_26 - pvars->unk_54;
            pvars->unk_26 = n_b9;
            if ((s32)(n_b9 << 16) < 0) pvars->unk_26 = 0;
            moby_play_sound(1, 0, obj);
        }
        if (level >= 4 && pvars->timer % 10 == 0) {
            nearby = (struct HoloShieldNearby *)&hero;
            nearby_count = ball_damage(&obj->position, 1, nearby->body_moby, 0, 16.0f);
            hl = (struct Hero *)&hero;
            for (i_b1 = 0; i_b1 < nearby_count; i_b1++) {
                nearby = (struct HoloShieldNearby *)ball_touched_mobys[i_b1];
                nearby_record = moby_damage_record(nearby);
                if (nearby == (u8 *)hl->body_moby) continue;
                if (nearby == 0) continue;
                if (nearby->unk_20 == 0xFE) continue;
                if (nearby->unk_20 == 0xFD) continue;
                cls = nearby->cls;
                if (cls == 0) continue;
                if (cls[0x46] != 5) continue;
                if (!(nearby->unk_34 & 0x1000)) continue;
                if (target_claimed_free(obj, nearby) == 0) continue;
                if (nearby_record == 0) continue;
                if (!(0.0f < nearby_record->health)) continue;
                if (nearby->unk_34 & 2) continue;
                gravity_up(&obj->position, &p10);
                vec_set_length(nearby_record->aim_height, &p10, &p10);
                vec_add_ab(&p10, &nearby->unk_10, &p10);
                vec_sub_ab(&p20, &p10, &obj->position);
                vec_set_length(1.25f, &p20, &p20);
                target_claim(obj, nearby, 0x23);
                pq = (u8 *)weapon_table_l01;
                idx_d = item_weapon_rows[0x67];
                *(vu0_q *)&p30 = *(vu0_q *)&obj->position;
                holo_pulse_spawn(obj, &p30, &p20,
                    0.25f * ((HoloShieldUpdateDataEntry2 *)pq)[idx_d].unk_6C);
                break;
            }
        } else if ((u32)(level - 2) < 2 && pvars->timer == 12) {
            hx = (struct Hero *)&hero;
            count = ball_damage(&obj->position, 1, (void *)hx->body_moby, 0, 7.5f);
            for (i_b2 = 0; i_b2 < count; i_b2++) {
                enemy = (struct Moby *)ball_touched_mobys[i_b2];
                enemy_record = moby_damage_record(enemy);
                hl = (struct Hero *)&hero;
                if (enemy == (u8 *)hl->body_moby) continue;
                if (enemy == 0) continue;
                if (enemy->state == 0xFE) continue;
                if (enemy->state == 0xFD) continue;
                cls = enemy->pclass;
                if (cls == 0) continue;
                if (cls[0x46] != 5) continue;
                if (!(enemy->mode_flags & 0x1000)) continue;
                if (enemy_record == 0) continue;
                if (!(0.0f < enemy_record->health)) continue;
                if (enemy->mode_flags & 2) continue;
                gravity_up(&obj->position, &p10);
                vec_set_length(enemy_record->aim_height, &p10, &p10);
                vec_add_ab(&p10, &enemy->position, &p10);
                vec_sub_ab(&p20, &p10, &obj->position);
                vec_set_length(1.0f, &p20, &p20);
                lightning_bolt_spawn(enemy, 0x804020, &p10, obj, 0);
                pvars->unk_24 = 0;
                break;
            }
        }
        if (timer_tick(&pvars->timer) != 0) {
            moby_play_sound(2, 0, obj);
            moby_set_state(obj, 2, -1);
            pvars->unk_40 = 0;
            pvars->timer = 25;
        }
        *(vu0_q *)&p10 = *(vu0_q *)&obj->position;
        p10.w = 4.0f;
        if (sphere_frustum_classify(&p10, 80.0f) < 0) goto tail;
        if (level > 0) {
            n = (s16)pvars->unk_24;
            if (n >= 5) n = 4;
            hit_spark_colour = 0x204080;
            if (level == 1) {
                hit_spark_colour = 0x804020;
                n = 1;
            }
            for (j = 0; j < n; j++) {
                r1 = (s32)rand_range_signed(2.0f, 5.0f);
                r2 = rand_int(1, 12);
                k = r2 + 1;
                if (r2 == 12) k = 1;
                moby_point_position(obj, r2, &p40);
                moby_point_position(obj, k, &hit[0]);
                rr = rand_range(0.0f, 1.0f);
                vec3_lerp(&p20, &p40, &hit[0], rr);
                vec_sub_ab(&p30, &obj->position, &p20);
                rr = rand_range(1.5f, 2.0f);
                vec_set_length(rr * 0.0200000014f, &p30, &p30);
                life = (rand_int(20, 25) * 5 + 2) / 6;
                rr2 = rand_range(0.04f, 0.06f);
                particle_spawn_sprite(&p20, &p30, life, hit_spark_colour, r1, 0, 0x7F, 23100.0f, rr2 * 210000.0f, 0.0f, 6);
            }
        }
        if (level >= 2) draw_callback_add(holo_hit_draw_v3, obj);
        else draw_callback_add(holo_hit_draw_v1, obj);
        goto tail;
    case 5:
        n_c5 = pvars->n_c + 1;
        pvars->n_c = n_c5;
        if (n_c5 >= 18) {
            s32 ci;
            struct HoloShieldRecord *co;
            if (pvars->slot != -1) light_remove(pvars->slot);
            ci = pvars->unk_5C;
            pvars->slot = -1;
            if (ci != -1) {
                co = (struct HoloShieldRecord *)(sound_slots_base + ci * 0x80);
                if (co->unk_DC == obj && co->unk_D0 != 0) sound_stop(ci);
            }
            pvars->unk_5C = -1;
            holo_shield_slot_remove((s32)obj);
            if (level >= 4) target_claims_release(obj);
            projectile_curve_release(pvars->unk_60);
            moby_remove(obj);
            return;
        }
        if (level >= 2) draw_callback_add(holo_fold_draw_v3, obj);
        else draw_callback_add(holo_fold_draw_v1, obj);
        goto tail;
    default:
        goto tail;
    }
/* Shared by all states that keep the shield: the warning flash near the end of its life, riding
   a moving surface and the model update. */
tail:
    if (obj->state == 3 && pvars->n_c >= 0x227) {
        pvars->angle = angle_add(pvars->angle, 0.0837758109f);
        rr = fast_sin(pvars->angle) * 0.5f + 0.5f;
        tint = colour_lerp(0x7F808080, 0x7F103080, rr);
        { s32 cb = (tint >> 16) & 0xFF; s32 cg = (tint >> 8) & 0xFF; moby_set_colour(obj, tint & 0xFF, cg, cb); }
    }
    if ((u8 *)(void *)pvars->moby != 0 && hero_ground_carry_check() == 0) {
        vec_sub_ab(&p10, (u8 *)pvars->moby + 0x10, &pvars->position);
        *(vu0_q *)&pvars->position = ((HoloVarsMoby *)pvars->moby)->unk_10;
        vec_add_ab(&obj->position, &obj->position, &p10);
    }
    if (level > 0 && pvars->unk_26 > 0 && hero.health < hero_max_health[0]) {
        holo_links_update(obj);
        draw_callback_add(holo_drain_update, obj);
    }
    rr = pvars->unk_18;
    a = obj->scale;
    obj->hit = 0xFF;
    obj->scale = rr * a;
    obj->collision = obj->pclass->collision;
    moby_update_bounds(obj);
    obj->scale = a;
    obj->collision = 0;
    return;
}
/* localdecomp:end func_L01_00377C38 */
