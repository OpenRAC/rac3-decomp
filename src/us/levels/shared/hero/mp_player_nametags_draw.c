#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/shared_hero_records.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "structs/globals_movie.h"
#include "structs/hero_types.h"
#include "structs/mp_match.h"

/*
 * NTSC-U version of `mp_player_nametags_draw`: pulse period 18 frames (PAL 15),
 * `mp_player_settings_us` table.
 */
/* localdecomp:start func_L39_00632A28 */
#include "vu0.h"


extern u8 hero_value_decode_table_us[];
extern s32 frame_count_mp_us;
extern s32 D_L39_0024D000_00632A28;
__asm__(".extern D_L39_0024D000_00632A28, 4");
extern s32 D_L39_002461D4;
__asm__(".extern D_L39_002461D4, 4");
extern f32 D_L39_002461D0;
__asm__(".extern D_L39_002461D0, 4");
extern s32 net_session_dropped_mp_us;
__asm__(".extern D_L39_00242B84, 4");
extern u8 *mp_moby_instances_us;
extern u8 *mp_moby_instances_last_us;
extern s32 split_screen_view_index_us;
extern s32 font_index_mp_us;
extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern u8 *mp_player_objects_us[] __attribute__((section(".sdata")));
extern struct GameCamera mp_game_cameras_us[];
extern u8 D_L39_0024D018_00632A28[][8] __attribute__((section(".sdata")));
extern s32 coll_hit_moby_mp_us[];
extern u8 D_L39_002461D8[];
extern s32 screen_left_fixed_us;
extern s32 screen_top_fixed_us;
extern s32 letterbox_right_x_us;
extern s32 letterbox_bottom_y_us;

extern struct MpPlayerSettings mp_player_settings_us;

