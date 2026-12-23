#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* declared by functions of L39_00634F80.c, which this file was cut from */
extern s32 font_index_mp;
extern void font_select(s32);

/* localdecomp:start func_L39_00635270 */
#include "vu0.h"

typedef union ScrambledValueBuffer {
    u8 b[8];
    u32 w[2];
    f32 f[2];
} ScrambledValueBuffer;

typedef struct MpGameCamera {
    u8 pad[0x460];
} MpGameCamera;

extern u8 hero_value_decode_table[];
extern s32 frame_count_mp;
extern s32 mp_nametag_phase_frame;
__asm__(".extern D_L39_0024CF00, 4");
extern s32 mp_nametag_sight_phase;
__asm__(".extern D_L39_00246054, 4");
extern f32 mp_nametag_split_height;
__asm__(".extern D_L39_00246050, 4");
extern s32 net_session_dropped_mp;
__asm__(".extern D_L39_00242A04, 4");
extern u8 *mp_moby_instances;
extern u8 *mp_moby_instances_last;
extern s32 split_screen_view_index;
extern s32 font_index_mp;
extern u8 *mp_match_settings_ptr;
extern u8 *mp_player_objects[] __attribute__((section(".sdata")));
extern MpGameCamera mp_game_cameras[];
extern u8 mp_nametag_visible[][8] __attribute__((section(".sdata")));
extern s32 coll_hit_moby[];
extern u8 mp_nametag_tag_format[];
extern s32 screen_left_fixed;
extern s32 screen_top_fixed;
extern s32 letterbox_right_x;
extern s32 letterbox_bottom_y;
typedef struct MpPlayerSettings {
    u8 pad0[0xA4];
    u8 bA4[0x100];
} MpPlayerSettings;

extern MpPlayerSettings mp_player_settings;

