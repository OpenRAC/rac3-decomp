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

/* declared by functions of L01_003778D0.c, which this file was cut from */
typedef struct { s32 w[0x2900 / 4]; } Hw_374790;
typedef struct OpenRiftMoby OpenRiftMoby;
typedef struct {
    u8 pad0[0x54];
    OpenRiftMoby *w54;
} S_3738B0m;
struct OpenRiftMoby {
    u8 pad0[0x10];
    f32 pos[4];
    u8 pad20[0x68 - 0x20];
    S_3738B0m *p68;
};
extern OpenRiftMoby *open_rifts;

/* localdecomp:start func_L01_00377C38 */
typedef int q128_77C38 __attribute__((mode(TI)));
#include "vu0.h"
typedef struct { f32 x, y, z, w; } HoloShieldVec4;
#include "structs/weapon.h"
extern struct WeaponRow weapon_table_l01[];
extern u8 item_weapon_rows[];
extern u8 camera_position[];
extern u8 sound_slots_base[];
extern u8 hero[];
typedef struct {
    u8 pad0[0x18];
    u8 *f18;
    u8 pad1[4];
    u8 f20[1];
} CollisionResult;
extern CollisionResult coll_result;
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
void holo_shield_update(u8 *obj) {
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
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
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
    extern void func_L01_0037A880(void);
    extern void holo_hit_draw_v3(void);
    extern void holo_fold_draw_v3(void);
    extern void holo_fold_draw_v1(void);
    extern void holo_links_update(void *);
    extern void holo_drain_update(void);
    s32 level;
    HoloShieldVec4 old_pos, p10, p20, p30, p40, hit[3];
    u8 *enemy;
    f32 *enemy_record;
    u8 *pvars;
    u8 *ratchet;
    u8 *ht1;
    u8 *ht2;
    u8 *hero_base;
    u8 *hero_base2;
    u8 *camera;
    u8 *hero_base3;
    u8 *camera3;
    u8 *xp;
    u8 *hit_moby;
    u8 *cls;
    u8 *particle;
    f32 x, y, z, a, rr, rr2;
    s32 n, i, j, k, weapon_row, life, rint, r1, r2, count, skip_8598;
    s32 tint;
    u8 *hl;
    u8 *hx;
    u8 *pp, *pq;
    s32 idx_c4, idx_d;
    u32 spark_colour;
    u32 hit_spark_colour;
    u8 *nearby;
    s32 i_b1;
    f32 *nearby_record;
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
    u8 *prt_c2;

    pvars = *(u8 **)(obj + 0x68);
    weapon_row = item_weapon_rows[0x67];
    level = weapon_table_l01[weapon_row].level;
    blob_shadow_add(0.7f);
    if (hero_ground_carry_check() != 0) {
        carry_pose_unless_flag(obj + 0x10, obj + 0x10, obj + 0xF0, obj + 0xF0);
        mat3_from_euler_vu0(obj + 0xC0, obj + 0xF0);
        vec_set_length(*(f32 *)(pvars + 0x18), obj + 0xD0, obj + 0xD0);
        vec_set_length(*(f32 *)(pvars + 0x1C), obj + 0xE0, obj + 0xE0);
    }
    switch (obj[0x20]) {
    case 0:
        *(q128_77C38 *)&old_pos = *(q128_77C38 *)(obj + 0x10);
        projectile_curve_update(*(void **)(pvars + 0x60), pvars, 0);
        projectile_gravity(obj + 0x10, pvars, 0.0044f);
        vec_add_ab(obj + 0x10, pvars, obj + 0x10);
        if (*(f32 *)(obj + 0x10) < 2.0f || *(f32 *)(obj + 0x10) > 1021.0f || *(f32 *)(obj + 0x14) < 2.0f || *(f32 *)(obj + 0x14) > 1021.0f || *(f32 *)(obj + 0x18) < 2.0f || *(f32 *)(obj + 0x18) > 1021.0f) {
            s32 ci;
            u8 *co;
            if (*(s32 *)(pvars + 0x28) != -1) light_remove(*(s32 *)(pvars + 0x28));
            ci = *(s32 *)(pvars + 0x5C);
            *(s32 *)(pvars + 0x28) = -1;
            if (ci != -1) {
                co = sound_slots_base + ci * 0x80;
                if (*(u8 **)(co + 0xDC) == obj && co[0xD0] != 0) sound_stop(ci);
            }
            *(s32 *)(pvars + 0x5C) = -1;
            holo_shield_slot_remove((s32)obj);
            if (level >= 4) target_claims_release(obj);
            projectile_curve_release(*(void **)(pvars + 0x60));
            moby_remove(obj);
            return;
        }
        *(s32 *)(pvars + 0x14) = *(s32 *)(pvars + 0x14) + 1;
        hero_base = (u8 *)&hero;
        ht1 = *(u8 **)(hero_base + 0x25C0);
        *(s32 *)(ht1 + 0x98) = 0;
        i = coll_line(&old_pos, obj + 0x10, 0x10, *(void **)(pvars + 0x58), 0);
        ht2 = *(u8 **)(hero_base + 0x25C0);
        *(s32 *)(ht2 + 0x98) = *(s32 *)(*(u8 **)(ht2 + 0x24) + 0x10);
        if (i != 0) {
            hit_moby = coll_result.f18;
            if (hit_moby != 0) {
                cls = *(u8 **)(hit_moby + 0x24);
                if (cls == 0 || cls[0x46] != 5) {
                    *(q128_77C38 *)(pvars + 0x80) = *(q128_77C38 *)(hit_moby + 0x10);
                    *(u8 **)(pvars + 0x6C) = coll_result.f18;
                }
            }
            *(q128_77C38 *)(obj + 0x10) = *(q128_77C38 *)&old_pos;
            *(q128_77C38 *)(pvars + 0x70) = *(q128_77C38 *)&old_pos;
            gravity_up(obj + 0x10, &p10);
            vec_scale(&p10, &p10, -0.25f);
            vec_add_ab(pvars + 0x70, pvars + 0x70, &p10);
            *(s32 *)(pvars + 0x14) = 0;
            moby_set_state(obj, 1, -1);
            if (level_custom_gravity != 0) {
                gravity_up(obj + 0x10, &p20);
                vec_sub_ab(&p30, camera_position, obj + 0x10);
                vec_set_length(1.0f, &p30, &p30);
                vec3_cross(&p30, &p30, &p20);
                vec3_cross(&p40, &p30, &p20);
                *(q128_77C38 *)(obj + 0xC0) = *(q128_77C38 *)&p40;
                *(q128_77C38 *)(obj + 0xD0) = *(q128_77C38 *)&p30;
                *(q128_77C38 *)(obj + 0xE0) = *(q128_77C38 *)&p20;
            }
            vec_set_length(*(f32 *)(pvars + 0x18), obj + 0xD0, obj + 0xD0);
            vec_set_length(*(f32 *)(pvars + 0x1C), obj + 0xE0, obj + 0xE0);
            *(q128_77C38 *)&p20 = *(q128_77C38 *)pvars;
            vec_scale(&p20, &p20, 3.0f);
            p20.w = 5627.9248f;
            damage_info_fill(&hit[0], obj, 0x10000, 5.0f, &p20);
            ((u8 *)&hit[0])[0x18] = 0;
            ((u8 *)&hit[0])[0x19] = 1;
            *(u16 *)((u8 *)&hit[0] + 0x1A) = *(u16 *)(obj + 0xAA);
            ball_damage(coll_result.f20, 0, obj, &hit[0], 1.0f);
        }
        if (*(s32 *)(pvars + 0x28) == -1) {
            *(s32 *)(pvars + 0x28) = light_add_floats(obj + 0x10, 5.0f, 0.0f, 0.125f, 0.25f, 0.5f);
        } else {
            u8 *lo = light_slots + *(s32 *)(pvars + 0x28) * 32;
            *(q128_77C38 *)(lo + 0x10) = *(q128_77C38 *)(obj + 0x10);
            *(f32 *)(lo + 0x1C) = 5.0f;
            *(f32 *)(lo + 0x0) = 0.125f;
            *(f32 *)(lo + 0x4) = 0.25f;
            *(f32 *)(lo + 0x8) = 0.5f;
            *(s32 *)(lo + 0xC) = 0;
        }
        *(q128_77C38 *)&p10 = *(q128_77C38 *)(obj + 0x10);
        p10.w = 4.0f;
        if (sphere_frustum_classify(&p10, 80.0f) < 0) goto tail;
        draw_callback_add(holo_shield_flight_draw, obj);
        *(q128_77C38 *)&p20 = *(q128_77C38 *)(obj + 0x10);
        holo_unfold_sparks(obj, &p20, &old_pos);
        goto tail;
    case 1:
        if (holo_shield_slots_full() == 0) holo_shield_slot_add((s32)obj);
        *(s32 *)(pvars + 0x44) = 0;
        *(s32 *)(pvars + 0x48) = 0;
        *(s32 *)(pvars + 0x4C) = 0;
        *(s32 *)(pvars + 0x34) = 0;
        *(s32 *)(pvars + 0x38) = 0;
        *(s32 *)(pvars + 0x3C) = 0;
        *(s32 *)(pvars + 0x40) = 0;
        moby_play_sound(2, 0, obj);
        moby_set_state(obj, 2, -1);
        goto tail;
    /* Unfolding: the width and height grow each frame until they reach 2.0 and 1.2. */
    case 2:
        hero_base2 = (u8 *)&hero;
        camera = game_camera;
        for (i_c2 = 0; i_c2 < 4; i_c2++) {
            a = fast_atan2(*(f32 *)(hero_base2 + 0x80) - *(f32 *)(camera + 0x140),
                              *(f32 *)(hero_base2 + 0x84) - *(f32 *)(camera + 0x144));
            rand_range_signed(1.0f, 2.0f);
            p10.x = *(f32 *)(obj + 0x10) + rand_range_signed(0.0f, 0.15f);
            p10.y = *(f32 *)(obj + 0x14) + rand_range_signed(0.0f, 0.15f);
            p10.z = *(f32 *)(obj + 0x18);
            a = angle_add(a, rand_range_signed(0.0f, -6.2831855f));
            p20.x = fast_cos(a) * 0.0600000024f;
            p20.y = fast_sin(a) * 0.0600000024f;
            p20.z = 0.0f;
            life_c2 = rand_int(10, 30) * 5;
            life_c2 = life_c2 + 2;
            life_c2 = life_c2 / 6;
            rint = rand_int(-2, -4);
            prt_c2 = particle_spawn_sprite(&p10, &p20, life_c2, 0x804020, rint, 0x7F, 0, 210000.0f, 84000.0f, 0.0024f, 0);
            if (prt_c2 != 0) {
                prt_c2[2] = *particle_type_textures[23];
                prt_c2[3] = rand_below(8) != 0 ? 0x48 : 0x44;
            }
        }
        if (*(f32 *)(obj + 0x10) < 2.0f || *(f32 *)(obj + 0x10) > 1021.0f || *(f32 *)(obj + 0x14) < 2.0f || *(f32 *)(obj + 0x14) > 1021.0f || *(f32 *)(obj + 0x18) < 2.0f || *(f32 *)(obj + 0x18) > 1021.0f) {
            s32 ci;
            u8 *co;
            if (*(s32 *)(pvars + 0x28) != -1) light_remove(*(s32 *)(pvars + 0x28));
            ci = *(s32 *)(pvars + 0x5C);
            *(s32 *)(pvars + 0x28) = -1;
            if (ci != -1) {
                co = sound_slots_base + ci * 0x80;
                if (*(u8 **)(co + 0xDC) == obj && co[0xD0] != 0) sound_stop(ci);
            }
            *(s32 *)(pvars + 0x5C) = -1;
            holo_shield_slot_remove((s32)obj);
            projectile_curve_release(*(void **)(pvars + 0x60));
            moby_remove(obj);
            return;
        }
        if (*(s32 *)(pvars + 0x28) == -1) {
            *(s32 *)(pvars + 0x28) = light_add_floats(obj + 0x10, 5.0f, 0.0f, 0.125f, 0.25f, 0.5f);
        } else {
            u8 *lo = light_slots + *(s32 *)(pvars + 0x28) * 32;
            *(q128_77C38 *)(lo + 0x10) = *(q128_77C38 *)(obj + 0x10);
            *(f32 *)(lo + 0x1C) = 5.0f;
            *(f32 *)(lo + 0x0) = 0.125f;
            *(f32 *)(lo + 0x4) = 0.25f;
            *(f32 *)(lo + 0x8) = 0.5f;
            *(s32 *)(lo + 0xC) = 0;
        }
        if (*(f32 *)(pvars + 0x18) >= 2.0f && *(f32 *)(pvars + 0x1C) >= 1.2f) {
            moby_set_state(obj, 3, -1);
        } else {
            if (*(f32 *)(pvars + 0x1C) < 1.2f) {
                *(f32 *)(pvars + 0x18) = *(f32 *)(pvars + 0x18) + 0.06f;
                *(f32 *)(pvars + 0x1C) = *(f32 *)(pvars + 0x1C) + 0.04f;
            } else {
                *(f32 *)(pvars + 0x18) = *(f32 *)(pvars + 0x18) + 0.06f;
            }
            vec_set_length(*(f32 *)(pvars + 0x18), obj + 0xD0, obj + 0xD0);
            vec_set_length(*(f32 *)(pvars + 0x1C), obj + 0xE0, obj + 0xE0);
            gravity_up(obj + 0x10, &p10);
            vec_scale(&p10, &p10, 0.032f);
            vec_add_ab(obj + 0x10, obj + 0x10, &p10);
        }
        *(q128_77C38 *)&p10 = *(q128_77C38 *)(obj + 0x10);
        p10.w = 4.0f;
        if (sphere_frustum_classify(&p10, 80.0f) < 0) goto tail;
        if (level >= 2) draw_callback_add(holo_wall_draw_v3, obj);
        else draw_callback_add(holo_wall_draw_v1, obj);
        *(q128_77C38 *)&p20 = *(q128_77C38 *)(obj + 0x10);
        holo_unfold_sparks(obj, &p20, &old_pos);
        goto tail;
    /* Standing: it folds after 750 frames, when its durability is gone, or when the hero is more
       than 35 units away. */
    case 3:
        n_c3a = *(s32 *)(pvars + 0x14) + 1;
        *(s32 *)(pvars + 0x14) = n_c3a;
        if (n_c3a >= 751 || *(s16 *)(pvars + 0x26) == 0 || vec_distance_squared(obj + 0x10, hero_position) > 1225.0f) {
            *(s32 *)(pvars + 0x14) = 0;
            moby_set_state(obj, 5, -1);
        }
        if (sound_slot_active_for_moby(obj, *(s32 *)(pvars + 0x5C)) == 0) *(s32 *)(pvars + 0x5C) = moby_play_sound(0, 4, obj);
        *(q128_77C38 *)&p10 = *(q128_77C38 *)(obj + 0x10);
        p10.w = 4.0f;
        if (sphere_frustum_classify(&p10, 80.0f) < 0) goto tail;
        hero_base3 = (u8 *)&hero;
        camera3 = game_camera;
        for (i_c3 = 0; i_c3 < 2; i_c3++) {
            a = fast_atan2(*(f32 *)(hero_base3 + 0x80) - *(f32 *)(camera3 + 0x140),
                              *(f32 *)(hero_base3 + 0x84) - *(f32 *)(camera3 + 0x144));
            rand_range_signed(1.0f, 2.0f);
            p20.x = *(f32 *)(pvars + 0x70) + rand_range_signed(0.0f, 0.15f);
            p20.y = *(f32 *)(pvars + 0x74) + rand_range_signed(0.0f, 0.15f);
            p20.z = *(f32 *)(pvars + 0x78);
            a = angle_add(a, rand_range_signed(0.0f, -6.2831855f));
            p30.x = fast_cos(a) * 0.100000009f;
            p30.y = fast_sin(a) * 0.100000009f;
            p30.z = 0.0f;
            life_c3a = rand_int(10, 30) * 5;
            life_c3a = life_c3a + 2;
            life_c3a = life_c3a / 6;
            rint_c3 = rand_int(-2, -4);
            particle = particle_spawn_sprite(&p20, &p30, life_c3a, 0x804020, rint_c3, 0x5F, 0, 210000.0f, 84000.0f, 0.0f, 0);
            if (particle != 0) particle[2] = *particle_type_textures[23];
        }
        if (level > 0) {
            n = *(s16 *)(pvars + 0x24);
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
                vec_sub_ab(&p30, obj + 0x10, &p20);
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
    /* Hit reaction: the hit is counted on the first frame of a 25-frame timer. */
    case 4:
        n_c4a = *(s32 *)(pvars + 0x14) + 1;
        *(s32 *)(pvars + 0x14) = n_c4a;
        if (n_c4a >= 751) {
            *(s32 *)(pvars + 0x14) = 0;
            moby_set_state(obj, 5, -1);
        }
        if (*(s32 *)(pvars + 0x30) == 25) {
            idx_c4 = item_weapon_rows[0x67];
            pp = (u8 *)weapon_table_l01;
            r1_b15 = pp[idx_c4 * 0xF0 + 1] + 0x67;
            xp = item_xp;
            *(s32 *)(xp + 0x19C) = *(s32 *)(xp + 0x19C) +
                (*(s32 *)(pp + r1_b15 * 0xF0 + 0x68) << 5) / 150;
            *(u16 *)(pvars + 0x24) = *(u16 *)(pvars + 0x24) + 1;
            n_b9 = *(u16 *)(pvars + 0x26) - *(u16 *)(pvars + 0x54);
            *(s16 *)(pvars + 0x26) = n_b9;
            if ((s32)(n_b9 << 16) < 0) *(s16 *)(pvars + 0x26) = 0;
            moby_play_sound(1, 0, obj);
        }
        if (level >= 4 && *(s32 *)(pvars + 0x30) % 10 == 0) {
            nearby = (u8 *)&hero;
            nearby_count = ball_damage(obj + 0x10, 1, *(void **)(nearby + 0x25C0), 0, 16.0f);
            hl = (u8 *)&hero;
            for (i_b1 = 0; i_b1 < nearby_count; i_b1++) {
                nearby = (u8 *)ball_touched_mobys[i_b1];
                nearby_record = moby_damage_record(nearby);
                if (nearby == *(u8 **)(hl + 0x25C0)) continue;
                if (nearby == 0) continue;
                if (nearby[0x20] == 0xFE) continue;
                if (nearby[0x20] == 0xFD) continue;
                cls = *(u8 **)(nearby + 0x24);
                if (cls == 0) continue;
                if (cls[0x46] != 5) continue;
                if (!(*(u16 *)(nearby + 0x34) & 0x1000)) continue;
                if (target_claimed_free(obj, nearby) == 0) continue;
                if (nearby_record == 0) continue;
                if (!(0.0f < *nearby_record)) continue;
                if (*(u16 *)(nearby + 0x34) & 2) continue;
                gravity_up(obj + 0x10, &p10);
                vec_set_length(nearby_record[4], &p10, &p10);
                vec_add_ab(&p10, nearby + 0x10, &p10);
                vec_sub_ab(&p20, &p10, obj + 0x10);
                vec_set_length(1.25f, &p20, &p20);
                target_claim(obj, nearby, 0x23);
                pq = (u8 *)weapon_table_l01;
                idx_d = item_weapon_rows[0x67];
                *(q128_77C38 *)&p30 = *(q128_77C38 *)(obj + 0x10);
                holo_pulse_spawn(obj, &p30, &p20,
                    0.25f * *(f32 *)(pq + idx_d * 0xF0 + 0x6C));
                break;
            }
        } else if ((u32)(level - 2) < 2 && *(s32 *)(pvars + 0x30) == 12) {
            hx = (u8 *)&hero;
            count = ball_damage(obj + 0x10, 1, *(void **)(hx + 0x25C0), 0, 7.5f);
            for (i_b2 = 0; i_b2 < count; i_b2++) {
                enemy = (u8 *)ball_touched_mobys[i_b2];
                enemy_record = moby_damage_record(enemy);
                hl = (u8 *)&hero;
                if (enemy == *(u8 **)(hl + 0x25C0)) continue;
                if (enemy == 0) continue;
                if (enemy[0x20] == 0xFE) continue;
                if (enemy[0x20] == 0xFD) continue;
                cls = *(u8 **)(enemy + 0x24);
                if (cls == 0) continue;
                if (cls[0x46] != 5) continue;
                if (!(*(u16 *)(enemy + 0x34) & 0x1000)) continue;
                if (enemy_record == 0) continue;
                if (!(0.0f < *enemy_record)) continue;
                if (*(u16 *)(enemy + 0x34) & 2) continue;
                gravity_up(obj + 0x10, &p10);
                vec_set_length(enemy_record[4], &p10, &p10);
                vec_add_ab(&p10, enemy + 0x10, &p10);
                vec_sub_ab(&p20, &p10, obj + 0x10);
                vec_set_length(1.0f, &p20, &p20);
                lightning_bolt_spawn(enemy, 0x804020, &p10, obj, 0);
                *(u16 *)(pvars + 0x24) = 0;
                break;
            }
        }
        if (timer_tick(pvars + 0x30) != 0) {
            moby_play_sound(2, 0, obj);
            moby_set_state(obj, 2, -1);
            *(s32 *)(pvars + 0x40) = 0;
            *(s32 *)(pvars + 0x30) = 25;
        }
        *(q128_77C38 *)&p10 = *(q128_77C38 *)(obj + 0x10);
        p10.w = 4.0f;
        if (sphere_frustum_classify(&p10, 80.0f) < 0) goto tail;
        if (level > 0) {
            n = *(s16 *)(pvars + 0x24);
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
                vec_sub_ab(&p30, obj + 0x10, &p20);
                rr = rand_range(1.5f, 2.0f);
                vec_set_length(rr * 0.0200000014f, &p30, &p30);
                life = (rand_int(20, 25) * 5 + 2) / 6;
                rr2 = rand_range(0.04f, 0.06f);
                particle_spawn_sprite(&p20, &p30, life, hit_spark_colour, r1, 0, 0x7F, 23100.0f, rr2 * 210000.0f, 0.0f, 6);
            }
        }
        if (level >= 2) draw_callback_add(holo_hit_draw_v3, obj);
        else draw_callback_add(func_L01_0037A880, obj);
        goto tail;
    case 5:
        n_c5 = *(s32 *)(pvars + 0x14) + 1;
        *(s32 *)(pvars + 0x14) = n_c5;
        if (n_c5 >= 18) {
            s32 ci;
            u8 *co;
            if (*(s32 *)(pvars + 0x28) != -1) light_remove(*(s32 *)(pvars + 0x28));
            ci = *(s32 *)(pvars + 0x5C);
            *(s32 *)(pvars + 0x28) = -1;
            if (ci != -1) {
                co = sound_slots_base + ci * 0x80;
                if (*(u8 **)(co + 0xDC) == obj && co[0xD0] != 0) sound_stop(ci);
            }
            *(s32 *)(pvars + 0x5C) = -1;
            holo_shield_slot_remove((s32)obj);
            if (level >= 4) target_claims_release(obj);
            projectile_curve_release(*(void **)(pvars + 0x60));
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
    if (obj[0x20] == 3 && *(s32 *)(pvars + 0x14) >= 0x227) {
        *(f32 *)(pvars + 0x68) = angle_add(*(f32 *)(pvars + 0x68), 0.0837758109f);
        rr = fast_sin(*(f32 *)(pvars + 0x68)) * 0.5f + 0.5f;
        tint = colour_lerp(0x7F808080, 0x7F103080, rr);
        { s32 cb = (tint >> 16) & 0xFF; s32 cg = (tint >> 8) & 0xFF; moby_set_colour(obj, tint & 0xFF, cg, cb); }
    }
    if (*(u8 **)(pvars + 0x6C) != 0 && hero_ground_carry_check() == 0) {
        vec_sub_ab(&p10, *(u8 **)(pvars + 0x6C) + 0x10, pvars + 0x80);
        *(q128_77C38 *)(pvars + 0x80) = *(q128_77C38 *)(*(u8 **)(pvars + 0x6C) + 0x10);
        vec_add_ab(obj + 0x10, obj + 0x10, &p10);
    }
    if (level > 0 && *(s16 *)(pvars + 0x26) > 0 && *(s32 *)(hero + 0x2850) < hero_max_health[0]) {
        holo_links_update(obj);
        draw_callback_add(holo_drain_update, obj);
    }
    rr = *(f32 *)(pvars + 0x18);
    a = *(f32 *)(obj + 0x2C);
    obj[0xA8] = 0xFF;
    *(f32 *)(obj + 0x2C) = rr * a;
    *(s32 *)(obj + 0x98) = *(s32 *)(*(u8 **)(obj + 0x24) + 0x10);
    moby_update_bounds(obj);
    *(f32 *)(obj + 0x2C) = a;
    *(s32 *)(obj + 0x98) = 0;
    return;
}
/* localdecomp:end func_L01_00377C38 */
