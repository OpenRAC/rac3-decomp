#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/ui_types.h"
#include "structs/enemy.h"

typedef void (*Func00325CE8Cb)(void *, s32, s32);


/* declared by functions of L01_003241A0.c, which this file was cut from */
extern struct DamageRecord *moby_damage_record(void *);
extern u8 hero_position[];
extern f32 mission_hud_x;
extern f32 mission_hud_y;

/* localdecomp:start func_L01_00328598 */
/* from `radar_l09_draw_blip` (src/levels/09_tyhrranosis/ui/radar_l09_draw_blip.c) */
#include "vu0.h"
extern u8 mirror_mode_active;
extern f32 gui_screen_width_l01;
extern f32 gui_screen_height_l01;
__asm__(".extern D_L01_001DC0E8, 16");
__asm__(".extern D_L01_001DC0EC, 16");
__asm__(".extern D_L01_001DCA34, 4");
__asm__(".extern D_L01_001DCA38, 4");
extern f32 radar_max_range;
__asm__(".extern D_L01_001DCA44, 4");
extern f32 radar_min_range;
__asm__(".extern D_L01_001DCA48, 4");
extern f32 radar_blip_scale_x;
__asm__(".extern D_L01_001DCA4C, 4");
extern f32 radar_blip_scale_y;
__asm__(".extern D_L01_001DCA50, 4");
extern f32 radar_screen_radius;
__asm__(".extern D_L01_001DCA54, 4");
extern f32 radar_blip_half_size_damage_type0;
__asm__(".extern D_L01_001DCA58, 4");
extern f32 radar_blip_half_size_default;
__asm__(".extern D_L01_001DCA5C, 4");
extern f32 radar_blip_half_size_damage_type2;
__asm__(".extern D_L01_001DCA60, 4");
extern f32 radar_blip_half_size_damage_type3;
__asm__(".extern D_L01_001DCA64, 4");
extern f32 radar_blip_half_size_kind3_bonus;
__asm__(".extern D_L01_001DCA68, 4");
extern s32 radar_blip_texture_size;
__asm__(".extern D_L01_001DCA80, 4");
__asm__(".extern D_L01_001DCA88, 8");
extern s32 radar_blip_colors[] __attribute__((section(".sdata")));
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);

/* Draws one radar marker for a moby: its offset from the hero, flattened to the camera plane,
   clamped in range and drawn as a textured square. The marker kind picks the color; the class in
   its damage record picks the size. */
void radar_draw_blip(struct Moby *moby, s32 kind, void *view_dir, void *view_matrix, long texture) {
    vu0_v4 offset;
    vu0_v4 along_view;
    vu0_v4 screen_pos;
    f32 half_size;
    f32 distance;
    f32 scale;
    struct DamageRecord *damage;

    half_size = radar_blip_half_size_default;
    damage = moby_damage_record(moby);
    if (damage != 0) {
        switch (damage->unk_08) {
        case 0:
            half_size = radar_blip_half_size_damage_type0;
            break;
        case 2:
            half_size = radar_blip_half_size_damage_type2;
            break;
        case 3:
            half_size = radar_blip_half_size_damage_type3;
            break;
        }
    }
    if (kind == 3) {
        half_size += radar_blip_half_size_kind3_bonus;
    }
    vec_sub_ab(&offset, &moby->position, hero_position);
    scale = vec3_dot(&offset, view_dir);
    vec_scale(&along_view, view_dir, scale);
    vec_sub_ab(&offset, &offset, &along_view);
    distance = vec_length(&offset);
    if (distance > radar_max_range) {
        distance = radar_max_range;
    } else if (distance < radar_min_range) {
        distance = radar_min_range;
    }
    scale = distance * (1.0f / radar_max_range);
    vec_rotate_by_matrix(&offset, &offset, view_matrix);
    vec_set_length(&screen_pos, &offset, scale * radar_screen_radius);
    if (mirror_mode_active) {
        screen_pos.x = -screen_pos.x;
    }
    screen_pos.x = screen_pos.x * radar_blip_scale_x + mission_hud_x - half_size;
    screen_pos.y = screen_pos.y * radar_blip_scale_y + mission_hud_y - half_size;
    fx_screen_rect_textured((s32)(screen_pos.x * gui_screen_width_l01), (s32)(screen_pos.y * gui_screen_height_l01), (s32)((half_size + half_size) * gui_screen_width_l01),
                  (s32)((half_size + half_size) * gui_screen_height_l01), 0, 0, radar_blip_texture_size, radar_blip_texture_size, radar_blip_colors[kind], texture);
}
/* localdecomp:end func_L01_00328598 */

