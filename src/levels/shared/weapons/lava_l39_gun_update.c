#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t v0, v1, v2;
    u128_t matrix[3];
} DomeBlastOrientation;

typedef struct __attribute__((packed)) { s32 values[2]; } Pair;

/* declared by functions of L39_0051F740.c, which this file was cut from */
extern void vec_set_length(void *, void *, f32);

/* localdecomp:start func_L39_00522328 */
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

extern u8 lava_splat_buffers_mp[];
extern u8 D_L39_00387240[];
extern u8 lava_stream_point_buffers_mp[];
extern u8 mp_sound_state[];
extern u8 *mp_player_objects[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20, 32");
extern LavaWeaponRow mp_weapon_table[];
extern u8 *coll_query_moby_list[];
extern u8 hero_value_decode_table[];
extern s32 frame_count_mp;
extern f32 lava_stream_lod_near_dist_mp;
extern f32 lava_stream_lod_mid_dist_mp;
extern f32 lava_stream_lod_far_dist_mp;
extern f32 lava_stream_view_dist_mp;
extern f32 lava_stream_aim_lift_scale_mp;
extern f32 lava_stream_wobble_y_mp;
extern f32 lava_stream_wobble_z_mp;
__asm__(".extern D_L39_0024A9C0, 4");
__asm__(".extern D_L39_0024A9C4, 4");
__asm__(".extern D_L39_0024A9C8, 4");
__asm__(".extern D_L39_0024A9CC, 4");
__asm__(".extern D_L39_0024A9D0, 4");
__asm__(".extern D_L39_0024A9D4, 4");
__asm__(".extern D_L39_0024A9D8, 4");

extern s32 timer_tick(void *);
extern void projectile_curve_release(s32);
extern void mp_player_find_by_moby(u8 *, u8 **);
extern s32 hero_camera_option_active_mp(void *);
extern s32 pulse_color_step(f32, f32 *, s32 *, s32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void sound_stop_mp(s32);
extern void moby_point_position(void *, s32, void *);
extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
extern s32 gadget_event_take(void *, s32, s32, s32);
extern s32 gadget_event_firing_active(void *, s32);
extern s32 hero_ammo_mp(u8 *, s32);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern void hero_fire_anim_start_mp(void *, s32);
extern s32 sound_slot_is_playing_mp(s32, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void player_moby_lists_coll_on(s32);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern void player_moby_lists_coll_off(void);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern void hero_fire_anim_stop_mp(void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void mp_hero_target_apply(u8 *);
extern void aim_at_target(void *, void *, void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern void vec3_lerp(void *, void *, void *, f32);
extern f32 fast_sin(f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void lava_l39_stream_update(void *, s32);
extern void lava_stream_tail_drips(char *object);
extern void lava_splats_update(void *);
extern void draw_callback_add(void *, void *);
extern void lava_gun_draw(char *obj);
extern void lava_stream_add_point(void *obj, u128_t *p1, u128_t *p2, s32 arg);

/* Decodes the scrambled 32-bit value kept at scrambled: the byte there and its address select
   eight table bytes, gathered into work and unmasked with XOR. Returns 0 when the byte is 0. */
static __inline__ u32 Dec_00522328(u8 *scrambled, LavaScrambleBuffer *work) {
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*scrambled == 0) {
        return 0;
    }
    n = *scrambled;
    k = ((u32)scrambled - n) & 7;
    m = n + 1;
    d = work->b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = work->w[0] ^ (u32)scrambled;
    b = work->w[1] ^ a;
    work->w[0] = a;
    work->w[1] = b;
    return b;
}

/* Returns 1 when the scrambled value at scrambled decodes to value. */
static __inline__ s32 DecEq_00522328(u8 *scrambled, LavaScrambleBuffer *work, u32 value) {
    return Dec_00522328(scrambled, work) == value;
}

/* Returns the entry for weapon_id in the weapon table `mp_weapon_table`. */
static __inline__ LavaWeaponRow *Weap_00522328(s32 weapon_id) {
    return &mp_weapon_table[weapon_id];
}

/* Per-frame update of the held moby of multiplayer weapon 7, probably the Lava Gun. It sets up
   the owner's effect buffers on the first frame; while fire is held it builds up the spray
   strength, damages nearby mobys and adds a point to the stream; otherwise the spray dies down.
   It then moves the stream shots and splats and queues the draw callback when in view. */
void lava_l39_gun_update(u8 *moby)
{
    vu0_v4 shot_vel;
    union {
        vu0_v4 v;
        LavaScrambleBuffer buf;
    } tmp;
    f32 view_dist;
    u8 *data;
    u8 *player;
    s32 i = 0;
    s32 state;
    s32 sound_slot;
    s32 detail;

    data = *(u8 **)(moby + 0x68);
    player = *(u8 **)(data + 0x2C);
    timer_tick(data + 0x28);
    if (player != 0 && *(s32 *)(player + 0x474) == 3) {
        for (; i < 0x23; i++) {
            u8 *e = *(u8 **)(data + 0x5C) + (i << 6);
            if (*(s32 *)(e + 0x38) >= 0) {
                projectile_curve_release(*(s32 *)(e + 0x38));
                *(s32 *)(e + 0x38) = -1;
            }
        }
    }
    if (moby[0x20] == 0) {
        mp_player_find_by_moby(moby, (u8 **)(data + 0x2C));
        player = *(u8 **)(data + 0x2C);
        *(u8 **)(data + 0x60) = lava_splat_buffers_mp + *(s32 *)(player + 0x2544) * 0x33E0;
        *(u8 **)(data + 0x58) = D_L39_00387240 + *(s32 *)(player + 0x2544) * 0x1F40;
        *(u8 **)(data + 0x5C) = lava_stream_point_buffers_mp + *(s32 *)(player + 0x2544) * 0x8C0;
        for (i = 0; i < 0x7D; i++) {
            (*(LavaStreamEntry **)(data + 0x58))[i].w30 = 1;
        }
        for (i = 0; i < 10; i++) {
            *(s32 *)(*(u8 **)(data + 0x60) + i * 0x530 + 0x514) = 0;
        }
        for (i = 0; i < 0x23; i++) {
            (*(LavaStreamEntry **)(data + 0x5C))[i].w38 = -1;
        }
        *(s32 *)(data + 0x24) = 0;
        *(s32 *)(data + 0x38) = 0;
        *(s32 *)(data + 0x30) = 0;
        *(s32 *)(data + 0x34) = 0;
        *(s32 *)(data + 0x44) = 0;
        *(s32 *)(data + 0x40) = 0;
        *(s32 *)(data + 0x48) = 0;
        *(s32 *)(data + 0x4C) = 0;
        *(s32 *)(data + 0x54) = 0;
        moby[0x20] = 1;
        *(s32 *)(data + 0x20) = -1;
    }
    if (hero_camera_option_active_mp(player) != 0) {
        s32 c = pulse_color_step(150.0f, (f32 *)(player + 0x1338), (s32 *)(player + 0x133C), *(f32 *)(player + 0x1250) >= 1.0f);
        if (player[0x1A14] != 0) {
            reticle_marker_add(player[0x24C9], moby, c, 0, 0x21, -1, 4, 0.8f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    }
    if (player != 0 && *(s32 *)(player + 0x474) == 3) {
        sound_slot = *(s32 *)(data + 0x20);
        if (sound_slot != -1 && ((LavaSoundSlot *)(mp_sound_state + (sound_slot << 7)))->pDC == moby && ((LavaSoundSlot *)(mp_sound_state + (sound_slot << 7)))->bD0 != 0) {
            sound_stop_mp(sound_slot);
        }
        *(s32 *)(data + 0x20) = -1;
        return;
    }
    moby_point_position(moby, 0, data);
    if (moby[0x42] == moby[0x43] && (moby[0x60] & 2)) {
        moby_anim_blend_flags(moby, 1, 0, 2, 0);
    }
    state = gadget_event_take(player + 0x1A40, 0, 1, 0);
    if (player != 0 && (u8)gadget_event_firing_active(player + 0x1A40, 0) != 0 && hero_ammo_mp(player, -1) != 0 &&
            (*(unsigned long *)(player + 0x1A08) & 0xFFFF000000UL) == 0) {
            s32 n;
            s32 j;
            game_spring((f32 *)(data + 0x40), (f32 *)(data + 0x44), 10.0f, 0.009000001f, 0.0024f, 12.0f);
            hero_fire_anim_start_mp(player, -1);
            if (sound_slot_is_playing_mp((s32)moby, *(s32 *)(data + 0x20)) == 0) {
                *(s32 *)(data + 0x20) = moby_play_sound_mp(0, 4, moby);
            }
            if (moby[0x43] != 2) {
                moby_anim_blend(moby, 2, 0, 0);
            }
            {
                s32 id = *(s32 *)(player + 0x2544);
                u8 *p = mp_player_objects[id];
                id = p != 0 ? *(s32 *)(p + 0x2548) : -1;
                player_moby_lists_coll_on(id);
            }
            n = ball_damage(data, 0x10, moby, 0, 0.5f);
            player_moby_lists_coll_off();
            for (j = 0; j < n; j++) {
                if (coll_query_moby_list[j] == *(u8 **)(player + 0x2524)) {
                    continue;
                }
            {
                LavaSprayDamage hit;
                LavaWeaponRow *ent;

                vec_sub_ab(&tmp.v, coll_query_moby_list[j] + 0x10, moby + 0x10);
                vec_set_length(&tmp.v, &tmp.v, 1.0f);
                vec_set_length(&hit, &hit, 1.0f);
                if (hero_weapon_upgraded_mp(player, 7)) {
                    ent = &mp_weapon_table[Weap_00522328(7)->b21];
                } else {
                    ent = Weap_00522328(7);
                }
                damage_info_fill(&hit, moby, 0x1110001, ent->f30, &tmp.v);
                hit.pos = tmp.v;
                hit.pos.w = 5627.925f;
                hit.w20 = 1;
                hit.b18 = 9;
                hit.b19 = 1;
                hit.h1A = *(s16 *)(coll_query_moby_list[j] + 0xAA);
                damage_queue(coll_query_moby_list[j], &hit);
                if (*(s32 *)(data + 0x28) <= 0) {
                    moby_play_sound_mp(1, 0, moby);
                    *(s32 *)(data + 0x28) = 5;
                }
            }
            }
        } else if (player != 0) {
            sound_slot = *(s32 *)(data + 0x20);
            if (sound_slot != -1 && ((LavaSoundSlot *)(mp_sound_state + (sound_slot << 7)))->pDC == moby && ((LavaSoundSlot *)(mp_sound_state + (sound_slot << 7)))->bD0 != 0) {
                sound_stop_mp(sound_slot);
            }
            *(s32 *)(data + 0x20) = -1;
            if (state == 4) {
                moby_play_sound_mp(2, 0, moby);
            }
            if (player[0x1A0B] != 0) {
                *(f32 *)(data + 0x40) = 0.0f;
            } else {
                game_spring((f32 *)(data + 0x40), (f32 *)(data + 0x44), 0.0f, 0.072000004f, 0.012f, 0.15f);
            }
            hero_fire_anim_stop_mp(player);
        }
    if (player != 0 && DecEq_00522328(player + 0x19E4, &tmp.buf, 1)) {
        (*(void (**)(void *, s32, s32, s32, s32))(*(u8 **)(player + 0x14) + 0x34))(player, 0x1D, 1, 0, 1);
    }
    moby_point_position(moby, 0, data);
    qzero(&shot_vel);
    shot_vel.y = -1.0f;
    vec_rotate_by_matrix(&shot_vel, &shot_vel, moby + 0xC0);
    shot_vel.z += 0.02f;
    vec_set_length(&shot_vel, &shot_vel, *(f32 *)(data + 0x40) * 0.05f);
    if (player != 0) {
        *(u8 **)(player + 0x1078) = 0;
        if (player[0x1A14] == 0) {
            mp_hero_target_apply(player);
            if (*(u8 **)(player + 0x1078) != 0) {
                *(f32 *)(player + 0x1250) = 0.95f;
            }
        } else if (player[0x1A08] == 0 && *(s32 *)(player + 0x1310) != 0 && *(f32 *)(player + 0x1250) > 0.9f) {
            *(s32 *)(player + 0x1078) = *(s32 *)(player + 0x122C);
        }
        if (player != 0 && *(u8 **)(player + 0x1078) != 0) {
            f32 r;
            aim_at_target(*(u8 **)(player + 0x1078), data, &tmp.v, *(f32 *)(data + 0x40) * 0.05f);
            r = vec_distance_xy(*(u8 **)(player + 0x1078) + 0x10, data);
            tmp.v.z += lava_stream_aim_lift_scale_mp * 0.020000001f * r * r;
            vec3_lerp(&shot_vel, &shot_vel, &tmp.v, (*(f32 *)(player + 0x1250) - 0.9f) / 0.100000024f);
        }
    }
    {
        vu0_v4 off;
        f32 a;
        f32 b;

        *(u128_t *)&off = 0;
        a = (f32)(frame_count_mp % 31) / 31.166666f * 6.28318f - 3.14159f;
        b = (f32)(frame_count_mp % 37) / 37.833332f * 6.28318f - 3.14159f;
        off.y = fast_sin(a) * lava_stream_wobble_y_mp;
        off.z = fast_sin(b) * lava_stream_wobble_z_mp;
        tmp.v = off;
    }
    vec_rotate_by_matrix(&tmp.v, &tmp.v, moby + 0xC0);
    vec_add_ab(&shot_vel, &shot_vel, &tmp.v);
    *(u128_t *)(data + 0x10) = *(u128_t *)data;
    if (player != 0) {
        if (Dec_00522328(player + 0x19E4, &tmp.buf) != 0) {
            vec_rotate_axis(&shot_vel, &shot_vel, *(u8 **)(player + 0x2524) + 0xD0, -0.09817477f);
        }
    }
    if (*(f32 *)(data + 0x40) != 0.0f) {
        lava_stream_add_point(moby, (u128_t *)data, (u128_t *)&shot_vel, 0x21);
    }
    *(f32 *)(data + 0x48) -= 0.1f;
    if (*(f32 *)(data + 0x48) <= -8.0f) {
        *(f32 *)(data + 0x48) += 8.0f;
    }
    *(f32 *)(data + 0x4C) -= 0.025f;
    if (*(f32 *)(data + 0x4C) <= -8.0f) {
        *(f32 *)(data + 0x4C) += 8.0f;
    }
    /* Detail level from 0 (near) to 4 (not in view); farther streams spawn fewer particles. */
    detail = 4;
    if (*(f32 *)(data + 0x40) != 0.0f) {
        tmp.v = *(vu0_v4 *)(moby + 0x10);
        tmp.v.w = 1.0f;
        if (sphere_in_view_mp(&tmp.v, (s32)&view_dist, lava_stream_view_dist_mp) != -1) {
            if (view_dist < lava_stream_lod_near_dist_mp * lava_stream_lod_near_dist_mp) {
                detail = 0;
            } else if (view_dist < lava_stream_lod_mid_dist_mp * lava_stream_lod_mid_dist_mp) {
                detail = 1;
            } else if (view_dist < lava_stream_lod_far_dist_mp * lava_stream_lod_far_dist_mp) {
                detail = 2;
            } else {
                detail = 3;
            }
        }
        lava_l39_stream_update(moby, detail);
        if (detail < 4) {
            lava_stream_tail_drips((char *)moby);
        }
    } else {
        *(s32 *)(data + 0x34) = 0;
        *(s32 *)(data + 0x24) = 0;
        *(s32 *)(data + 0x38) = 0;
        *(s32 *)(data + 0x30) = 0;
    }
    lava_splats_update(moby);
    tmp.v = *(vu0_v4 *)(moby + 0x10);
    tmp.v.w = 25.0f;
    if (sphere_in_view_mp(&tmp.v, 0, 96.0f) >= 0) {
        draw_callback_add(lava_gun_draw, moby);
    }
}
/* localdecomp:end func_L39_00522328 */