extern struct MpPlayerNametagsRatchet *moby_get_guber(void *);
extern void mp_session_dropped_notice_draw(void);
extern void fx_billboard_draw_us(void *, s32, f32, f32);
extern f32 fast_sin_us(f32);
extern void screen_fill_rgba_mp_us(s32, s32, s32, s32);
extern void random_point_near_us(s32, unsigned long);
extern void func_00389920(s32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec_distance_squared(void *, void *);
extern f32 vec3_dot_us(void *, void *);
extern void world_to_screen_us(f32 *, void *);
extern u32 team_color_rgba(s32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 font_draw_centered_no_shadow(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern void draw_environment_emit_mp_us(void);
extern void font_textures_invalidate_us(void);
extern s32 mp_snprintf_us(char *, s32, const char *, ...);
extern void mp_strncpy_us(void *, void *, s32);


static __inline__ u32 obf_get_00632A28(u8 *q) {
    ScrambledValueBuffer buf;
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
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

static __inline__ s32 obf_is_00632A28(u8 *q, u32 v) {
    return obf_get_00632A28(q) == v;
}

static __inline__ f32 obf_getf_00632A28(u8 *q) {
    ScrambledValueBuffer buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0.0f;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return buf.f[1];
}

static __inline__ s32 obf_le_00632A28(u8 *q, f32 v) {
    return obf_getf_00632A28(q) <= v;
}

/* Draw callback for a player's view: draws the hero's queued sprites and timed screen flash, then
   the names (and tags) of the other players who are on screen, on the same side of a height split
   and in sight, in team colors and faded when they are out of health or in some states. Line of
   sight is rechecked for a quarter of the players each frame. */
void mp_player_nametags_draw_us(void *a0) {
    struct MpPlayerNametagsRatchet *p;
    struct Moby *m;
    s32 k;
    s32 i;
    s32 side;
    s32 saved;
    s32 los;
    s32 vis;
    s32 x;
    s32 y;
    s32 color;
    MpPlayerNameTable *names;
    struct GameCamera *cam;

    p = moby_get_guber(a0);
    if (D_L39_0024D000_00632A28 != frame_count_mp_us) {
        D_L39_0024D000_00632A28 = frame_count_mp_us;
        D_L39_002461D4 = (D_L39_002461D4 + 1) & 3;
    }
    if (p == 0) {
        return;
    }
    if (net_session_dropped_mp_us != 0) {
        mp_session_dropped_notice_draw();
    }
    if (D_L39_002461D0 == 0.0f) {
        D_L39_002461D0 = 1.0f;
        for (m = mp_moby_instances_us; m < mp_moby_instances_last_us; m++) {
            if (m->oclass == 0x1C57) {
                D_L39_002461D0 = m->position.z + 10.0f;
                break;
            }
        }
    }
    side = p->unk_A8 < D_L39_002461D0;
    for (k = 0; k < p->unk_19E0; k++) {
        HeroSpriteQueue *r = (HeroSpriteQueue *)&p->unk_1254[1708];
        fx_billboard_draw_us(r->v[k], r->a[k], r->b[k], r->c[k]);
    }
    if (p->local_player == split_screen_view_index_us) {
        if (p->timer != 0) {
            f32 s = fast_sin_us((f32)p->timer * 3.1415927f / 18.0f);
            screen_fill_rgba_mp_us(0xAA, 0, 0, (s32)((s * 0.5f + 0.5f) * 80.0f));
            random_point_near_us(0x47, 0x5360B);
        }
        saved = font_index_mp_us;
        func_00389920(1);
        if (mp_match_settings_ptr_us != 0 && mp_match_settings_ptr_us->player_names == 0) {
            return;
        }
        for (i = 0; i < 8; i++) {
            struct MpHero *q = mp_player_objects_us[i];
            if (q == 0 || q == p) {
                continue;
            }
            if (side != (q->position.z < D_L39_002461D0)) {
                continue;
            }
            if (obf_is_00632A28(q->state_type, 0x14) && mp_player_objects_us[i][0x1A0A] != 0) {
                continue;
            }
            if (obf_is_00632A28(mp_player_objects_us[i] + 0x19E4, 0x76)) {
                continue;
            }
            if (obf_is_00632A28(mp_player_objects_us[i] + 0x19E7, 0x76) &&
                obf_is_00632A28(mp_player_objects_us[i] + 0x19E4, 0x90)) {
                continue;
            }
            {
                vu0_v4 pos;
                vu0_v4 ofs;

                los = 1;
                q = mp_player_objects_us[i];
                pos = q->position;
                vec_set_length_us(&ofs, &q->body_moby->matrix[2], 1.75f);
                vec_add_ab(&pos, &pos, &ofs);
                if (mp_player_settings_us.time[p->player_index] == 0
                        ? p->unk_24E8 == ((struct HeroCountWeaponKillMpPlayerObjects *)mp_player_objects_us[i])->unk_2524
                        : p->unk_122C == ((struct HeroCountWeaponKillMpPlayerObjects *)mp_player_objects_us[i])->unk_2524 &&
                              p->look_cam_weight > 0.7f) {
                    los = 0;
                } else {
                    if (obf_is_00632A28(mp_player_objects_us[i] + 0x19E6, 3)) {
                        continue;
                    }
                    if (vec_distance_squared(&mp_game_cameras_us[split_screen_view_index_us], &pos) > 1225.0f) {
                        continue;
                    }
                }
                {
                    vu0_v4 dir;
                    u8 dead;

                    cam = &mp_game_cameras_us[split_screen_view_index_us];
                    vec_sub_ab(&dir, &pos, cam);
                    vec_set_length_us(&dir, &dir, 1.0f);
                    if (vec3_dot_us(&dir, &mp_game_cameras_us[split_screen_view_index_us].forward) < 0.5f) {
                        continue;
                    }
                    world_to_screen_us((f32 *)&dir, &pos);
                    x = (dir.x - (f32)screen_left_fixed_us) * 0.0625f;
                    y = (dir.y - (f32)screen_top_fixed_us) * 0.0625f;
                    if (x > letterbox_right_x_us + 0x40 || x < -0x40 || y > letterbox_bottom_y_us + 0x40 || y < -0x40) {
                        continue;
                    }
                    color = team_color_rgba(((struct HeroCountWeaponKillMpPlayerObjects *)mp_player_objects_us[i])->unk_2548);
                    if (D_L39_002461D4 == (i & 3)) {
                        vis = 1;
                        if (los) {
                            if (coll_line_us(&mp_game_cameras_us[split_screen_view_index_us], &pos, 0x82, 0, 0) != 0) {
                                s32 hit = coll_hit_moby_mp_us[0];
                                vis = 0;
                                if (hit != 0) {
                                    struct MpHero *t = ((struct HeroCountWeaponKillMpPlayerObjects *)mp_player_objects_us[i])->unk_2528;
                                    if (t != 0 && t->ground_frames != 0) {
                                        vis = hit == t->ground_frames;
                                    }
                                }
                            }
                        }
                        D_L39_0024D018_00632A28[split_screen_view_index_us][i] = vis;
                    }
                    if (D_L39_0024D018_00632A28[split_screen_view_index_us][i] == 0) {
                        continue;
                    }
                    dead = obf_le_00632A28(mp_player_objects_us[i] + 0x2476, 0.0f);
                    if (dead ||
                        obf_is_00632A28(mp_player_objects_us[i] + 0x19E4, 0x39) ||
                        obf_is_00632A28(mp_player_objects_us[i] + 0x19E4, 0x90)) {
                        color = colour_lerp_us(color, 0x80002000, 0.5f);
                    }
                    {
                        char text[32];

                        names = (MpPlayerNameTable *)mp_match_settings_ptr_us;
                        if (names->tag[i][0] != 0) {
                            mp_snprintf_us(text, 0x17, D_L39_002461D8, names->name[i], names->tag[i]);
                        } else {
                            mp_strncpy_us(text, names->name[i], 0xF);
                        }
                        text[0x18] = 0;
                        random_point_near_us(0x42, 0x8000000044UL);
                        ((s32 (*)(s32, s32, unsigned long, char *, s32))font_draw_centered_no_shadow)(x, y - 3, 0x80000000UL, text, -1);
                        ((s32 (*)(s32, s32, unsigned long, char *, s32))font_draw_centered_no_shadow)(x - 1, y - 4, color, text, -1);
                        random_point_near_us(0x47, 0x5360B);
                    }
                }
            }
        }
        func_00389920(saved);
    }
    draw_environment_emit_mp_us();
    font_textures_invalidate_us();
}
/* localdecomp:end func_L39_00632A28 */