/* localdecomp:start func_L01_003287D8 */
extern void fill_words(void *, s32, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void vec3_cross(void *, void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void matrix_invert_rotation(void *, void *);
extern long fx_tex0(s32);
extern s32 hud_get_texture(s32, s32);
extern void hud_draw_sprite_rotated(s32, s32 *, f32, f32, f32, f32, f32);
extern s32 moby_pool_link(void *);
extern s32 mission_controller_get(void);
extern void *mission_class_interface_get(void);
extern u8 *challenge_round_cuboid_position(void);
extern u8 *hero_moby[];
extern s32 screen_width;
extern s32 screen_height;
__asm__(".extern D_001D4BC0, 16");
__asm__(".extern D_001D4BC4, 16");
extern vu0_q radar_reference_axis;
__asm__(".extern D_L01_001E2DD0, 16");
extern f32 radar_dial_half_width;
extern f32 radar_dial_half_height;
extern f32 radar_dial_center_x;
extern f32 radar_dial_center_y;
extern s32 radar_blip_texture_index;
extern s32 radar_dial_color;
__asm__(".extern D_L01_001DCA8C, 16");
extern s32 radar_target_blip_color;
__asm__(".extern D_L01_001DCA94, 16");
extern s32 radar_blip_kind_order[] __attribute__((section(".sdata")));

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ void *moby;
} RadarDrawBlipLink;

typedef struct {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ void *unk_68;
} RadarDrawBlipMissionControllerGet;


__asm__(".extern D_L01_001DCA98, 8");
__asm__(".extern D_L01_001DCA6C, 4");
__asm__(".extern D_L01_001DCA70, 4");
__asm__(".extern D_L01_001DCA74, 4");
__asm__(".extern D_L01_001DCA78, 4");
__asm__(".extern D_L01_001DCA7C, 4");

/* Draws the radar: the background rectangle, then a marker for every live pooled moby (and those
   on the list at data +0x60) whose class reports a kind, in the kind order of `radar_blip_kind_order`,
   and finally one for the position `challenge_round_cuboid_position` returns. */
void radar_draw(void) {
    s32 pending_kinds[4];
    s32 pending_by_slot[16][4];
    s32 pending_extra[4];
    vu0_v4 view_dir;
    vu0_v4 angles;
    vu0_v4 basis[3];
    vu0_v4 view_matrix;
    vu0_v4 v190;
    vu0_v4 v1A0;
    RadarColorQuad tint;
    vu0_v4 size;
    vu0_v4 screen_pos;
    long texture;
    RadarEnemyPools *data;
    s32 i;
    s32 j;
    s32 k;
    s32 kind;
    struct Moby *moby;
    struct Moby *head;
    RadarClassVtable *iface;
    RadarDrawBlipLink *link;
    u8 *p;

    fill_words(pending_kinds, 0, sizeof(pending_kinds));
    fill_words(pending_by_slot, 0, sizeof(pending_by_slot));
    fill_words(pending_extra, 0, sizeof(pending_extra));
    data = (((RadarDrawBlipMissionControllerGet *)mission_controller_get())->unk_68);
    texture = fx_tex0(radar_blip_texture_index);
    qzero(&angles);
    angles.z = -1.5707964f;
    mat3_from_euler_vu0(basis, &angles);
    view_dir = ((struct Moby *)hero_moby[0])->matrix[2];
    *(vu0_q *)&v190 = radar_reference_axis;
    v1A0 = view_dir;
    vec3_cross(&view_matrix, &v190, &v1A0);
    vec_set_length(&view_matrix, &view_matrix, 1.0f);
    matrix_multiply(&view_matrix, &view_matrix, basis);
    matrix_invert_rotation(&view_matrix, &view_matrix);
    {
        f32 w;
        f32 h;
        w = (radar_dial_half_width + radar_dial_half_width) * (f32)screen_width;
        h = (radar_dial_half_height + radar_dial_half_height) * (f32)screen_height;
        size.x = (radar_dial_center_x - radar_dial_half_width) * (f32)screen_width;
        size.y = (radar_dial_center_y - radar_dial_half_height) * (f32)screen_height;
        tint.w[3] = radar_dial_color;
        tint.w[2] = radar_dial_color;
        tint.w[1] = radar_dial_color;
        tint.w[0] = radar_dial_color;
        hud_draw_sprite_rotated(hud_get_texture(0xE99A, 3), tint.w, size.x, size.y, w, h, 0.0f);
    }
    k = radar_blip_kind_order[0];
    for (i = 0; i < 16; i++) {
        head = data->head[i];
        if (head != 0) {
            iface = data->vt[i];
            if (iface->fn10 != 0) {
                moby = head;
                do {
                    link = (u8 *)moby_pool_link(moby);
                    kind = iface->fn10(moby);
                    if (kind != 0) {
                        if (iface->fn8(moby) == 0) {
                            if ((*(unsigned long *)&moby->update_dist & (0x8208UL << 29)) != (0x8200UL << 23) || moby->collision != 0) {
                                if (kind == k) {
                                    radar_draw_blip(moby, kind, &view_dir, &view_matrix, texture);
                                } else {
                                    pending_kinds[kind] = 1;
                                    pending_by_slot[i][kind] = 1;
                                }
                            }
                        }
                    }
                    moby = (link->moby);
                } while (moby != 0);
            }
        }
    }
    if (data->moby != 0) {
        iface = mission_class_interface_get();
        moby = data->moby;
        if (moby != 0) {
            do {
                link = (u8 *)moby_pool_link(moby);
                kind = iface->fn10(moby);
                if (kind != 0) {
                    if (iface->fn8(moby) == 0) {
                        if (kind == k) {
                            radar_draw_blip(moby, kind, &view_dir, &view_matrix, texture);
                        } else {
                            pending_extra[kind] = 1;
                        }
                    }
                }
                moby = ((struct Moby *)link->moby);
            } while (moby != 0);
        }
    }
    for (j = 1; j < 4; j++) {
        k = radar_blip_kind_order[j];
        if (pending_kinds[k] != 0) {
            for (i = 0; i < 16; i++) {
                if (pending_by_slot[i][k] != 0) {
                    moby = data->head[i];
                    iface = data->vt[i];
                    if (moby != 0) {
                        do {
                            link = (u8 *)moby_pool_link(moby);
                            kind = iface->fn10(moby);
                            if (kind == k) {
                                if (iface->fn8(moby) == 0) {
                                    if ((*(unsigned long *)&moby->update_dist & (0x8208UL << 29)) != (0x8200UL << 23) || moby->collision != 0) {
                                        radar_draw_blip((u8 *)moby, kind, &view_dir, &view_matrix, texture);
                                    }
                                }
                            }
                            moby = ((struct Moby *)link->moby);
                        } while (moby != 0);
                    }
                }
            }
        }
    }
    if (data->moby != 0) {
        iface = mission_class_interface_get();
        for (j = 1; j < 4; j++) {
            k = radar_blip_kind_order[j];
            if (pending_extra[k] != 0) {
                moby = data->moby;
                if (moby != 0) {
                    do {
                        link = (u8 *)moby_pool_link(moby);
                        kind = iface->fn10(moby);
                        if (kind != 0) {
                            if (iface->fn8(moby) == 0) {
                                if (kind == k) {
                                    radar_draw_blip((u8 *)moby, kind, &view_dir, &view_matrix, texture);
                                } else {
                                    pending_extra[kind] = 1;
                                }
                            }
                        }
                        moby = ((struct Moby *)link->moby);
                    } while (moby != 0);
                }
            }
        }
    }
    p = challenge_round_cuboid_position();
    if (p != 0) {
        f32 len;
        f32 s;
        f32 kk;
        s32 sz;
        vec_sub_ab(&tint.v, p, hero_position);
        s = vec3_dot(&tint.v, &view_dir);
        vec_scale(&size, &view_dir, s);
        vec_sub_ab(&tint.v, &tint.v, &size);
        len = vec_length(&tint.v);
        if (len > radar_max_range) {
            len = radar_max_range;
        } else if (len < radar_min_range) {
            len = radar_min_range;
        }
        s = len * (1.0f / radar_max_range);
        vec_rotate_by_matrix(&tint.v, &tint.v, &view_matrix);
        vec_set_length(&screen_pos, &tint.v, s * radar_screen_radius);
        sz = radar_blip_texture_size;
        screen_pos.x = screen_pos.x * radar_blip_scale_x + mission_hud_x - radar_blip_half_size_default;
        screen_pos.y = screen_pos.y * radar_blip_scale_y + mission_hud_y - radar_blip_half_size_default;
        kk = radar_blip_half_size_default;
        fx_screen_rect_textured((s32)(screen_pos.x * gui_screen_width_l01), (s32)(screen_pos.y * gui_screen_height_l01), (s32)((kk + kk) * gui_screen_width_l01),
                      (s32)((kk + kk) * gui_screen_height_l01), 0, 0, sz, sz, radar_target_blip_color, texture);
    }
}
/* localdecomp:end func_L01_003287D8 */
