#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/weapons_types.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
extern void vec_set_length(void *, void *, f32);

/* declared by functions of L39_0053C2A0.c, which this file was cut from */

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
extern u32 colour_lerp_forward(u32, u32, f32);
extern u32 colour_swap_channels(u32, s32);
extern s32 rand_int_mp(s32, s32);
extern void particle_spawn_with_velocity_mp(void *, void *, u32, u32, f32, s32, s32, s32, s32, s32);

/* from rac1-decomp's mine detonation effect (mine_bomb_and_debris.c): cr/cg/cb colour locals, loop order */
void mine_water_blast_fx(struct Moby *moby) {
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
    v10 = moby->position;
    v10.z += 3.5f;
    water_height = raycast_down_height_front(&v10, 0, 0, 0.5f);
    v20 = moby->position;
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
        vec_add_ba(&v40, &v40, &moby->position);
        v40.z = water_height + 0.5f;
        v30.z -= radius * 0.020000001f * 8.0f;
        particle_type_64_spawn_mp(&v40, &v30, 0, rand_range_mp(0.35f, 1.25f), water_height, 0.008f, (0x16 << 24) | (cb << 16) | (cg << 8) | cr, (cb << 16) | (cg << 8) | cr, 1);
    }
    for (j = 0; j < puff_count; j++) {
        c1 = colour_lerp_forward(0x7F000000, (0x7F << 24) | (cb << 16) | (cg << 8) | cr, rand_range_mp(0.25f, 1.0f));
        c2 = colour_lerp_forward(0, ((cb / 2) << 16) | ((cg / 2) << 8) | (cr / 2), rand_range_mp(0.5f, 1.0f));
        v40.x = rand_range_mp(-3.0f, 3.0f);
        v40.y = rand_range_mp(-3.0f, 3.0f);
        v40.z = rand_range_mp(0.080000006f, 0.28000003f);
        vec_set_length(&v40, &v40, rand_range_mp(1.5f, 3.0f) * 0.020000001f);
        v40.z = rand_range_mp(3.0f, 6.0f) * 0.020000001f;
        v30 = moby->position;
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


extern u8 hero_value_decode_table[];
extern u8 coll_hit_point_mp[];
extern Vec4f held_10a5_aim_origin_offset __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024ADD0, 4");
extern Vec4f held_10a5_launch_offset __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024ADE0, 4");

extern void mp_player_find_by_moby(struct Moby *, u8 **);
extern void vec4_transform(void *, void *, void *);
extern void throw_velocity_solve_mp(Held10A5HeroView *, Vec4f *, void *, s32, s32, f32, f32, f32, f32);
extern s32 timer_tick(void *);
extern s32 gadget_event_take(void *p, s32 a1, s32 a2, s32 a3);
extern s32 player_moby_list_full(s32 arg0);
extern s32 pad_buttons_latest_mp(s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void hero_fire_anim_start_mp(void *, s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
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
void held_10a5_update_mp(struct Moby *moby) {
    struct ProjectilePathTraceVars *pvars;
    Held10A5HeroView *player;
    s32 anim_event;
    s32 blocked;
    s32 found;
    Vec4f pos;
    u8 net;
    s32 kind;

    kind = 0;
    pvars = moby->pvar;
    if (moby->state == 0) {
        mp_player_find_by_moby(moby, (u8 **)&pvars->player);
    }
    player = pvars->player;
    vec4_transform(&pos, &held_10a5_aim_origin_offset, &player->unk_20);
    vec_add_ab(&pos, &pos, &player->unk_A0);
    throw_velocity_solve_mp(player, pvars->velocity2, &pos, 0, 0, 1.5f,
                      (decode_0053C758(&player->unk_19E4) ^ 0x1D) == 0 ? 8.0f : 5.0f, 0.020000001f * 6.0f, 0.0048f);
    if ((decode_0053C758(&player->unk_19E4) ^ 0x1D) == 0) {
        timer_tick(&player->unk_2470);
    } else {
        player->unk_2470 = 0x21;
    }
    switch (moby->state) {
    case 0:
        moby->state = 1;
        pvars->unk_48 = 1;
        pvars->found = 0;
        player->unk_1A0D = 0;
    case 1: {
        Held10A5AnimEventData s;

        anim_event = gadget_event_take(player->unk_1A40, 0, 1, (s32)&s);
        if (anim_event == 8) {
            Vec4f *v = &pvars->velocity;
            v->x = s.x;
            v->y = s.y;
            v->z = s.z;
            v->w = 0.0f;
        }
        if (player_moby_list_full(player->player) != 0 || pvars->unk_48 == 0) {
            player->unk_1A0D = 1;
        } else if (player->unk_1A07 == 0) {
            player->unk_1A0D = 0;
        }
        if (player->unk_1A14 != 0 && player->unk_1A0D != 0 && (pad_buttons_latest_mp(player->unk_2534) & player->unk_460) != 0 &&
            pvars->unk_58 == 0 && player->unk_1A07 == 0) {
            if ((decode_0053C758(&player->unk_19E4) ^ 0x22) != 0) {
                moby_play_sound_mp(3, 0, moby);
                pvars->unk_58 = 1;
            }
        }
        if ((pad_buttons_latest_mp(player->unk_2534) & player->unk_460) == 0) {
            pvars->unk_58 = 0;
        }
        if ((decode_0053C758(&player->unk_19E4) ^ 0x1D) == 0 && anim_event == 8) {
            hero_fire_anim_start_mp(player, -1);
        }
        if (player->unk_1A14 != 0 && player->unk_1A07 != 0 && player->unk_30C == 1) {
            moby_play_sound_mp(2, 0, moby);
        }
        net = player->unk_1A14;
        if (net != 0 && kind == 4) {
            moby_play_sound_mp(1, 0, moby);
        }
        if (player_moby_list_full(player->player) == 0 &&
            (player->unk_24FF != 0 || (player->unk_1A07 != 0 && player->unk_30C == 0xE) ||
             ((decode_0053C758(&player->unk_19E4) ^ 0x22) == 0 && player->unk_2F0 == 0xD))) {
            Vec4f tmp;

            blocked = player->unk_24FF != 0;
            if (player->unk_24FF != 0) {
                if (player->unk_18F0.f != 0.0f) {
                    *(vu0_q *)&pos = player->unk_18F0.q;
                }
                player->unk_24FF = 0;
            } else {
                Vec4f *pp = &pos;

                *(vu0_q *)pp = player->unk_730;
                vec_rotate_by_matrix(&tmp, &held_10a5_launch_offset, moby->matrix);
                vec_add_ab(pp, pp, &tmp);
                if (player->unk_18F0.f != 0.0f && coll_line(&player->unk_18F0, pp, 0x22, 0, 0) != 0) {
                    *(vu0_q *)&pos = player->unk_18F0.q;
                    blocked = 1;
                }
            }
            if (blocked) {
                vec_set_length(&tmp, &player->unk_20, -1.0f);
                vec_reflect(&pvars->velocity.x, &pvars->velocity.x, (f32 *)&tmp);
                vec_add_ab(&pos, &pos, &pvars->velocity);
            }
            hero_ammo_use_mp(player, 0xC, 1);
            deployable_10a9_spawn_mp((s32)moby, (u8 *)player, (u8 *)&pos, &pvars->velocity, blocked, 1.0f);
            moby->state = 3;
            pvars->timer = 0x25;
        }
        break;
    }
    case 3:
        player->unk_1A0D = 1;
        if (timer_tick(&pvars->timer) != 0) {
            moby->state = 1;
        }
        break;
    }
    found = 0;
    if (player->unk_1A14 != 0) {
        Vec4f tmp;

        hero_point_local_mp((u8 *)player, (f32 *)&tmp, 1, 0.0f, 0.0f, 0.37f);
        if (coll_line(&tmp, &pos, 0x32, moby, 0) != 0) {
            vec_scale(&pvars->ignore_moby, coll_hit_point_mp + 0x20, 0.0009765625f);
            *(vu0_q *)&pvars->normal = *(vu0_q *)coll_hit_point_mp;
            found = 1;
        } else {
            found = projectile_path_trace((u8 *)player, 0.0044f, (u8 *)&pos, pvars->velocity2, (u8 *)pvars, &pvars->ignore_moby, 0, 1, 0, 0, 0);
        }
    }
    pvars->found = found;
    if (found != 0) {
        draw_callback_add(held_10a5_draw, moby);
    }
}
/* localdecomp:end func_L39_0053C758 */
