#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/hero/wrench_update.h"

/* localdecomp:start func_L01_003386E0 */
/* `wrench_update`: the wrench object's update (wrench_update, config/names.tsv): the swing's sweep
   points and hits, the sparks of the jump attack, and the thrown wrench's flight and return.
   No rac2 or rac4 twin; written from the retail assembly (Opus singletons, 2026-11-08).
   Build needs: "-mvu0-use-vf0-vf2 ... @ps2as" on this file (the VU0 helpers of include/vu0.h, the
   inline float constants, and the scalar globals Ps2EeAs reaches with lui because their .extern
   size comes after the first use) and its config/levels/divs_nops.txt row (0 1). The functions that
   followed it moved unchanged to L01_0033AC58.c, which keeps the old flags.
   What made the last differences go away: a fresh local per loop counter and per spark result,
   function-scope vectors s0..s7 (retail's 0x80 bytes of locals, the hit ball at s0 or s1 spills
   into the next one), the hero state read into the switch variable st (so the switch and both
   range tests keep their andi), and &s4/&s5/pv+0x40 written in place in the thrown state (GCSE
   makes the three spilled pointers in retail's order). */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef union { u8 b[0x2A00]; s16 h[0x1500]; u16 uh[0x1500]; s32 i[0xA80]; u32 u[0xA80]; f32 f[0xA80]; u8 *ptr[0xA80]; u128_t q[0x2A0]; } Hero;
typedef union { u8 b[0x100]; s8 c[0x100]; s16 h[0x80]; u16 uh[0x80]; s32 i[0x40]; u32 u[0x40]; f32 f[0x40]; u8 *ptr[0x40]; u128_t q[0x10]; } Obj;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct { u8 b[0x80]; } Snd80;
typedef struct { s32 w[11]; } Rec2C;
typedef struct { u8 b[0xF0]; } RecF0;

extern Hero hero;
extern u128_t hero_carried[];
extern Snd80 sound_slots_base[];
extern u8 item_weapon_rows[];
extern u8 wrench_attachment_enabled;
extern s32 game_mode_current;
extern s32 frame_counter;
extern Obj *coll_result[];
extern Obj *ball_touched_mobys[];
extern u8 *particle_type_textures[];
extern RecF0 weapon_table_l01[];
extern Rec2C hero_melee_attack_table[];
extern void wrench_trail_draw(void);

extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern Obj *moby_damage_record(Obj *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void set_vector_length_xy(void *, void *, f32);
extern f32 vec_length(void *);
extern s32 timer_tick(void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_between(f32, f32);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern Obj *moby_spawn(s32, s32);
extern void moby_remove(Obj *);
extern void moby_point_position(void *, s32, void *);
extern void moby_anim_cut(Obj *, s32, s32);
extern void moby_anim_blend(Obj *, s32, s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern f32 approach_float(void *, f32, f32);
extern s32 moby_is_class_500_to_540(Obj *);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern s32 ball_damage(void *, s32, f32, void *, void *);
extern s32 collision_hit_material(void);
extern void wrench_update_animation(Obj *);
extern s32 wrench_hit_sound(void);
extern s32 wrench_hit_blocked(void);
extern void wrench_spark_burst(void *, s32);
extern void wrench_sparks(Obj *);
extern void func_L01_003384B0(Obj *);
extern void wrench_line_shorten(void *);
extern void reticle_marker_add(s32, Obj *, u32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void draw_callback_add(void *, Obj *);
extern void damage_info_fill(void *, Obj *, s32, f32, void *);
extern void damage_queue_add(Obj *, Obj *, s32, void *, void *, f32);
extern s32 wrench_sweep_test(void *, void *, void *, void *, void *, void *, s32);
extern s32 func_L01_0044AEB8(Obj *);
extern void moby_rotate_angles(Obj *, f32, f32, f32);
extern void clear_moby_transform_history(void *);
extern void moby_attach_to_joint(void *, Obj *, s32, s32);
extern void moby_add_local_offset(void *, void *, f32, f32, f32);
extern void moby_follow_parent(Obj *, Obj *);
extern u8 *particle_spawn_smoke(void *, s32, void *, u32, s32, f32, f32, f32, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void gravity_up(void *, void *);
extern s32 anim_frame_crossed(f32);
extern s32 hero_play_sound(s32, s32);
extern void hero_anim_jump_next_step(s32);
extern void hero_raise_along_up(void *, void *, f32);

void wrench_update(Obj *wrench) {
    V4 s0, s1, s2, s3, s4, s5, s6, s7;
    Obj *pv;
    s32 i1, i2, i3, i4, i5, i6;

    pv = (Obj *)wrench->ptr[0x68 / 4];
    hero.b[0x121C] = 0;
    if (hero.i[0x1224 / 4] == 3) {
        return;
    }
    if (wrench_attachment_enabled != 0 && hero.ptr[0x28D0 / 4] == 0 && hero.b[0x25ED] == 0) {
        if (game_mode_current != 2 && hero.i[0x1228 / 4] != 0x7F) {
            Obj *o = moby_spawn(0x1B82, 0x630);
            hero.ptr[0x28D0 / 4] = (u8 *)o;
            if (o != 0) {
                moby_follow_parent(o, wrench);
            }
        }
    }
    if (hero.i[0x234 / 4] != 0) {
        if (hero.ptr[0x28CC / 4] == 0 && frame_counter != 0) {
            Obj *o = moby_spawn(0x47, 0x80);
            hero.ptr[0x28CC / 4] = (u8 *)o;
            if (o != 0) {
                moby_follow_parent(o, wrench);
                ((Obj *)hero.ptr[0x28CC / 4])->uh[0x34 / 2] |= 0x8000;
                moby_anim_cut((Obj *)hero.ptr[0x28CC / 4], 1, 0);
                ((Obj *)hero.ptr[0x28CC / 4])->uh[0x34 / 2] |= 2;
                moby_attach_to_joint(hero.ptr[0x25C0 / 4], (Obj *)hero.ptr[0x28CC / 4], 0xE, 0);
            }
        } else {
            moby_attach_to_joint(hero.ptr[0x25C0 / 4], (Obj *)hero.ptr[0x28CC / 4], 0xE, 0);
        }
    } else if (hero.ptr[0x28CC / 4] != 0) {
        moby_remove((Obj *)hero.ptr[0x28CC / 4]);
        hero.ptr[0x28CC / 4] = 0;
    }

    switch (wrench->b[0x20]) {
    /* State 0: the wrench is in the hero's hand. */
    case 0: {
        s32 can_hit;
        s32 hit;
        f32 yaw;
        f32 d;
        Rec2C *row;
        s32 st;

        wrench->ptr[0xB8 / 4] = hero.ptr[0x25C0 / 4];
        st = hero.i[0x25C4 / 4];
        if (st == 1 || st == 0x1D) {
            if (((Obj *)hero.ptr[0x25C0 / 4])->uh[0x34 / 2] & 1) {
                reticle_marker_add(0, wrench, 0xFF917267, 0, 0x25, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
        }
        if (hero.i[0x234 / 4] != 0) {
            s32 st2 = hero.i[0x25C4 / 4];

            if (st2 == 0x13 || st2 == 0x20 || st2 == 0x2A || st2 == 0x72 || st2 == 0x14) {
                {
                    u8 *r;
                    s32 n;
                    f32 s;
                    for (i1 = 0; i1 < 6; i1++) {
                        u32 c;
                        u8 *r;
                        moby_point_position(wrench, rand_int(2, 9), &s0);
                        s0.x += rand_range(-0.02f, 0.02f);
                        s0.y += rand_range(-0.02f, 0.02f);
                        s0.z += rand_range(-0.02f, 0.02f);
                        gravity_up(&wrench->q[1], &s1);
                        vec_scale(&s1, &s1, rand_range(0.5f, 1.0f) * 0.020000001f);
                        c = rand_int(0x40, 0x64) | 0x5F404000;
                        particle_spawn_sprite(&s0, &s1, (rand_int(2, 5) * 5 + 2) / 6, c, 1, 0x5F, 0, 84000.0f, 42000.0f, 0.0f, 0);
                    }
                    gravity_up(&wrench->q[1], &s1);
                    vec_scale(&s1, &s1, rand_range(0.4f, 1.0f) * 0.020000001f);
                    s0.x += rand_range(-0.02f, 0.02f);
                    s0.y += rand_range(-0.02f, 0.02f);
                    s0.z += rand_range(-0.02f, 0.02f);
                    n = rand_below(5) + 1;
                    s = rand_range(0.25f, 0.4f) * 210000.0f;
                    r = particle_spawn_smoke(&s0, n, &s1, rand_int(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, s);
                    if (r != 0) {
                        r[3] = 0x48;
                        *(s16 *)(r + 0xA) = 2;
                    }
                }
                if (hero.ptr[0x28CC / 4] != 0) {
                    {
                        u8 *r;
                        s32 n;
                        f32 s;
                        for (i2 = 0; i2 < 6; i2++) {
                            u32 c;
                            u8 *r;
                            moby_point_position(hero.ptr[0x28CC / 4], rand_int(2, 9), &s2);
                            s2.x += rand_range(-0.02f, 0.02f);
                            s2.y += rand_range(-0.02f, 0.02f);
                            s2.z += rand_range(-0.02f, 0.02f);
                            gravity_up(&wrench->q[1], &s3);
                            vec_scale(&s3, &s3, rand_range(0.5f, 1.0f) * 0.020000001f);
                            c = rand_int(0x40, 0x64) | 0x5F404000;
                            particle_spawn_sprite(&s2, &s3, (rand_int(2, 5) * 5 + 2) / 6, c, 1, 0x5F, 0, 84000.0f, 42000.0f, 0.0f, 0);
                        }
                        gravity_up(&wrench->q[1], &s3);
                        vec_scale(&s3, &s3, rand_range(0.4f, 1.0f) * 0.020000001f);
                        s2.x += rand_range(-0.02f, 0.02f);
                        s2.y += rand_range(-0.02f, 0.02f);
                        s2.z += rand_range(-0.02f, 0.02f);
                        n = rand_below(5) + 1;
                        s = rand_range(0.25f, 0.4f) * 210000.0f;
                        r = particle_spawn_smoke(&s2, n, &s3, rand_int(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, s);
                        if (r != 0) {
                            r[3] = 0x48;
                        }
                    }
                }
            } else {
                {
                    u8 *r;
                    s32 n;
                    f32 s;
                    for (i3 = 0; i3 < 8; i3++) {
                        u32 c;
                        u8 *r;
                        moby_point_position(wrench, rand_int(2, 9), &s0);
                        s0.x += rand_range(-0.02f, 0.02f);
                        s0.y += rand_range(-0.02f, 0.02f);
                        s0.z += rand_range(-0.02f, 0.02f);
                        gravity_up(&wrench->q[1], &s1);
                        vec_scale(&s1, &s1, rand_range(0.4f, 1.0f) * 0.020000001f);
                        if (rand_below(4) != 0) {
                            c = rand_int(0x40, 0x64) | 0x5F404000;
                        } else {
                            c = (rand_int(0x96, 0x64) << 16) | 0x5F002C2C;
                        }
                        r = particle_spawn_sprite(&s0, &s1, (rand_int(0xA, 0xF) * 5 + 2) / 6, c, 1, 0x4F, 0, 58800.0f, 27299.998f, 0.0f, 0);
                        if (r != 0) {
                            r[2] = *particle_type_textures[0x16C / 4];
                        }
                    }
                    gravity_up(&wrench->q[1], &s1);
                    vec_scale(&s1, &s1, rand_range(0.4f, 1.0f) * 0.020000001f);
                    s0.x += rand_range(-0.02f, 0.02f);
                    s0.y += rand_range(-0.02f, 0.02f);
                    s0.z += rand_range(-0.02f, 0.02f);
                    n = rand_below(5) + 1;
                    s = rand_range(0.25f, 0.4f) * 210000.0f;
                    r = particle_spawn_smoke(&s0, n, &s1, rand_int(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, s);
                    if (r != 0) {
                        r[3] = rand_below(2) != 0 ? 0x44 : 0x48;
                        *(s16 *)(r + 0xA) = 2;
                    }
                }
                if (hero.ptr[0x28CC / 4] != 0) {
                    {
                        u8 *r;
                        s32 n;
                        f32 s;
                        for (i4 = 0; i4 < 8; i4++) {
                            u32 c;
                            u8 *r;
                            moby_point_position(hero.ptr[0x28CC / 4], rand_int(2, 9), &s2);
                            s2.x += rand_range(-0.02f, 0.02f);
                            s2.y += rand_range(-0.02f, 0.02f);
                            s2.z += rand_range(-0.02f, 0.02f);
                            gravity_up(&wrench->q[1], &s3);
                            vec_scale(&s3, &s3, rand_range(0.4f, 1.0f) * 0.020000001f);
                            if (rand_below(4) != 0) {
                                c = rand_int(0x40, 0x64) | 0x5F404000;
                            } else {
                                c = (rand_int(0x96, 0x64) << 16) | 0x5F002C2C;
                            }
                            r = particle_spawn_sprite(&s2, &s3, (rand_int(0xA, 0xF) * 5 + 2) / 6, c, 1, 0x4F, 0, 58800.0f, 27299.998f, 0.0f, 0);
                            if (r != 0) {
                                r[2] = *particle_type_textures[0x16C / 4];
                            }
                        }
                        gravity_up(&wrench->q[1], &s3);
                        vec_scale(&s3, &s3, rand_range(0.4f, 1.0f) * 0.020000001f);
                        s2.x += rand_range(-0.02f, 0.02f);
                        s2.y += rand_range(-0.02f, 0.02f);
                        s2.z += rand_range(-0.02f, 0.02f);
                        n = rand_below(5) + 1;
                        s = rand_range(0.25f, 0.4f) * 210000.0f;
                        r = particle_spawn_smoke(&s2, n, &s3, rand_int(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, s);
                        if (r != 0) {
                            r[3] = rand_below(2) != 0 ? 0x44 : 0x48;
                            *(s16 *)(r + 0xA) = 2;
                        }
                    }
                }
            }
        }
        if (pv != 0 && pv->f[0x70 / 4] != 0.0f) {
            draw_callback_add(wrench_trail_draw, wrench);
        }
        wrench->u[0x78 / 4] = 0x80909090;
        wrench->uh[0x34 / 2] |= 0x10;
        st = wrench->b[0x43];
        switch ((u8)st) {
        case 0:
            break;
        case 0xE:
            if (wrench->b[0x60] & 2) {
                moby_anim_blend(wrench, 1, 0, 4);
            }
            return;
        default:
            if (hero.b[0x25EF] != 0) {
                if ((u8)(st - 0xF) >= 2) {
                    moby_anim_blend(wrench, 0xF, 0, 3);
                } else if ((wrench->b[0x60] & 2) && (u8)st == 0xF) {
                    moby_anim_blend(wrench, 0x10, 0, 4);
                }
                return;
            }
            if ((u8)(st - 0xF) < 2) {
                moby_anim_blend(wrench, 0xE, 0, 2);
                return;
            }
            break;
        }
        if (((wrench->b[0x60] & 2) || wrench->b[0x43] == 6) && hero.i[0x25C4 / 4] != 0x37
            && hero.i[0x25CC / 4] != 0x22 && wrench->b[0x43] != 1) {
            moby_anim_blend(wrench, 1, 0, 4);
        }
        wrench_update_animation(wrench);
        {
            s32 hs = hero.i[0x25C4 / 4];
            if (hs != 0x13 && hs != 0x20 && hs != 0x2A && hs != 0x72 && hs != 0x14) {
                if (wrench->b[0x43] >= 3) {
                    if (wrench->b[0x43] < 6) {
                        moby_anim_blend(wrench, 1, 0, 3);
                    }
                }
            }
        }
        {
            Obj *o = (Obj *)hero.ptr[0x25C0 / 4];
            if (o->b[0x43] != o->b[0x42] || o->b[0x41] - o->b[0x40] >= 3) {
                pv->uh[0x74 / 2]++;
            }
        }
        wrench->f[0x48 / 4] = hero.f[0xC00 / 4];
        row = &hero_melee_attack_table[hero.h[0xBDC / 2]];
        if (hero.i[0x25CC / 4] != 6 && hero.i[0x25C4 / 4] != 0x2A) {
            return;
        }
        can_hit = 1;
        if (hero.i[0xC0C / 4] != 0 || hero.f[0xC18 / 4] < (f32)row->w[0x1C / 4]
            || (f32)row->w[0x20 / 4] < hero.f[0xC18 / 4]) {
            can_hit = 0;
        }
        hit = 0;
        if (pv->h[0x7C / 2] != pv->h[0x74 / 2]) {
            u8 a = ((Obj *)hero.ptr[0x25C0 / 4])->b[0x42];
            if (a == ((Obj *)hero.ptr[0x25C0 / 4])->b[0x43]) {
                if (a == 0x17) {
                    s32 x = 0.0f <= hero.f[0xC18 / 4];
                    hit = x;
                } else if (a == 0x18) {
                    s32 x = 0.0f <= hero.f[0xC18 / 4];
                    hit = x;
                } else if (a == 0x19) {
                    s32 x = 12.0f <= hero.f[0xC18 / 4];
                    hit = x;
                } else if (a == 0x28) {
                    s32 x = 23.0f <= hero.f[0xC18 / 4];
                    hit = x;
                }
            }
        }
        if (hit) {
            pv->f[0x70 / 4] = 1.0f;
            pv->h[0x7C / 2] = pv->h[0x74 / 2];
        }
        d = 0.0f;
        hero.q[0xB70 / 16] = hero.q[0xB50 / 16];
        *(u128_t *)(hero.b + 0xB60) = *(u128_t *)(hero.b + 0xB40);
        yaw = hero.f[0x98 / 4];
        moby_point_position(wrench, 1, hero.b + 0xB50);
        moby_point_position(hero.ptr[0x25C0 / 4], 0, hero.b + 0xB40);
        if (hero.i[0x25C4 / 4] == 0x13 || hero.i[0x25C4 / 4] == 0x72 || hero.i[0x25C4 / 4] == 0x2A) {
            yaw = fast_atan2(hero.f[0xB50 / 4] - hero.f[0x80 / 4], hero.f[0xB54 / 4] - hero.f[0x84 / 4]);
            {
                if (hero_melee_attack_table[hero.h[0xBDC / 2]].w[1] == 1) {
                    yaw = angle_add(yaw, -1.5707964f);
                } else {
                    yaw = angle_add(yaw, 1.5707964f);
                }
            }
        }
        {
            s32 hs;

            vec_sub_ab(&s0, hero.b + 0xB50, hero.b + 0xB40);
            vec_set_length(&s0, &s0, vec_length(&s0) + 0.17f);
            if (hero.i[0x25CC / 4] != 0xF && (hs = hero.i[0x25C4 / 4]) != 0x72 && hs != 0x14) {
                d = angle_between(hero.f[0x98 / 4], fast_atan2(hero.f[0xB50 / 4] - hero.f[0x80 / 4], hero.f[0xB54 / 4] - hero.f[0x84 / 4]));
                if (d > 1.5707964f) {
                    can_hit = 0;
                }
                wrench_line_shorten(&s0);
            }
            vec_add_ba(hero.b + 0xB50, hero.b + 0xB40, &s0);
        }
        if (hero.i[0x25C4 / 4] != 0x2A && hero.i[0x25C4 / 4] != 0x72 && d < 1.2217305f
            && hero.i[0x1B8 / 4] >= 9) {
            f32 ang;

            *(u128_t *)&s0 = hero.q[0x80 / 16];
            s0.z += 0.5f;
            ang = fast_atan2(hero.f[0xB50 / 4] - hero.f[0x80 / 4], hero.f[0xB54 / 4] - hero.f[0x84 / 4]);
            *(u128_t *)&s1 = hero.q[0x80 / 16];
            s1.z += 0.5f;
            s2.x = fast_cos(ang) * 1.4f;
            s2.y = fast_sin(ang) * 1.4f;
            s2.z = 0.0f;
            wrench_line_shorten(&s2);
            vec_add_ab(&s1, &s1, &s2);
            if (hero.h[0xBDE / 2] == 0 && coll_line(&s0, &s1, 2, 0, 0) != 0 && collision_hit_material() != 0
                && (coll_result[0x18 / 4] == 0 || func_L01_0044AEB8(coll_result[0x18 / 4]) != 0)) {
                hero.h[0xBDE / 2] = 1;
                if (hero.i[0x1228 / 4] != 0x7F) {
                    moby_play_sound(2, 0, wrench);
                }
                wrench_sparks(wrench);
                if (coll_result[0x18 / 4] != 0) {
                    if (hero.b[0x25F4] == 0) {
                        s3.x = fast_cos(yaw);
                        s3.y = fast_sin(yaw);
                        s3.z = 0.0f;
                    } else {
                        *(u128_t *)&s3 = hero.q[0];
                    }
                    damage_queue_add(coll_result[0x18 / 4], wrench, 0x10000, &coll_result[0x20 / 4], &s3, 1.0f);
                }
            }
        }
        if (hero.i[0x25C4 / 4] == 0x14 && anim_frame_crossed(27.0f) != 0) {

            if (hero.i[0x1228 / 4] != 0x7F) {
                moby_play_sound(2, 0, wrench);
            }
            *(u128_t *)&s0 = hero.q[0xB50 / 16];
            *(u128_t *)&s1 = hero.q[0xB50 / 16];
            hero_raise_along_up(&s0, &s0, 0.7f);
            hero_raise_along_up(&s1, &s1, -0.9f);
            if (coll_line(&s0, &s1, 2, 0, 0) != 0) {
                wrench_sparks(wrench);
            }
        }
        if (!can_hit) {
            return;
        }
        {
            f32 radius;
            f32 k;
            RecF0 *weapon_row = &weapon_table_l01[item_weapon_rows[9]];
            f32 damage;

            k = 1.0f;
            damage = *(f32 *)&weapon_row->b[0x6C];
            if (hero.i[0x25C4 / 4] == 0x14) {
                damage = *(f32 *)&weapon_row->b[0x70];
                k = 1.55f;
            }
            if (hero.i[0x234 / 4] != 0) {
                damage *= 50.0f;
            }
            s3.x = fast_cos(yaw);
            s3.y = fast_sin(yaw);
            s3.z = 0.0f;
            if (hero.i[0x234 / 4] != 0) {
                damage_info_fill(&s0, wrench, 0x110000, damage, &s3);
            } else {
                damage_info_fill(&s0, wrench, 0x10000, damage, &s3);
            }
            set_vector_length_xy(&s0, &s0, k);
            s0.w = 5627.925f;
            ((u8 *)&s0)[0x19] = 1;
            ((u16 *)&s0)[0x1A / 2] = wrench->uh[0xAA / 2];
            s0.z = 1.0f;
            ((u8 *)&s0)[0x18] = 0;
            if (hero.b[0x25F4] != 0) {
                qzero(&s3);
                moby_add_local_offset(hero.ptr[0x25C0 / 4], &s3, 1.0f, 0.0f, 1.0f);
            }
            if (wrench_sweep_test(hero.b + 0xB40, hero.b + 0xB50, hero.b + 0xB60, hero.b + 0xB70, hero.ptr[0x25C0 / 4], &s0, 5) != 0
                && coll_result[0x18 / 4] != 0 && wrench_hit_blocked() == 0 && hero.h[0xBDE / 2] == 0) {
                if (coll_result[0x18 / 4] == 0 || (Obj *)coll_result[0x18 / 4]->ptr[0x24 / 4] == 0
                    || ((Obj *)coll_result[0x18 / 4]->ptr[0x24 / 4])->b[0x46] != 0x14) {
                    hero.h[0xBDE / 2] = 1;
                    if (hero.i[0x1228 / 4] != 0x7F) {
                        moby_play_sound(wrench_hit_sound(), 0, wrench);
                    }
                    wrench_sparks(wrench);
                }
            }
            vec_sub_ab(&s5, hero.b + 0xB50, hero.b + 0xB40);
            vec_set_length(&s5, &s5, vec_length(&s5) - 0.085f);
            vec_add_ab(&s4, &s5, hero.b + 0xB40);
            radius = 0.35f;
            if (hero.i[0x25CC / 4] == 0xF) {
                radius = 0.7f;
            }
            if (hero.i[0x25C4 / 4] == 0x14) {
                radius = 0.47f;
            }
            if (ball_damage(&s4, 0, radius, hero.ptr[0x25C0 / 4], &s0) != 0) {
                if ((ball_touched_mobys[0] == 0 || ball_touched_mobys[0]->ptr[0x24 / 4] == 0
                     || ((Obj *)ball_touched_mobys[0]->ptr[0x24 / 4])->b[0x46] != 0x12)
                    && wrench_hit_blocked() == 0 && hero.h[0xBDE / 2] == 0) {
                    hero.h[0xBDE / 2] = 1;
                    moby_play_sound(wrench_hit_sound(), 0, wrench);
                    wrench_sparks(wrench);
                }
            }
        }
        break;
    }
    /* States 10 and 11: thrown, flying out and returning. */
    case 10:
    case 11: {
        s32 reached;
        s32 close;
        s32 hit;
        f32 dist;
        f32 k;
        RecF0 *weapon_row;

        if (hero.i[0x234 / 4] != 0) {
            {
                u8 *r;
                s32 n;
                f32 s;
                for (i5 = 0; i5 < 8; i5++) {
                    u32 c;
                    u8 *r;
                    moby_point_position(wrench, rand_int(2, 9), &s0);
                    s0.x += rand_range(-0.02f, 0.02f);
                    s0.y += rand_range(-0.02f, 0.02f);
                    s0.z += rand_range(-0.02f, 0.02f);
                    gravity_up(&wrench->q[1], &s1);
                    vec_scale(&s1, &s1, rand_range(0.4f, 1.0f) * 0.020000001f);
                    if (rand_below(4) != 0) {
                        c = rand_int(0x40, 0x64) | 0x5F404000;
                    } else {
                        c = (rand_int(0x96, 0x64) << 16) | 0x5F002C2C;
                    }
                    r = particle_spawn_sprite(&s0, &s1, (rand_int(0xA, 0xF) * 5 + 2) / 6, c, 1, 0x4F, 0, 58800.0f, 27299.998f, 0.0f, 0);
                    if (r != 0) {
                        r[2] = *particle_type_textures[0x16C / 4];
                    }
                }
                gravity_up(&wrench->q[1], &s1);
                vec_scale(&s1, &s1, rand_range(0.4f, 1.0f) * 0.020000001f);
                s0.x += rand_range(-0.02f, 0.02f);
                s0.y += rand_range(-0.02f, 0.02f);
                s0.z += rand_range(-0.02f, 0.02f);
                n = rand_below(5) + 1;
                s = rand_range(0.25f, 0.4f) * 210000.0f;
                r = particle_spawn_smoke(&s0, n, &s1, rand_int(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, s);
                if (r != 0) {
                    r[3] = rand_below(2) != 0 ? 0x44 : 0x48;
                    *(s16 *)(r + 0xA) = 2;
                }
            }
            if (hero.ptr[0x28CC / 4] != 0) {
                {
                    u8 *r;
                    s32 n;
                    f32 s;
                    for (i6 = 0; i6 < 8; i6++) {
                        u32 c;
                        u8 *r;
                        moby_point_position(hero.ptr[0x28CC / 4], rand_int(2, 9), &s2);
                        s2.x += rand_range(-0.02f, 0.02f);
                        s2.y += rand_range(-0.02f, 0.02f);
                        s2.z += rand_range(-0.02f, 0.02f);
                        gravity_up(&wrench->q[1], &s3);
                        vec_scale(&s3, &s3, rand_range(0.4f, 1.0f) * 0.020000001f);
                        if (rand_below(4) != 0) {
                            c = rand_int(0x40, 0x64) | 0x5F404000;
                        } else {
                            c = (rand_int(0x96, 0x64) << 16) | 0x5F002C2C;
                        }
                        r = particle_spawn_sprite(&s2, &s3, (rand_int(0xA, 0xF) * 5 + 2) / 6, c, 1, 0x4F, 0, 58800.0f, 27299.998f, 0.0f, 0);
                        if (r != 0) {
                            r[2] = *particle_type_textures[0x16C / 4];
                        }
                    }
                    gravity_up(&wrench->q[1], &s3);
                    vec_scale(&s3, &s3, rand_range(0.4f, 1.0f) * 0.020000001f);
                    s2.x += rand_range(-0.02f, 0.02f);
                    s2.y += rand_range(-0.02f, 0.02f);
                    s2.z += rand_range(-0.02f, 0.02f);
                    n = rand_below(5) + 1;
                    s = rand_range(0.25f, 0.4f) * 210000.0f;
                    r = particle_spawn_smoke(&s2, n, &s3, rand_int(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, s);
                    if (r != 0) {
                        r[3] = rand_below(2) != 0 ? 0x44 : 0x48;
                        *(s16 *)(r + 0xA) = 2;
                    }
                }
            }
        }
        wrench->ptr[0xB8 / 4] = hero.ptr[0x25C0 / 4];
        hero.b[0x121C] = 2;
        if (wrench->b[0x20] == 10) {
            s32 id = hero.i[0x2790 / 4];
            Snd80 *e;
            if (id == -1 || (e = &sound_slots_base[id], *(u8 **)&e->b[0xDC] != hero.ptr[0x25C0 / 4]) || e->b[0xD0] == 0) {
                hero.i[0x2790 / 4] = moby_play_sound(0xB, 4, hero.ptr[0x25C0 / 4]);
            }
        }
        moby_rotate_angles(wrench, 0.0f, 0.0f, 0.48869219f);
        if (hero.h[0xBDE / 2] != 0 && timer_tick(&pv->b[0x6C]) != 0) {
            hero.h[0xBDE / 2] = 0;
        }
        if (hero.b[0x25F4] == 0) {
            f32 g = raycast_down_height_front(&wrench->q[1], 0, 0, 0.5f);
            f32 y = wrench->f[0x18 / 4];
            if (y - g < 0.8f) {
                g += 0.55f;
                if (y < g) {
                    approach_float(&wrench->f[0x18 / 4], g, 0.080000006f);
                } else {
                    approach_float(&wrench->f[0x18 / 4], g, 0.020000001f);
                }
            }
        }
        *(u128_t *)&s0 = wrench->q[1];
        if (wrench->b[0x20] == 10) {
            *(u128_t *)&s1 = hero_carried[0];
            vec_scale(&s1, &s1, 0.98f);
            vec_add_ba(&wrench->q[1], &wrench->q[1], &s1);
            vec_set_length(&s1, &pv->q[4], pv->f[0x60 / 4]);
            vec_add_ab(&wrench->q[1], &wrench->q[1], &s1);
            pv->f[0x64 / 4] += 0.00136f;
            approach_float(&pv->f[0x60 / 4], 0.0f, pv->f[0x64 / 4]);
            if (pv->f[0x60 / 4] == 0.0f) {
                wrench->b[0x20] = 11;
            }
        } else {
            reached = 0;
            *(u128_t *)&s1 = hero_carried[0];
            vec_scale(&s1, &s1, 0.98f);
            vec_add_ba(&wrench->q[1], &wrench->q[1], &s1);
            func_L01_003384B0(wrench);
            vec_sub_ab(&s1, (u8 *)hero_carried + 0x1090, &wrench->q[1]);
            pv->f[0x64 / 4] += 0.00036f;
            pv->f[0x60 / 4] += pv->f[0x64 / 4];
            dist = vec_length(&s1);
            if (dist / pv->f[0x60 / 4] < 4.0f && wrench->b[0x43] != 1) {
                moby_anim_blend(wrench, 1, 0, 4);
            }
            if (dist <= pv->f[0x60 / 4]) {
                pv->f[0x60 / 4] = dist;
                reached = 1;
            }
            vec_set_length(&s1, &s1, pv->f[0x60 / 4]);
            vec_add_ab(&wrench->q[1], &wrench->q[1], &s1);
            if (dist / pv->f[0x60 / 4] < 3.0f && hero.i[0xC20 / 4] != -1) {
                s32 id;
                Snd80 *e;
                hero_anim_jump_next_step(2);
                hero.i[0xC24 / 4] = 0x1A;
                id = hero.i[0x2790 / 4];
                if (id != -1 && (e = &sound_slots_base[id], *(u8 **)&e->b[0xDC] == hero.ptr[0x25C0 / 4]) && e->b[0xD0] != 0) {
                    sound_stop(id);
                }
                hero.i[0x2790 / 4] = -1;
            }
            close = 0;
            if (hero.i[0x25C4 / 4] == 0x31 || hero.i[0x25C4 / 4] == 0x65 || dist > 32.0f) {
                close = 1;
            }
            if (reached || close) {
                s32 id;
                Snd80 *e;
                if (!close) {
                    hero_play_sound(5, 0);
                }
                id = hero.i[0x2790 / 4];
                if (id != -1 && (e = &sound_slots_base[id], *(u8 **)&e->b[0xDC] == hero.ptr[0x25C0 / 4]) && e->b[0xD0] != 0) {
                    sound_stop(id);
                }
                hero.i[0x2790 / 4] = -1;
                clear_moby_transform_history(hero.b + 0x1CE0);
                hero.b[0x121A] = 0;
                wrench->b[0x20] = 0;
            }
        }
        hit = 0;
        if (coll_line(&s0, &wrench->q[1], 2, 0, 0) != 0 && collision_hit_material() != 0) {
            if (coll_result[0x18 / 4] == 0 || moby_is_class_500_to_540(coll_result[0x18 / 4]) == 0) {
                hit = ((s32 *)coll_result)[0x1C / 4] != 0;
            }
        }
        if (hit || pv->h[0x76 / 2] != 0) {
            pv->h[0x76 / 2] = 0;
            if (hero.h[0xBDE / 2] == 0) {
                pv->i[0x6C / 4] = 0x19;
                hero.h[0xBDE / 2] = 1;
                moby_play_sound(2, 0, wrench);
            }
            if (wrench->b[0x20] == 10) {
                wrench_sparks(wrench);
                pv->f[0x60 / 4] *= 0.5f;
                wrench->b[0x20] = 11;
            }
        }
        k = 1.2f;
        if (wrench->b[0x20] == 11) {
            k = -0.37f;
        }
        vec_set_length(&s4, &pv->q[4], k);
        weapon_row = &weapon_table_l01[item_weapon_rows[9]];
        {
            f32 damage = *(f32 *)&weapon_row->b[0x6C];
            if (hero.i[0x234 / 4] != 0) {
                damage_info_fill(&s1, wrench, 0x110000, damage * 50.0f, &s4);
            } else {
                damage_info_fill(&s1, wrench, 0x10000, damage, &s4);
            }
        }
        s1.z = 1.0f;
        if (hero.b[0x25F4] != 0) {
            qzero(&s1);
            moby_add_local_offset(hero.ptr[0x25C0 / 4], &s1, k, 0.0f, 1.0f);
        }
        ((u8 *)&s1)[0x19] = 1;
        s1.w = 5627.925f;
        ((u16 *)&s1)[0x1A / 2] = hero.uh[0xBEC / 2] + 1;
        ((u8 *)&s1)[0x18] = 0;
        moby_point_position(wrench, 1, &s5);
        if (ball_damage(&s5, 0, 0.4f, hero.ptr[0x25C0 / 4], &s1) != 0
            || (moby_point_position(wrench, 0, &s5), ball_damage(&s5, 0, 0.4f, hero.ptr[0x25C0 / 4], &s1) != 0)) {
            if (hero.h[0xBDE / 2] == 0 && coll_result[0x18 / 4] != 0
                && (coll_result[0x18 / 4]->ptr[0x24 / 4] == 0 || ((Obj *)coll_result[0x18 / 4]->ptr[0x24 / 4])->b[0x46] != 0x14)) {
                Obj *q = moby_damage_record(coll_result[0x18 / 4]);
                if (q == 0 || q->h[0x1C / 2] == 0 || (Obj *)q->ptr[0x18 / 4] != wrench) {
                    *(u128_t *)&s7 = coll_result[0x18 / 4]->q[1];
                    math_lerp_vec4(&s6, &s5, &s7, 0.5f);
                    wrench_spark_burst(&s6, 5);
                    pv->i[0x6C / 4] = 0x19;
                    hero.h[0xBDE / 2] = 1;
                    moby_play_sound(wrench_hit_sound(), 0, wrench);
                }
            }
        }
        break;
    }
    }
}
/* localdecomp:end func_L01_003386E0 */
