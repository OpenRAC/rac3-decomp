#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00522328 (src/levels/shared/L39_00522328.c) */
typedef int u128_t __attribute__((mode(TI)));
extern void func_00388830(void *, void *, f32);

/* localdecomp:start func_L39_00521E88 */
#include "vu0.h"

typedef union LavaScrambleBuffer {
    u8 b[8];
    u32 w[2];
} LavaScrambleBuffer;

typedef struct LavaWeaponRow {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0x30 - 0x22];
    f32 f30;
    u8 pad34[0x80 - 0x34];
} LavaWeaponRow;

typedef struct LavaSprayDamage {
    vu0_v4 pos;
    u8 pad10[0x18 - 0x10];
    u8 b18;
    u8 b19;
    s16 h1A;
    u8 pad1C[4];
    s32 w20;
} LavaSprayDamage;

typedef struct LavaStreamEntry {
    u8 pad0[0x30];
    s32 w30;
    s32 w34;
    s32 w38;
    s32 w3C;
} LavaStreamEntry;

typedef struct LavaSoundSlot {
    u8 pad0[0xD0];
    u8 bD0;
    u8 padD1[0xDC - 0xD1];
    u8 *pDC;
} LavaSoundSlot;

extern u8 lava_splat_buffers_mp_us[];
extern u8 D_L39_00387340[];
extern u8 lava_stream_point_buffers_mp_us[];
extern u8 mp_sound_state_us[];
extern u8 *mp_player_objects_us[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CF20, 32");
extern LavaWeaponRow mp_weapon_table_us[];
extern u8 *coll_query_moby_list_us[];
extern u8 hero_value_decode_table_us[];
extern s32 frame_count_mp_us;
extern f32 D_L39_0024AAD0_00521E88;
extern f32 lava_stream_lod_mid_dist_mp_us;
extern f32 D_L39_0024AAD8_00521E88;
extern f32 lava_stream_view_dist_mp_us;
extern f32 D_L39_0024AAE0_00521E88;
extern f32 lava_stream_wobble_y_mp_us;
extern f32 lava_stream_wobble_z_mp_us;
__asm__(".extern D_L39_0024AAD0_00521E88, 4");
__asm__(".extern D_L39_0024AAD4, 4");
__asm__(".extern D_L39_0024AAD8_00521E88, 4");
__asm__(".extern D_L39_0024AADC, 4");
__asm__(".extern D_L39_0024AAE0_00521E88, 4");
__asm__(".extern D_L39_0024AAE4, 4");
__asm__(".extern D_L39_0024AAE8, 4");

extern s32 func_00388398(void *);
extern void projectile_curve_release(s32);
extern void mp_player_find_by_moby(u8 *, u8 **);
extern s32 hero_camera_option_active_mp_us(void *);
extern s32 pulse_color_step_us(f32, f32 *, s32 *, s32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void sound_stop_mp(s32);
extern void func_003BDA38(void *, s32, void *);
extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
extern s32 gadget_event_take(void *, s32, s32, s32);
extern s32 gadget_event_firing_active(void *, s32);
extern s32 hero_ammo_mp(u8 *, s32);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern void hero_fire_anim_start_mp(void *, s32);
extern s32 sound_slot_is_playing_mp(s32, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void player_moby_lists_coll_on(s32);
extern s32 func_003CF790(void *, s32, void *, s32, f32);
extern void player_moby_lists_coll_off(void);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern void hero_fire_anim_stop_mp(void *);
extern void func_003888C8(void *, void *, void *);
extern void mp_hero_target_apply(u8 *);
extern void aim_at_target(void *, void *, void *, f32);
extern f32 func_00388800(void *, void *);
extern void func_003886C0(void *, void *, void *, f32);
extern f32 func_00388978(f32);
extern void func_00389158(void *, void *, void *, f32);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void lava_l39_stream_update(void *, s32);
extern void lava_stream_tail_drips_us(char *object);
extern void lava_splats_update_us(void *);
extern void draw_callback_add(void *, void *);
extern void lava_gun_draw(char *obj);
extern void lava_stream_add_point(void *obj, u128_t *p1, u128_t *p2, s32 arg);

static __inline__ u32 Dec_00522328(u8 *q, LavaScrambleBuffer *buf) {
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf->b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf->w[0] ^ (u32)q;
    b = buf->w[1] ^ a;
    buf->w[0] = a;
    buf->w[1] = b;
    return b;
}

static __inline__ s32 DecEq_00522328(u8 *q, LavaScrambleBuffer *buf, u32 v) {
    return Dec_00522328(q, buf) == v;
}

static __inline__ LavaWeaponRow *Weap_00522328(s32 i) {
    return &mp_weapon_table_us[i];
}

void lava_l39_gun_update(u8 *obj)
{
    vu0_v4 v0;
    union {
        vu0_v4 v;
        LavaScrambleBuffer buf;
    } tmp;
    f32 dist;
    u8 *st;
    u8 *g;
    s32 i = 0;
    s32 state;
    s32 h;
    s32 lvl;

    st = *(u8 **)(obj + 0x68);
    g = *(u8 **)(st + 0x2C);
    func_00388398(st + 0x28);
    if (g != 0 && *(s32 *)(g + 0x474) == 3) {
        for (; i < 0x23; i++) {
            u8 *e = *(u8 **)(st + 0x5C) + (i << 6);
            if (*(s32 *)(e + 0x38) >= 0) {
                projectile_curve_release(*(s32 *)(e + 0x38));
                *(s32 *)(e + 0x38) = -1;
            }
        }
    }
    if (obj[0x20] == 0) {
        mp_player_find_by_moby(obj, (u8 **)(st + 0x2C));
        g = *(u8 **)(st + 0x2C);
        *(u8 **)(st + 0x60) = lava_splat_buffers_mp_us + *(s32 *)(g + 0x2544) * 0x33E0;
        *(u8 **)(st + 0x58) = D_L39_00387340 + *(s32 *)(g + 0x2544) * 0x1F40;
        *(u8 **)(st + 0x5C) = lava_stream_point_buffers_mp_us + *(s32 *)(g + 0x2544) * 0x8C0;
        for (i = 0; i < 0x7D; i++) {
            (*(LavaStreamEntry **)(st + 0x58))[i].w30 = 1;
        }
        for (i = 0; i < 10; i++) {
            *(s32 *)(*(u8 **)(st + 0x60) + i * 0x530 + 0x514) = 0;
        }
        for (i = 0; i < 0x23; i++) {
            (*(LavaStreamEntry **)(st + 0x5C))[i].w38 = -1;
        }
        *(s32 *)(st + 0x24) = 0;
        *(s32 *)(st + 0x38) = 0;
        *(s32 *)(st + 0x30) = 0;
        *(s32 *)(st + 0x34) = 0;
        *(s32 *)(st + 0x44) = 0;
        *(s32 *)(st + 0x40) = 0;
        *(s32 *)(st + 0x48) = 0;
        *(s32 *)(st + 0x4C) = 0;
        *(s32 *)(st + 0x54) = 0;
        obj[0x20] = 1;
        *(s32 *)(st + 0x20) = -1;
    }
    if (hero_camera_option_active_mp_us(g) != 0) {
        s32 c = pulse_color_step_us(150.0f, (f32 *)(g + 0x1338), (s32 *)(g + 0x133C), *(f32 *)(g + 0x1250) >= 1.0f);
        if (g[0x1A14] != 0) {
            reticle_marker_add(g[0x24C9], obj, c, 0, 0x21, -1, 4, 0.8f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    }
    if (g != 0 && *(s32 *)(g + 0x474) == 3) {
        h = *(s32 *)(st + 0x20);
        if (h != -1 && ((LavaSoundSlot *)(mp_sound_state_us + (h << 7)))->pDC == obj && ((LavaSoundSlot *)(mp_sound_state_us + (h << 7)))->bD0 != 0) {
            sound_stop_mp(h);
        }
        *(s32 *)(st + 0x20) = -1;
        return;
    }
    func_003BDA38(obj, 0, st);
    if (obj[0x42] == obj[0x43] && (obj[0x60] & 2)) {
        moby_anim_blend_flags(obj, 1, 0, 2, 0);
    }
    state = gadget_event_take(g + 0x1A40, 0, 1, 0);
    if (g != 0 && (u8)gadget_event_firing_active(g + 0x1A40, 0) != 0 && hero_ammo_mp(g, -1) != 0 &&
            (*(unsigned long *)(g + 0x1A08) & 0xFFFF000000UL) == 0) {
            s32 n;
            s32 j;
            game_spring((f32 *)(st + 0x40), (f32 *)(st + 0x44), 10.0f, 0.0075f, 0.002f, 10.0f);
            hero_fire_anim_start_mp(g, -1);
            if (sound_slot_is_playing_mp((s32)obj, *(s32 *)(st + 0x20)) == 0) {
                *(s32 *)(st + 0x20) = moby_play_sound_mp(0, 4, obj);
            }
            if (obj[0x43] != 2) {
                func_003BE4F0(obj, 2, 0, 0);
            }
            {
                s32 id = *(s32 *)(g + 0x2544);
                u8 *p = mp_player_objects_us[id];
                id = p != 0 ? *(s32 *)(p + 0x2548) : -1;
                player_moby_lists_coll_on(id);
            }
            n = func_003CF790(st, 0x10, obj, 0, 0.5f);
            player_moby_lists_coll_off();
            for (j = 0; j < n; j++) {
                if (coll_query_moby_list_us[j] == *(u8 **)(g + 0x2524)) {
                    continue;
                }
            {
                LavaSprayDamage hit;
                LavaWeaponRow *ent;

                vec_sub_ab(&tmp.v, coll_query_moby_list_us[j] + 0x10, obj + 0x10);
                func_00388830(&tmp.v, &tmp.v, 1.0f);
                func_00388830(&hit, &hit, 1.0f);
                if (hero_weapon_upgraded_mp(g, 7)) {
                    ent = &mp_weapon_table_us[Weap_00522328(7)->b21];
                } else {
                    ent = Weap_00522328(7);
                }
                damage_info_fill(&hit, obj, 0x1110001, ent->f30, &tmp.v);
                hit.pos = tmp.v;
                hit.pos.w = 5627.925f;
                hit.w20 = 1;
                hit.b18 = 9;
                hit.b19 = 1;
                hit.h1A = *(s16 *)(coll_query_moby_list_us[j] + 0xAA);
                damage_queue(coll_query_moby_list_us[j], &hit);
                if (*(s32 *)(st + 0x28) <= 0) {
                    moby_play_sound_mp(1, 0, obj);
                    *(s32 *)(st + 0x28) = 6;
                }
            }
            }
        } else if (g != 0) {
            h = *(s32 *)(st + 0x20);
            if (h != -1 && ((LavaSoundSlot *)(mp_sound_state_us + (h << 7)))->pDC == obj && ((LavaSoundSlot *)(mp_sound_state_us + (h << 7)))->bD0 != 0) {
                sound_stop_mp(h);
            }
            *(s32 *)(st + 0x20) = -1;
            if (state == 4) {
                moby_play_sound_mp(2, 0, obj);
            }
            if (g[0x1A0B] != 0) {
                *(f32 *)(st + 0x40) = 0.0f;
            } else {
                game_spring((f32 *)(st + 0x40), (f32 *)(st + 0x44), 0.0f, 0.06f, 0.01f, 0.125f);
            }
            hero_fire_anim_stop_mp(g);
        }
    if (g != 0 && DecEq_00522328(g + 0x19E4, &tmp.buf, 1)) {
        (*(void (**)(void *, s32, s32, s32, s32))(*(u8 **)(g + 0x14) + 0x34))(g, 0x1D, 1, 0, 1);
    }
    func_003BDA38(obj, 0, st);
    qzero(&v0);
    v0.y = -1.0f;
    func_003888C8(&v0, &v0, obj + 0xC0);
    v0.z += 0.02f;
    func_00388830(&v0, &v0, *(f32 *)(st + 0x40) * 0.05f);
    if (g != 0) {
        *(u8 **)(g + 0x1078) = 0;
        if (g[0x1A14] == 0) {
            mp_hero_target_apply(g);
            if (*(u8 **)(g + 0x1078) != 0) {
                *(f32 *)(g + 0x1250) = 0.95f;
            }
        } else if (g[0x1A08] == 0 && *(s32 *)(g + 0x1310) != 0 && *(f32 *)(g + 0x1250) > 0.9f) {
            *(s32 *)(g + 0x1078) = *(s32 *)(g + 0x122C);
        }
        if (g != 0 && *(u8 **)(g + 0x1078) != 0) {
            f32 r;
            aim_at_target(*(u8 **)(g + 0x1078), st, &tmp.v, *(f32 *)(st + 0x40) * 0.05f);
            r = func_00388800(*(u8 **)(g + 0x1078) + 0x10, st);
            tmp.v.z += D_L39_0024AAE0_00521E88 * 0.016666668f * r * r;
            func_003886C0(&v0, &v0, &tmp.v, (*(f32 *)(g + 0x1250) - 0.9f) / 0.100000024f);
        }
    }
    {
        vu0_v4 off;
        f32 a;
        f32 b;

        *(u128_t *)&off = 0;
        a = (f32)(frame_count_mp_us % 37) / 37.0f * 6.28318f - 3.14159f;
        b = (f32)(frame_count_mp_us % 45) / 45.0f * 6.28318f - 3.14159f;
        off.y = func_00388978(a) * lava_stream_wobble_y_mp_us;
        off.z = func_00388978(b) * lava_stream_wobble_z_mp_us;
        tmp.v = off;
    }
    func_003888C8(&tmp.v, &tmp.v, obj + 0xC0);
    vec_add_ab(&v0, &v0, &tmp.v);
    *(u128_t *)(st + 0x10) = *(u128_t *)st;
    if (g != 0) {
        if (Dec_00522328(g + 0x19E4, &tmp.buf) != 0) {
            func_00389158(&v0, &v0, *(u8 **)(g + 0x2524) + 0xD0, -0.09817477f);
        }
    }
    if (*(f32 *)(st + 0x40) != 0.0f) {
        lava_stream_add_point(obj, (u128_t *)st, (u128_t *)&v0, 0x28);
    }
    *(f32 *)(st + 0x48) -= 0.1f;
    if (*(f32 *)(st + 0x48) <= -8.0f) {
        *(f32 *)(st + 0x48) += 8.0f;
    }
    *(f32 *)(st + 0x4C) -= 0.025f;
    if (*(f32 *)(st + 0x4C) <= -8.0f) {
        *(f32 *)(st + 0x4C) += 8.0f;
    }
    lvl = 4;
    if (*(f32 *)(st + 0x40) != 0.0f) {
        tmp.v = *(vu0_v4 *)(obj + 0x10);
        tmp.v.w = 1.0f;
        if (sphere_in_view_mp(&tmp.v, (s32)&dist, lava_stream_view_dist_mp_us) != -1) {
            if (dist < D_L39_0024AAD0_00521E88 * D_L39_0024AAD0_00521E88) {
                lvl = 0;
            } else if (dist < lava_stream_lod_mid_dist_mp_us * lava_stream_lod_mid_dist_mp_us) {
                lvl = 1;
            } else if (dist < D_L39_0024AAD8_00521E88 * D_L39_0024AAD8_00521E88) {
                lvl = 2;
            } else {
                lvl = 3;
            }
        }
        lava_l39_stream_update(obj, lvl);
        if (lvl < 4) {
            lava_stream_tail_drips_us((char *)obj);
        }
    } else {
        *(s32 *)(st + 0x34) = 0;
        *(s32 *)(st + 0x24) = 0;
        *(s32 *)(st + 0x38) = 0;
        *(s32 *)(st + 0x30) = 0;
    }
    lava_splats_update_us(obj);
    tmp.v = *(vu0_v4 *)(obj + 0x10);
    tmp.v.w = 25.0f;
    if (sphere_in_view_mp(&tmp.v, 0, 96.0f) >= 0) {
        draw_callback_add(lava_gun_draw, obj);
    }
}
/* localdecomp:end func_L39_00521E88 */
