#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
extern void spinning_decals_draw_mp(u8 *, u8 *, void *, s32, f32);
extern u8 *mp_moby_instances;
extern void vec_set_length(void *, void *, f32);

/* declared by functions of L39_0053C2A0.c, which this file was cut from */
extern void vec_set_length(void *, void *, f32);

/* localdecomp:start func_L39_0053C300 */
#include "vu0.h"

extern u8 *particle_texture_table[];

extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern f32 rand_range_mp(f32, f32);
extern f32 rand_angle_mp(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void *particle_type_64_spawn_mp(void *, void *, s32, f32, f32, f32, u32, u32, s32);
extern u32 func_L01_00447470(u32, u32, f32);
extern void vec_set_length(void *, void *, f32);
extern u32 colour_swap_channels(u32, s32);
extern s32 rand_int_mp(s32, s32);
extern void particle_spawn_with_velocity_mp(void *, void *, u32, u32, f32, s32, s32, s32, s32, s32);

/* from rac1-decomp's mine detonation effect (mine_bomb_and_debris.c): cr/cg/cb colour locals, loop order */
void mine_water_blast_fx(u8 *moby) {
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 hit;
    f32 water_height;
    f32 radius;
    f32 angle;
    f32 size;
    s32 droplet_count;
    s32 puff_count;
    s32 i;
    s32 j;
    u32 c1;
    u32 c2;
    s32 t;
    s32 cr;
    s32 cg;
    s32 cb;

    /* The shot's water detonation: droplets and puffs at the water height, fewer when far away,
       nothing when out of view. */
    v10 = *(vu0_v4 *)(moby + 0x10);
    v10.z += 3.5f;
    water_height = raycast_down_height_front(&v10, 0, 0, 0.5f);
    v20 = *(vu0_v4 *)(moby + 0x10);
    v20.w = 1.0f;
    if (sphere_in_view_mp(&v20, (s32)&hit, 64.0f) < 0) {
        return;
    }
    droplet_count = 100;
    puff_count = 20;
    if (1024.0f <= hit.x) {
        droplet_count = 50;
        puff_count = 5;
    }
    cr = 0x60;
    cg = 0x60;
    cb = 0x7F;
    for (i = 0; i < droplet_count; i++) {
        *(vu0_q *)&v40 = 0;
        v40.x = rand_range_mp(-0.015000001f, 0.015000001f);
        v40.y = rand_range_mp(-0.015000001f, 0.015000001f);
        v40.z = rand_range_mp(0.080000006f, 0.32000002f);
        v30 = v40;
        radius = rand_range_mp(0.0f, 0.35f);
        angle = rand_angle_mp();
        v40.x = fast_cos(angle) * radius;
        v40.y = fast_sin(angle) * radius;
        v40.z = 0.0f;
        vec_add_ba(&v40, &v40, moby + 0x10);
        v40.z = water_height + 0.5f;
        v30.z -= radius * 0.020000001f * 8.0f;
        particle_type_64_spawn_mp(&v40, &v30, 0, rand_range_mp(0.35f, 1.25f), water_height, 0.008f, (0x16 << 24) | (cb << 16) | (cg << 8) | cr, (cb << 16) | (cg << 8) | cr, 1);
    }
    for (j = 0; j < puff_count; j++) {
        c1 = func_L01_00447470(0x7F000000, (0x7F << 24) | (cb << 16) | (cg << 8) | cr, rand_range_mp(0.25f, 1.0f));
        c2 = func_L01_00447470(0, ((cb / 2) << 16) | ((cg / 2) << 8) | (cr / 2), rand_range_mp(0.5f, 1.0f));
        v40.x = rand_range_mp(-3.0f, 3.0f);
        v40.y = rand_range_mp(-3.0f, 3.0f);
        v40.z = rand_range_mp(0.080000006f, 0.28000003f);
        vec_set_length(&v40, &v40, rand_range_mp(1.5f, 3.0f) * 0.020000001f);
        v40.z = rand_range_mp(3.0f, 6.0f) * 0.020000001f;
        v30 = *(vu0_v4 *)(moby + 0x10);
        v30.z = water_height;
        c1 = colour_swap_channels(c1, 0);
        c2 = colour_swap_channels(c2, 0);
        size = rand_range_mp(31500.002f, 52500.0f);
        t = rand_int_mp(0x4B, 0x7D);
        particle_spawn_with_velocity_mp(&v30, &v40, c1, c2, size, t, 1, *particle_texture_table[11], -1, 0);
    }
}
/* localdecomp:end func_L39_0053C300 */

/* localdecomp:start func_L39_0053C758 */
#include "vu0.h"

typedef int q_0053C758 __attribute__((mode(TI)));

typedef struct Held10A5Vec4 {
    f32 x, y, z, w;
} Held10A5Vec4;

typedef struct Held10A5HeroView {
    u8 pad0[0x20];
    Held10A5Vec4 v20;
    u8 pad30[0xA0 - 0x30];
    Held10A5Vec4 vA0;
    u8 padB0[0x2F0 - 0xB0];
    s32 w2F0;
    u8 pad2F4[0x30C - 0x2F4];
    s32 w30C;
    u8 pad310[0x460 - 0x310];
    s32 w460;
    u8 pad464[0x730 - 0x464];
    q_0053C758 q730;
    u8 pad740[0x18F0 - 0x740];
    union {
        q_0053C758 q;
        f32 f;
    } u18F0;
    u8 pad1900[0x19E4 - 0x1900];
    u8 b19E4;
    u8 pad19E5[0x1A07 - 0x19E5];
    u8 b1A07;
    u8 pad1A08[0x1A0D - 0x1A08];
    u8 b1A0D;
    u8 pad1A0E[0x1A14 - 0x1A0E];
    u8 b1A14;
    u8 pad1A15[0x1A40 - 0x1A15];
    u8 b1A40[0x2470 - 0x1A40];
    s32 w2470;
    u8 pad2474[0x24FF - 0x2474];
    u8 b24FF;
    u8 pad2500[0x2534 - 0x2500];
    s32 w2534;
    u8 pad2538[0x2544 - 0x2538];
    s32 w2544;
} Held10A5HeroView;

typedef struct Held10A5Pvars {
    q_0053C758 q0;
    Held10A5Vec4 v10;
    Held10A5Vec4 v20;
    Held10A5Vec4 v30;
    s32 w40;
    s32 w44;
    s32 w48;
    u8 pad4C[0x50 - 0x4C];
    Held10A5HeroView *o;
    u8 pad54[0x58 - 0x54];
    s32 w58;
} Held10A5Pvars;

typedef struct Held10A5AnimEventData {
    u8 pad0[0x3C];
    f32 x, y, z;
    u8 pad48[0x50 - 0x48];
} Held10A5AnimEventData;

typedef union Held10A5ScrambleBuffer {
    u8 b[8];
    u32 w[2];
} Held10A5ScrambleBuffer;

extern u8 hero_value_decode_table[];
extern u8 coll_hit_point_mp[];
extern Held10A5Vec4 held_10a5_aim_origin_offset __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024ADD0, 4");
extern Held10A5Vec4 held_10a5_launch_offset __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024ADE0, 4");

extern void mp_player_find_by_moby(u8 *, u8 **);
extern void vec4_transform(void *, void *, void *);
extern void throw_velocity_solve_mp(Held10A5HeroView *, Held10A5Vec4 *, void *, s32, s32, f32, f32, f32, f32);
extern s32 timer_tick(void *);
extern s32 gadget_event_take(void *p, s32 a1, s32 a2, s32 a3);
extern s32 player_moby_list_full(s32 arg0);
extern s32 pad_buttons_latest_mp(s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void hero_fire_anim_start_mp(void *, s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec_reflect(f32 *, f32 *, f32 *);
extern void hero_ammo_use_mp(void *, s32, s32);
extern u8 *deployable_10a9_spawn_mp(s32 a0, u8 *a1, u8 *a2, u8 *a3, s32 a4, f32 a5);
extern void hero_point_local_mp(u8 *, f32 *, s32, f32, f32, f32);
extern void vec_scale(void *, void *, f32);
extern s32 projectile_path_trace(u8 *, f32, u8 *, u8 *, u8 *, u8 *, s32, s32, s32, s32, s32);
extern void draw_callback_add(void *, void *);
extern void held_10a5_draw(u8 *a0);

/* Reads a scrambled value of the player: returns 0 when the byte at p is 0, otherwise the word
   rebuilt from the table `hero_value_decode_table`. */
static __inline__ u32 decode_0053C758(u8 *p) {
    Held10A5ScrambleBuffer buf;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*p == 0) {
        return 0;
    }
    n = *p;
    k = ((u32)p - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)p;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* Per-tick update of the held weapon of class 0x10A5: computes the throw velocity, plays its
   sounds from the player's state, launches a shot with `deployable_10a9_spawn_mp` on the fire event or
   button, and predicts the landing point for the aim marker. */
void held_10a5_update_mp(u8 *moby) {
    Held10A5Pvars *pvars;
    Held10A5HeroView *player;
    s32 anim_event;
    s32 blocked;
    s32 found;
    Held10A5Vec4 pos;
    u8 net;
    s32 kind;

    kind = 0;
    pvars = *(Held10A5Pvars **)(moby + 0x68);
    if (moby[0x20] == 0) {
        mp_player_find_by_moby(moby, (u8 **)&pvars->o);
    }
    player = pvars->o;
    vec4_transform(&pos, &held_10a5_aim_origin_offset, &player->v20);
    vec_add_ab(&pos, &pos, &player->vA0);
    throw_velocity_solve_mp(player, &pvars->v20, &pos, 0, 0, 1.5f,
                      (decode_0053C758(&player->b19E4) ^ 0x1D) == 0 ? 8.0f : 5.0f, 0.020000001f * 6.0f, 0.0048f);
    if ((decode_0053C758(&player->b19E4) ^ 0x1D) == 0) {
        timer_tick(&player->w2470);
    } else {
        player->w2470 = 0x21;
    }
    switch (moby[0x20]) {
    case 0:
        moby[0x20] = 1;
        pvars->w48 = 1;
        pvars->w44 = 0;
        player->b1A0D = 0;
    case 1: {
        Held10A5AnimEventData s;

        anim_event = gadget_event_take(player->b1A40, 0, 1, (s32)&s);
        if (anim_event == 8) {
            Held10A5Vec4 *v = &pvars->v30;
            v->x = s.x;
            v->y = s.y;
            v->z = s.z;
            v->w = 0.0f;
        }
        if (player_moby_list_full(player->w2544) != 0 || pvars->w48 == 0) {
            player->b1A0D = 1;
        } else if (player->b1A07 == 0) {
            player->b1A0D = 0;
        }
        if (player->b1A14 != 0 && player->b1A0D != 0 && (pad_buttons_latest_mp(player->w2534) & player->w460) != 0 &&
            pvars->w58 == 0 && player->b1A07 == 0) {
            if ((decode_0053C758(&player->b19E4) ^ 0x22) != 0) {
                moby_play_sound_mp(3, 0, moby);
                pvars->w58 = 1;
            }
        }
        if ((pad_buttons_latest_mp(player->w2534) & player->w460) == 0) {
            pvars->w58 = 0;
        }
        if ((decode_0053C758(&player->b19E4) ^ 0x1D) == 0 && anim_event == 8) {
            hero_fire_anim_start_mp(player, -1);
        }
        if (player->b1A14 != 0 && player->b1A07 != 0 && player->w30C == 1) {
            moby_play_sound_mp(2, 0, moby);
        }
        net = player->b1A14;
        if (net != 0 && kind == 4) {
            moby_play_sound_mp(1, 0, moby);
        }
        if (player_moby_list_full(player->w2544) == 0 &&
            (player->b24FF != 0 || (player->b1A07 != 0 && player->w30C == 0xE) ||
             ((decode_0053C758(&player->b19E4) ^ 0x22) == 0 && player->w2F0 == 0xD))) {
            Held10A5Vec4 tmp;

            blocked = player->b24FF != 0;
            if (player->b24FF != 0) {
                if (player->u18F0.f != 0.0f) {
                    *(q_0053C758 *)&pos = player->u18F0.q;
                }
                player->b24FF = 0;
            } else {
                Held10A5Vec4 *pp = &pos;

                *(q_0053C758 *)pp = player->q730;
                vec_rotate_by_matrix(&tmp, &held_10a5_launch_offset, moby + 0xC0);
                vec_add_ab(pp, pp, &tmp);
                if (player->u18F0.f != 0.0f && coll_line(&player->u18F0, pp, 0x22, 0, 0) != 0) {
                    *(q_0053C758 *)&pos = player->u18F0.q;
                    blocked = 1;
                }
            }
            if (blocked) {
                vec_set_length(&tmp, &player->v20, -1.0f);
                vec_reflect((f32 *)&pvars->v30, (f32 *)&pvars->v30, (f32 *)&tmp);
                vec_add_ab(&pos, &pos, &pvars->v30);
            }
            hero_ammo_use_mp(player, 0xC, 1);
            deployable_10a9_spawn_mp((s32)moby, (u8 *)player, (u8 *)&pos, (u8 *)&pvars->v30, blocked, 1.0f);
            moby[0x20] = 3;
            pvars->w40 = 0x25;
        }
        break;
    }
    case 3:
        player->b1A0D = 1;
        if (timer_tick(&pvars->w40) != 0) {
            moby[0x20] = 1;
        }
        break;
    }
    found = 0;
    if (player->b1A14 != 0) {
        Held10A5Vec4 tmp;

        hero_point_local_mp((u8 *)player, (f32 *)&tmp, 1, 0.0f, 0.0f, 0.37f);
        if (coll_line(&tmp, &pos, 0x32, moby, 0) != 0) {
            vec_scale(&pvars->v10, coll_hit_point_mp + 0x20, 0.0009765625f);
            pvars->q0 = *(q_0053C758 *)coll_hit_point_mp;
            found = 1;
        } else {
            found = projectile_path_trace((u8 *)player, 0.0044f, (u8 *)&pos, (u8 *)&pvars->v20, (u8 *)pvars, (u8 *)&pvars->v10, 0, 1, 0, 0, 0);
        }
    }
    pvars->w44 = found;
    if (found != 0) {
        draw_callback_add(held_10a5_draw, moby);
    }
}
/* localdecomp:end func_L39_0053C758 */