extern u8 *moby_get_guber(void *);
extern void mp_session_dropped_notice_draw(void);
extern void fx_billboard_draw(void *, s32, f32, f32);
extern f32 fast_sin(f32);
extern void screen_fill_rgba_mp(s32, s32, s32, s32);
extern void packet_set_gs_register(s32, unsigned long);
extern void font_select(s32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_distance_squared(void *, void *);
extern f32 vec3_dot(void *, void *);
extern void world_to_screen(f32 *, void *);
extern u32 team_color_rgba(s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 font_draw_centered_no_shadow(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern void draw_environment_emit_mp(void);
extern void font_textures_invalidate(void);
extern s32 mp_snprintf(char *, s32, const char *, ...);
extern void mp_strncpy(void *, void *, s32);

typedef struct HeroSpriteQueue {
    u8 v[8][16];
    s32 a[8];
    f32 b[8];
    f32 c[8];
    s16 n;
} HeroSpriteQueue;

typedef struct MpPlayerNameTable {
    u8 name[8][16];
    u8 tag[8][8];
} MpPlayerNameTable;

/* Reads the scrambled 32-bit value behind a one-byte handle; a zero handle reads as 0. */
static __inline__ u32 obf_get_00635270(u8 *handle) {
    ScrambledValueBuffer buf;
    u32 word0;
    u32 word1;
    s32 index;
    s32 start;
    s32 offset;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0;
    }
    index = *handle;
    start = ((u32)handle - index) & 7;
    offset = index + 1;
    out = buf.b;
    for (i = 0; i < 40; i += 5) {
        *out++ = hero_value_decode_table[offset + ((start + i) & 7) * 255];
    }
    word0 = buf.w[0] ^ (u32)handle;
    word1 = buf.w[1] ^ word0;
    buf.w[0] = word0;
    buf.w[1] = word1;
    return word1;
}

/* Returns whether the scrambled value behind handle equals value. */
static __inline__ s32 obf_is_00635270(u8 *handle, u32 value) {
    return obf_get_00635270(handle) == value;
}

/* Reads the scrambled float behind a one-byte handle; a zero handle reads as 0. */
static __inline__ f32 obf_getf_00635270(u8 *handle) {
    ScrambledValueBuffer buf;
    u32 word0;
    u32 word1;
    s32 index;
    s32 start;
    s32 offset;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0.0f;
    }
    index = *handle;
    start = ((u32)handle - index) & 7;
    offset = index + 1;
    out = buf.b;
    for (i = 0; i < 40; i += 5) {
        *out++ = hero_value_decode_table[offset + ((start + i) & 7) * 255];
    }
    word0 = buf.w[0] ^ (u32)handle;
    word1 = buf.w[1] ^ word0;
    buf.w[0] = word0;
    buf.w[1] = word1;
    return buf.f[1];
}

/* Returns whether the scrambled float behind handle is at most limit. */
static __inline__ s32 obf_le_00635270(u8 *handle, f32 limit) {
    return obf_getf_00635270(handle) <= limit;
}

/* Draw callback for a player's view: draws the hero's queued sprites and timed screen flash,
   then the names (and tags) of the other players who are on screen, on the same side of a height
   split and in sight, in team colors and faded when they are out of health or in some states.
   Line of sight is rechecked for a quarter of the players each frame. */
void mp_player_nametags_draw(void *moby) {
    u8 *ratchet;
    u8 *m;
    s32 sprite;
    s32 i;
    s32 below_split;
    s32 saved_font;
    s32 check_sight;
    s32 visible;
    s32 x;
    s32 y;
    s32 color;
    MpPlayerNameTable *names;
    MpGameCamera *cam;

    ratchet = moby_get_guber(moby);
    if (mp_nametag_phase_frame != frame_count_mp) {
        mp_nametag_phase_frame = frame_count_mp;
        mp_nametag_sight_phase = (mp_nametag_sight_phase + 1) & 3;
    }
    if (ratchet == 0) {
        return;
    }
    if (net_session_dropped_mp != 0) {
        mp_session_dropped_notice_draw();
    }
    if (mp_nametag_split_height == 0.0f) {
        mp_nametag_split_height = 1.0f;
        for (m = mp_moby_instances; m < mp_moby_instances_last; m += 0x100) {
            if (*(s16 *)(m + 0xAA) == 0x1C57) {
                mp_nametag_split_height = *(f32 *)(m + 0x18) + 10.0f;
                break;
            }
        }
    }
    below_split = *(f32 *)(ratchet + 0xA8) < mp_nametag_split_height;
    for (sprite = 0; sprite < ((HeroSpriteQueue *)(ratchet + 0x1900))->n; sprite++) {
        HeroSpriteQueue *r = (HeroSpriteQueue *)(ratchet + 0x1900);
        fx_billboard_draw(r->v[sprite], r->a[sprite], r->b[sprite], r->c[sprite]);
    }
    if (*(u8 *)(ratchet + 0x24C9) == split_screen_view_index) {
        if (*(s16 *)(ratchet + 0x342) != 0) {
            f32 s = fast_sin((f32)*(s16 *)(ratchet + 0x342) * 3.1415927f / 15.0f);
            screen_fill_rgba_mp(0xAA, 0, 0, (s32)((s * 0.5f + 0.5f) * 80.0f));
            packet_set_gs_register(0x47, 0x5360B);
        }
        saved_font = font_index_mp;
        font_select(1);
        if (mp_match_settings_ptr != 0 && mp_match_settings_ptr[0x19F] == 0) {
            return;
        }
        for (i = 0; i < 8; i++) {
            u8 *other = mp_player_objects[i];
            if (other == 0 || other == ratchet) {
                continue;
            }
            if (below_split != (*(f32 *)(other + 0xA8) < mp_nametag_split_height)) {
                continue;
            }
            if (obf_is_00635270(other + 0x19E6, 0x14) && mp_player_objects[i][0x1A0A] != 0) {
                continue;
            }
            if (obf_is_00635270(mp_player_objects[i] + 0x19E4, 0x76)) {
                continue;
            }
            if (obf_is_00635270(mp_player_objects[i] + 0x19E7, 0x76) &&
                obf_is_00635270(mp_player_objects[i] + 0x19E4, 0x90)) {
                continue;
            }
            {
                vu0_v4 pos;
                vu0_v4 ofs;

                check_sight = 1;
                other = mp_player_objects[i];
                pos = *(vu0_v4 *)(other + 0xA0);
                vec_set_length(&ofs, *(u8 **)(other + 0x2524) + 0xE0, 1.75f);
                vec_add_ab(&pos, &pos, &ofs);
                if (mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)] == 0
                        ? *(void **)(ratchet + 0x24E8) == *(void **)(mp_player_objects[i] + 0x2524)
                        : *(void **)(ratchet + 0x122C) == *(void **)(mp_player_objects[i] + 0x2524) &&
                              *(f32 *)(ratchet + 0x1250) > 0.7f) {
                    check_sight = 0;
                } else {
                    if (obf_is_00635270(mp_player_objects[i] + 0x19E6, 3)) {
                        continue;
                    }
                    if (vec_distance_squared(&mp_game_cameras[split_screen_view_index], &pos) > 1225.0f) {
                        continue;
                    }
                }
                {
                    vu0_v4 dir;
                    u8 dead;

                    cam = &mp_game_cameras[split_screen_view_index];
                    vec_sub_ab(&dir, &pos, cam);
                    vec_set_length(&dir, &dir, 1.0f);
                    if (vec3_dot(&dir, (u8 *)&mp_game_cameras[split_screen_view_index] + 0x380) < 0.5f) {
                        continue;
                    }
                    world_to_screen((f32 *)&dir, &pos);
                    x = (dir.x - (f32)screen_left_fixed) * 0.0625f;
                    y = (dir.y - (f32)screen_top_fixed) * 0.0625f;
                    if (x > letterbox_right_x + 0x40 || x < -0x40 || y > letterbox_bottom_y + 0x40 || y < -0x40) {
                        continue;
                    }
                    color = team_color_rgba(*(s32 *)(mp_player_objects[i] + 0x2548));
                    if (mp_nametag_sight_phase == (i & 3)) {
                        visible = 1;
                        if (check_sight) {
                            if (coll_line(&mp_game_cameras[split_screen_view_index], &pos, 0x82, 0, 0) != 0) {
                                s32 hit = coll_hit_moby[0];
                                visible = 0;
                                if (hit != 0) {
                                    u8 *t = *(u8 **)(mp_player_objects[i] + 0x2528);
                                    if (t != 0 && *(s32 *)(t + 0x2D0) != 0) {
                                        visible = hit == *(s32 *)(t + 0x2D0);
                                    }
                                }
                            }
                        }
                        mp_nametag_visible[split_screen_view_index][i] = visible;
                    }
                    if (mp_nametag_visible[split_screen_view_index][i] == 0) {
                        continue;
                    }
                    dead = obf_le_00635270(mp_player_objects[i] + 0x2476, 0.0f);
                    if (dead ||
                        obf_is_00635270(mp_player_objects[i] + 0x19E4, 0x39) ||
                        obf_is_00635270(mp_player_objects[i] + 0x19E4, 0x90)) {
                        color = colour_lerp(color, 0x80002000, 0.5f);
                    }
                    {
                        char text[32];

                        names = (MpPlayerNameTable *)mp_match_settings_ptr;
                        if (names->tag[i][0] != 0) {
                            mp_snprintf(text, 0x17, mp_nametag_tag_format, names->name[i], names->tag[i]);
                        } else {
                            mp_strncpy(text, names->name[i], 0xF);
                        }
                        text[0x18] = 0;
                        packet_set_gs_register(0x42, 0x8000000044UL);
                        ((s32 (*)(s32, s32, unsigned long, char *, s32))font_draw_centered_no_shadow)(x, y - 3, 0x80000000UL, text, -1);
                        ((s32 (*)(s32, s32, unsigned long, char *, s32))font_draw_centered_no_shadow)(x - 1, y - 4, color, text, -1);
                        packet_set_gs_register(0x47, 0x5360B);
                    }
                }
            }
        }
        font_select(saved_font);
    }
    draw_environment_emit_mp();
    font_textures_invalidate();
}
/* localdecomp:end func_L39_00635270 */
