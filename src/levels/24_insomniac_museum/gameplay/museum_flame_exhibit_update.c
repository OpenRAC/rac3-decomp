#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l24_001df51c.h"

typedef struct { char b[28]; } B28;

/* localdecomp:start func_L24_0034A2C8 */
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    f32 delay;
    s32 life;
    s32 red;
    s32 green;
    s32 blue;
    s32 x20;
    s32 x24;
    s32 x28;
    f32 x2C;
    f32 x30;
    f32 x34;
    s32 x38;
    u8 *menu;
    s32 texture_set;
    s32 texture_index;
    s32 cuboid;
    s16 delay_min;
    s16 delay_max;
    s32 trigger_moby;
    f32 start_z;
} MuseumFlameVars;

extern s32 level_current;
extern u8 *hero_pad;
extern u8 hero_position[];
extern void *hero_ground_moby[];
__asm__(".extern D_L24_001DF51C, 4");
extern u8 *moby_array;
extern u8 *particle_texture_sets_museum[];
extern char flame_menu_label_height[];
extern char flame_menu_label_velocity_x[];
extern char flame_menu_label_velocity_y[];
extern char flame_menu_label_velocity_z[];
extern char flame_menu_label_lifespan[];
extern char flame_menu_label_red[];
extern char flame_menu_label_green[];
extern char flame_menu_label_blue[];
extern char flame_menu_label_rotation_speed[];
extern char flame_menu_label_init_opacity[];
extern char flame_menu_label_end_opacity[];
extern char flame_menu_label_init_scale[];
extern char flame_menu_label_end_scale[];
extern char flame_menu_label_gravity[];
extern char flame_menu_label_texture_set[];
extern char flame_menu_label_texture_index[];
extern char flame_menu_label_delay_min[];
extern char flame_menu_label_delay_max[];
extern s32 rand_int(s32, s32);
extern s32 point_in_cuboid(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void message_slot_release(s32, s32);
extern s32 moby_state_entered(void *);
extern u8 *tweak_menu_create(void *);
extern void MuseumTweakMenuAddItem(void *, void *, void *, s32, s32, s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Update of a tweakable flame exhibit. State 1 waits for the hero to stand on its trigger moby
   or in its cuboid and press triangle, state 2 shows a tweak menu for the flame's values; in
   every state it emits a flame particle after a random delay. */
void museum_flame_exhibit_update(u8 *moby) {
    MuseumFlameVars *pvars = *(MuseumFlameVars **)(moby + 0x68);
    u8 *flame;

    switch (moby[0x20]) {
    case 0:
        if (pvars->delay_max < 0) {
            pvars->delay_max = 0;
        }
        if (pvars->delay_min > pvars->delay_max) {
            pvars->delay_min = pvars->delay_max;
        } else if (pvars->delay_min < 0) {
            pvars->delay_min = 0;
        }
        pvars->delay = rand_int(pvars->delay_min, pvars->delay_max);
        moby[0x30] = 0x40;
        *(s16 *)(moby + 0x32) = 0x40;
        pvars->start_z = *(f32 *)(moby + 0x18);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if ((pvars->trigger_moby != -1 && hero_ground_moby[0] != 0 && hero_ground_moby[0] == moby_array + (pvars->trigger_moby << 8))
            || (pvars->cuboid != -1 && point_in_cuboid(hero_position, pvars->cuboid, 0) != 0)) {
            message_slot_show(0, 1, 0x1235, 1, 0, 0, 0);
            if (*(s32 *)(hero_pad + 0x1A4) & 0x10) {
                message_slot_release(0, 1);
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            pvars->menu = tweak_menu_create(moby);
            if (level_current == 0x18) {
                MuseumTweakMenuAddItem(pvars->menu, moby + 0x18, flame_menu_label_height, 1, pvars->start_z, pvars->start_z + 5.0f);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->x0, flame_menu_label_velocity_x, 1, -1, 1);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->x4, flame_menu_label_velocity_y, 1, -1, 1);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->x8, flame_menu_label_velocity_z, 1, -1, 1);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->life, flame_menu_label_lifespan, 0, 0, 30);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->red, flame_menu_label_red, 0, 0, 255);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->green, flame_menu_label_green, 0, 0, 255);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->blue, flame_menu_label_blue, 0, 0, 255);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->x20, flame_menu_label_rotation_speed, 0, -100, 100);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->x24, flame_menu_label_init_opacity, 0, 0, 127);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->x28, flame_menu_label_end_opacity, 0, 0, 127);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->x2C, flame_menu_label_init_scale, 1, 0, 1000);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->x30, flame_menu_label_end_scale, 1, 0, 1000);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->x34, flame_menu_label_gravity, 1, -1, 1);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->texture_set, flame_menu_label_texture_set, 0, 0, 103);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->texture_index, flame_menu_label_texture_index, 0, 0, 20);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->delay_min, flame_menu_label_delay_min, 3, 2, 60);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->delay_max, flame_menu_label_delay_max, 3, 2, 60);
            } else {
                MuseumTweakMenuAddItem(pvars->menu, &pvars->x0, flame_menu_label_velocity_x, 1, -1000, 1000);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->x4, flame_menu_label_velocity_y, 1, -1000, 1000);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->x8, flame_menu_label_velocity_z, 1, -1000, 1000);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->life, flame_menu_label_lifespan, 0, 0, 50);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->red, flame_menu_label_red, 0, 0, 255);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->green, flame_menu_label_green, 0, 0, 255);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->blue, flame_menu_label_blue, 0, 0, 255);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->x20, flame_menu_label_rotation_speed, 0, -1000, 1000);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->x24, flame_menu_label_init_opacity, 0, 0, 127);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->x28, flame_menu_label_end_opacity, 0, 0, 127);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->x2C, flame_menu_label_init_scale, 1, 0, 1000);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->x30, flame_menu_label_end_scale, 1, 0, 1000);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->x34, flame_menu_label_gravity, 1, -1000, 1000);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->texture_set, flame_menu_label_texture_set, 0, 0, 103);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->texture_index, flame_menu_label_texture_index, 0, 0, 20);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->delay_min, flame_menu_label_delay_min, 3, 0, 1000);
                MuseumTweakMenuAddItem(pvars->menu, &pvars->delay_max, flame_menu_label_delay_max, 3, 0, 1000);
            }
        }
        if (pvars->menu == 0 || *(s16 *)(pvars->menu + 0xAA) != 0x118A || pvars->menu[0x20] == 0xFE || pvars->menu[0x20] == 0xFD) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }

    if (pvars->delay-- == 0.0f) {
        if (pvars->delay_min > pvars->delay_max) {
            pvars->delay_min = pvars->delay_max;
        } else if (pvars->delay_min < 0) {
            pvars->delay_min = 0;
        }
        pvars->delay = rand_int(pvars->delay_min, pvars->delay_max);
        flame = particle_spawn_flame(moby + 0x10, pvars, (pvars->life * 5 + 2) / 6,
                              (pvars->blue << 16) | (pvars->green << 8) | pvars->red,
                              pvars->x20, pvars->x24, pvars->x28,
                              pvars->x2C * 210000.0f, pvars->x30 * 210000.0f, pvars->x34, pvars->x38);
        if (flame != 0) {
            flame[9] = 0xFF;
            flame[2] = particle_texture_sets_museum[pvars->texture_set][pvars->texture_index];
        }
    }
}
/* localdecomp:end func_L24_0034A2C8 */

/* localdecomp:start func_L24_0034AA48 */
typedef union { u32 w; u8 c[4]; } InfoPointColor;
__asm__(".extern D_L24_001DD2D0, 4");
extern InfoPointColor museum_info_category_colors[] __attribute__((section(".sdata")));
__asm__(".extern D_L24_001DD34C, 4");
__asm__(".extern D_L24_001DD350, 4");
extern f32 museum_info_bob_height __attribute__((section(".sdata")));
extern f32 museum_info_bob_speed __attribute__((section(".sdata")));
extern s32 museum_info_categories[];
extern s32 museum_info_description_ids[];
extern void *hero_ground_moby[];
extern u8 hero[];
extern u8 *hero_pad;
extern s32 level_frame_count_museum;
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(void *, void *);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void rand_seed_set(s32);
extern s32 rand_below(s32);
extern void moby_set_state(void *, s32, s32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void draw_callback_add(void *, void *);
extern void museum_info_title_draw(u8 *obj);
extern void museum_info_description_draw(u8 *obj);
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern f32 angle_add(f32, f32);
extern s32 PulseColor(f32, s32, s32);
extern void moby_update_bounds(void *);

/* Packs four channel values into a color word with red in the low byte. */
static __inline__ u32 rgba_0034AA48(s32 red, s32 green, s32 blue, s32 alpha) {
    return (alpha << 24) | (blue << 16) | (green << 8) | red;
}

/* Update of a bobbing, glowing museum info point for one of 23 entries (a random one if the
   index is out of range). While the hero stands on its pad it shows the entry's title, and
   triangle opens the description; the description closes on triangle or after 600 frames. */
void museum_info_point_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    InfoPointColor *color;
    s32 period;
    s32 glow;
    s32 red, green, blue, alpha;

    switch (moby[0x20]) {
    case 0:
        *(f32 *)(moby + 0x18) = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f);
        if (*(s32 *)(pvars + 0x1C) != 0) {
            u8 *pad = moby_spawn(0x19E0, 0x80);
            *(u8 **)(pvars + 0x10) = pad;
            if (pad != 0) {
                *(u16 *)(pad + 0x34) |= 0x10;
                moby_follow_parent(*(u8 **)(pvars + 0x10), moby);
                (*(u8 **)(pvars + 0x10))[0x21] = moby[0x21];
            }
        }
        *(f32 *)(moby + 0x18) += rand_range(0.0f, 0.5f) * 2.0f + 3.0f;
        *(f32 *)(moby + 0xF8) += (f32)rand_int(0, 0x5A) * 0.017453292f;
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
        *(f32 *)(pvars + 0xC) = *(f32 *)(moby + 0x18);
        if (*(u32 *)pvars >= 0x17) {
            rand_seed_set(*(volatile s32 *)0x10000800);
            *(s32 *)pvars = rand_below(0x17);
            *(s32 *)(pvars + 0x1C) = 0;
        }
        *(s16 *)(moby + 0x7C) = 1 << museum_info_categories[*(s32 *)pvars];
        *(InfoPointColor *)(pvars + 0x14) = museum_info_category_colors[museum_info_categories[*(s32 *)pvars]];
        color = &museum_info_category_colors[museum_info_categories[*(s32 *)pvars]];
        alpha = color->w >> 24;
        alpha >>= 1;
        red = color->w & 0xFF;
        green = color->c[1];
        blue = color->c[2];
        *(s32 *)(pvars + 0x18) = rgba_0034AA48(red >> 1, green >> 1, blue >> 1, alpha);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (*(s32 *)(pvars + 0x1C) != 0 && *(void **)(pvars + 0x10) != 0) {
            if (hero_ground_moby[0] != 0 && hero_ground_moby[0] == *(void **)(pvars + 0x10)) {
                if (museum_info_description_ids[*(s32 *)pvars] != 0) {
                    message_slot_show(0, 0xD, 0x16FF, 1, 0, 0, 0);
                    if (*(s32 *)(hero_pad + 0x1A4) & 0x10) {
                        moby_set_state(moby, 2, -1);
                    }
                }
                draw_callback_add(museum_info_title_draw, moby);
            }
        }
        break;
    case 2:
        hero[0x25ED] = 1;
        *(s16 *)(hero + 0x1E0) = 5;
        draw_callback_add(museum_info_description_draw, moby);
        if ((*(s32 *)(hero_pad + 0x1A4) & 0x10) || *(u16 *)(moby + 0x96) >= 600) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    moby_bob(moby, pvars + 4, pvars + 8, museum_info_bob_height, museum_info_bob_speed * 0.017453292f * 0.020000001f, *(f32 *)(pvars + 0xC));
    *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), 0.017453292f);
    *(u16 *)(moby + 0x96) = 0;
    if (moby[0x31] != 0) {
        period = 100;
        glow = PulseColor((f32)(level_frame_count_museum % period) * 6.2831855f / (f32)period - 3.1415927f,
                              *(s32 *)(pvars + 0x14), *(s32 *)(pvars + 0x18));
        *(s32 *)(moby + 0x78) = glow;
        if (*(u8 **)(pvars + 0x10) != 0) {
            *(s32 *)(*(u8 **)(pvars + 0x10) + 0x78) = glow;
            moby_update_bounds(*(u8 **)(pvars + 0x10));
        }
    }
    *(u16 *)(moby + 0x96) += 1;
}
/* localdecomp:end func_L24_0034AA48 */

/* localdecomp:start func_L24_0034AE40 */
extern B28 museum_info_description_box;
extern s32 museum_info_description_ids[];
extern s32 text_get(s32 a);
extern void gui_draw_framed_message(void *buf, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
extern void packet_set_gs_register(s32, unsigned long);
extern void font_textures_invalidate(void);

/* Draw callback of the museum info point: draws the description text of its entry. */
void museum_info_description_draw(u8 *moby) {
    s32 *entry = *(s32 **)(moby + 0x68);
    B28 box = museum_info_description_box;
    s32 text = text_get(museum_info_description_ids[*entry]);
    gui_draw_framed_message(&box, 0x80F0F0F0, text, 1, 0, -1, 0, 0, 0, 0);
    packet_set_gs_register(0x47, 0x5360B);
    font_textures_invalidate();
}
/* localdecomp:end func_L24_0034AE40 */

/* localdecomp:start func_L24_0034AF10 */
extern B28 museum_info_title_box;
extern s32 museum_info_categories[];
__asm__(".extern D_001DD310_sda, 8");
extern s32 D_001DD310_sda[2];
extern s32 text_get(s32 a);
extern void gui_draw_framed_message(void *buf, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
extern void packet_set_gs_register(s32, unsigned long);
extern void font_textures_invalidate(void);

/* Draw callback of the museum info point: draws the title that belongs to its entry's category. */
void museum_info_title_draw(u8 *moby) {
    s32 *title_ids = D_001DD310_sda;
    s32 category = museum_info_categories[**(s32 **)(moby + 0x68)];
    B28 box = museum_info_title_box;
    s32 text = text_get(title_ids[category]);
    gui_draw_framed_message(&box, 0x80F0F0F0, text, 1, 0, -1, 0, 0, 0, 0);
    packet_set_gs_register(0x47, 0x5360B);
    font_textures_invalidate();
}
/* localdecomp:end func_L24_0034AF10 */

/* localdecomp:start func_L24_0034AFF0 */
/* PAL port of the NTSC-U match src/us/levels/func_L24_0034A1B8.c: PAL's frame counts are 5/6 and its rates 6/5 of NTSC-U's */
extern s32 chain_arm_walker_damage(u8 *obj);
extern void chain_arms_targets_update(u8 *), chain_arms_points_ease(u8 *), chain_arms_place_and_damage(u8 *), chain_arm_walker_tick_timers(void *), chain_arm_walker_kill(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
void death_list_add(s32, s32, s32);
extern s32 rand_int(s32, s32), rand_below(s32);
extern void approach_float(void *, f32, f32);
extern void walker_step_facing_point(void *, void *);
extern f32 fast_atan2(f32, f32);
extern void walker_turn_towards(void *, f32);
extern f32 moby_anim_frame_number(void *);
extern s32 D_001DD39C_sda, D_001DD3A0_sda;
__asm__(".extern D_001DD39C_sda, 4");
__asm__(".extern D_001DD3A0_sda, 4");
typedef struct { u8 pad[0x80]; f32 x, y; } ChainWalkerHeroXY;
extern u8 hero_position[];
/* Update of a walking fighter with two chain arms: runs its animation and state machine (turning
   to face the hero, rising and dropping, reaching out with the arms) and then moves, damages and
   draws the arms. The float at pvars+0x584 is how far the arms are extended. */
void chain_arm_walker_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (chain_arm_walker_damage(moby)) return;
    if (!*(s32 *)(pvars + 0x588)) {
        chain_arms_targets_update(moby);
        chain_arms_points_ease(moby);
        chain_arms_place_and_damage(moby);
        return;
    }
    switch (moby[0x95]) {
    case 0:
        if (*(s16 *)(pvars + 0x234) == 1) {
            *(f32 *)(pvars + 0x584) = 0.5f;
            if (moby[0x43] != 5) moby_anim_blend(moby, 5, 0, 4);
            moby_set_state(moby, 3, 2);
        } else if (*(s32 *)(pvars + 0x4b8)) {
            moby_set_state(moby, 2, 1);
            *(s32 *)(pvars + 0x4b8) = 0;
            if (*(s32 *)(pvars + 0x4b0) < 250) *(s32 *)(pvars + 0x4b0) = (rand_int(480, 600) * 5 + 2) / 6;
        }
        break;
    case 1:
        if (*(s16 *)(pvars + 0x234) == 1) moby_set_state(moby, 5, 2);
        else if (!*(s32 *)(pvars + 0x4b0)) moby_set_state(moby, 1, 0);
        break;
    case 2:
        break;
    case 3:
        approach_float(pvars + 0x584, 0.6f, 0.040000003f);
        if (moby[0x60] & 2) {
            chain_arm_walker_kill(moby);
            death_list_add((s32)moby, 0, 0);
            return;
        }
        break;
    }
    switch (moby[0x20]) {
    case 1: break;
    case 2: break;
    case 3:
        if (moby[0x60] & 2) {
            if (moby[0x43] != 2) moby_anim_blend(moby, 2, 0, 4);
            moby_set_state(moby, 5, -1);
            D_001DD39C_sda = 0;
        }
        break;
    case 4:
        approach_float(pvars + 0x584, 0.6f, 0.040000003f);
        walker_step_facing_point(moby, hero_position);
        moby_set_state(moby, 5, -1);
        if (moby[0x43] != 2) moby_anim_blend(moby, 2, 0, 5);
        if (!rand_below(4)) {
            if (moby[0x43] != 15) moby_anim_blend(moby, 15, 0, 5);
        }
        break;
    case 5:
        walker_turn_towards(moby, fast_atan2((*(ChainWalkerHeroXY *)&hero).x - *(f32 *)(moby + 0x10), (*(ChainWalkerHeroXY *)&hero).y - *(f32 *)(moby + 0x14)));
        approach_float(pvars + 0x584, 1.6f, 0.035000004f);
        if (moby[0x60] & 2) {
            moby_set_state(moby, 6, -1);
            if (moby[0x43] != 7) moby_anim_blend(moby, 7, 0, 8);
            if (D_001DD39C_sda) {
                if (moby[0x43] != 6) moby_anim_blend(moby, 6, 0, 8);
                moby_set_state(moby, 7, -1);
                if (D_001DD39C_sda == 2 && rand_below(10)) {
                    if (moby[0x43] != rand_below(2) + 4) moby_anim_blend(moby, rand_below(2) + 4, 0, 8);
                }
            }
        }
        break;
    case 7:
        if (moby_anim_frame_number(moby) < 125.0f && (moby[0x42] == 6 || moby[0x43] == 6)) {
            approach_float(pvars + 0x584, 0.0f, 0.080000006f);
        } else if (moby[0x42] == 6) {
            approach_float(pvars + 0x584, 0.6f, 0.080000006f);
        } else {
            approach_float(pvars + 0x584, 0.6f, 0.8000001f);
        }
        if (moby[0x60] & 2) {
            if (moby[0x43] != 5) moby_anim_blend(moby, 5, 0, 4);
            moby_set_state(moby, 3, 2);
        }
        break;
    case 6:
        approach_float(pvars + 0x584, 0.5f, 0.16000001f);
        if (moby[0x60] & 2) {
            if (moby[0x42] == 7) {
                moby_set_state(moby, 8, -1);
                if (moby[0x43] != 11) moby_anim_blend(moby, 11, 0, 8);
            } else if (D_001DD39C_sda == 2) {
                if (moby[0x43] != 5) moby_anim_blend(moby, 5, 0, 4);
                moby_set_state(moby, 3, 2);
            } else {
                moby_set_state(moby, 4, -1);
                if (moby[0x43] != 1) moby_anim_blend(moby, 1, 0, 8);
            }
        }
        break;
    case 8:
        approach_float(pvars + 0x584, 0.6f, 0.040000003f);
        if (moby[0x60] & 2) {
            if (moby[0x43] != 8) moby_anim_blend(moby, 8, 0, 8);
            moby_set_state(moby, 9, -1);
            D_001DD39C_sda = 1;
        }
        break;
    case 9:
        walker_turn_towards(moby, fast_atan2((*(ChainWalkerHeroXY *)&hero).x - *(f32 *)(moby + 0x10), (*(ChainWalkerHeroXY *)&hero).y - *(f32 *)(moby + 0x14)));
        if (*(f32 *)(pvars + 0x58c) + 3.0f < *(f32 *)(moby + 0x18)) {
            if (moby[0x43] != 10) moby_anim_blend(moby, 10, 0, 8);
            moby_set_state(moby, 12, -1);
            if (D_001DD3A0_sda) {
                if (moby[0x43] != 9) moby_anim_blend(moby, 9, 0, 8);
            }
        } else *(f32 *)(moby + 0x18) += 0.20000002f;
        break;
    case 12:
        walker_turn_towards(moby, fast_atan2((*(ChainWalkerHeroXY *)&hero).x - *(f32 *)(moby + 0x10), (*(ChainWalkerHeroXY *)&hero).y - *(f32 *)(moby + 0x14)));
        if (moby_anim_frame_number(moby) < 19.0f) {
            approach_float(pvars + 0x584, 0.7f, 0.060000002f);
        } else {
            approach_float(pvars + 0x584, 2.0f, 0.36f);
        }
        if (moby[0x60] & 2) {
            moby_set_state(moby, 11, -1);
            if (moby[0x43] != 13) moby_anim_blend(moby, 13, 0, 8);
            if (D_001DD3A0_sda) {
                if (moby[0x43] != 14) moby_anim_blend(moby, 14, 0, 8);
            }
        }
        break;
    case 11:
        walker_turn_towards(moby, fast_atan2((*(ChainWalkerHeroXY *)&hero).x - *(f32 *)(moby + 0x10), (*(ChainWalkerHeroXY *)&hero).y - *(f32 *)(moby + 0x14)));
        approach_float(pvars + 0x584, 0.6f, 0.120000005f);
        if (moby[0x60] & 2) {
            if (moby[0x43] != 8) moby_anim_blend(moby, 8, 0, 4);
            moby_set_state(moby, 9, -1);
            if (D_001DD3A0_sda) {
                moby_set_state(moby, 10, -1);
            }
            D_001DD3A0_sda = 1;
        }
        break;
    case 10:
        approach_float(pvars + 0x584, 0.5f, 0.040000003f);
        walker_turn_towards(moby, fast_atan2((*(ChainWalkerHeroXY *)&hero).x - *(f32 *)(moby + 0x10), (*(ChainWalkerHeroXY *)&hero).y - *(f32 *)(moby + 0x14)));
        if (*(f32 *)(moby + 0x18) <= *(f32 *)(pvars + 0x58c)) {
            if (moby[0x43] != 12) moby_anim_blend(moby, 12, 0, 8);
            moby_set_state(moby, 13, -1);
        } else *(f32 *)(moby + 0x18) -= 0.120000005f;
        break;
    case 13:
        if (moby[0x60] & 2) {
            if (moby[0x43] != 5) moby_anim_blend(moby, 5, 0, 8);
            moby_set_state(moby, 6, -1);
        }
        break;
    }
    chain_arms_targets_update(moby);
    chain_arms_points_ease(moby);
    chain_arms_place_and_damage(moby);
    chain_arm_walker_tick_timers(moby);
}
/* localdecomp:end func_L24_0034AFF0 */

/* localdecomp:start func_L24_0034B930 */
extern s32 chain_arm_walker_init(void *arg);
extern void moby_colour_pulse_update(void *, void *);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern f32 moby_hit_damage(void *, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void enemy_select_aim_target(u8 *, s32, s32, s32, f32, f32);

/* Per-frame damage handling of the chain-arm walker, initializing it first in state 0: takes
   hits off its health and switches it to state 0xE when that runs out. Returns 1 only if
   initialization says to skip the rest of the update. */
s32 chain_arm_walker_damage(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 hit;
    s32 cooled_down;
    f32 damage;

    if (moby[0x20] == 0) {
        if (chain_arm_walker_init(moby) != 0) {
            return 1;
        }
    }
    moby_colour_pulse_update(moby, pvars + 0x160);
    hit = damage_queue_get(moby, 0x10000, 0);
    cooled_down = timer_tick_short(pvars + 0x36);
    damage = moby_hit_damage(moby, cooled_down != 0 ? hit : 0);
    moby[0xA8] = 0xFF;
    *(f32 *)(pvars + 0x30) = *(f32 *)(pvars + 0x30) - damage;
    if (*(f32 *)(pvars + 0x30) <= 0.0f) {
        if (moby[0x43] != 3) {
            moby_anim_blend(moby, 3, 0, 0x11);
        }
        moby_set_state(moby, 0xE, 3);
    }
    enemy_select_aim_target(moby, *(s32 *)(pvars + 0x4A0), 0, 0, 30.0f, 10.0f);
    return 0;
}
/* localdecomp:end func_L24_0034B930 */

/* localdecomp:start func_L24_0034BA30 */
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void chain_arms_create(void *arg);
extern void chain_arms_points_init(u8 *obj);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
__asm__(".extern D_L24_001DD39C, 4");
__asm__(".extern D_L24_001DD3A0, 4");
extern s32 D_L24_001DD39C;
extern s32 D_L24_001DD3A0;

/* Sets up the chain-arm walker: health 100, walking limits, scale, the two arms and its first
   state. Returns 0. */
s32 chain_arm_walker_init(void *moby_arg) {
    u8 *moby = moby_arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 start_z;

    *(s32 *)(pvars + 0x580) = 0;
    D_L24_001DD39C = 0;
    start_z = *(f32 *)(moby + 0x18);
    D_L24_001DD3A0 = 0;
    *(f32 *)(pvars + 0x58C) = start_z;
    if (*(s16 *)(moby + 0xB2) == 0x34) {
        *(u16 *)(moby + 0x34) |= 0x8000;
    }
    pvars[0x1A8] = 3;
    *(f32 *)(pvars + 0x190) = 0.5f;
    pvars[0x170] = 0xE;
    pvars[0x176] = 3;
    *(f32 *)(pvars + 0x194) = 0.5f;
    *(f32 *)(pvars + 0x19C) = 0.15f;
    pvars[0x1D7] = 1;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 100;
        *(f32 *)(pvars + 0x30) = 100.0f;
    }
    *(f32 *)(pvars + 0x40) = 2.0f;
    *(f32 *)(pvars + 0x80) = 0.9599311f;
    *(f32 *)(pvars + 0xA0) = 1.4835298f;
    *(f32 *)(pvars + 0x9C) = 0.002f;
    *(f32 *)(pvars + 0xA4) = 1.5f;
    *(f32 *)(pvars + 0x74) = 4.5f;
    *(f32 *)(pvars + 0x70) = 6.0f;
    walker_set_params(moby, 0.0048f, 0.120000005f, 0.0069813174f, 0.47472957f);
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.75f;
    *(s32 *)(pvars + 0x584) = 0;
    chain_arms_create(moby);
    chain_arms_points_init(moby);
    moby_set_state(moby, 1, 0);
    if (moby[0x43] != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L24_0034BA30 */

/* localdecomp:start func_L24_0034BBD8 */
void moby_killed(s32, s32, s32);
void death_list_add(s32, s32, s32);

/* Kills the chain-arm walker and adds all ten arm link mobys to the death list. */
void chain_arm_walker_kill(void *moby) {
    s32 *link;
    s32 *pvars;
    s32 remaining;

    pvars = *(s32 **)((u8 *)moby + 0x68);
    moby_killed((s32)moby, 0, 3);
    link = (s32 *)((u8 *)pvars + 0x560);
    remaining = 4;
    do {
        death_list_add(link[-8], 0, 0);
        remaining--;
        death_list_add(link[0], 0, 0);
        link++;
    } while (remaining >= 0);
}
/* localdecomp:end func_L24_0034BBD8 */

/* localdecomp:start func_L24_0034BC48 */
#include "vu0.h"
extern void fill_words(void *, s32, s32);
extern void joint_layer_hook(void *, s32, void *);
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(void *, void *);
extern void moby_set_colour(void *, s32, s32, s32);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern void moby_point_position(void *, s32, void *);

/* Builds the two arms: shrinks two of the walker's joints (hooks at pvars+0x500 and +0x4C0)
   almost to nothing and hangs a chain of five link mobys (classes 0x1838 to 0x183C) in their
   place. */
void chain_arms_create(void *moby_arg) {
    u8 *moby = moby_arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 right_tip[4];
    f32 left_tip[4];
    u8 **left_links;
    u8 **right_links;
    s32 i;
    s32 j;

    fill_words(pvars + 0x500, 0, 0x40);
    fill_words(pvars + 0x4C0, 0, 0x40);
    joint_layer_hook(moby, 1, pvars + 0x500);
    joint_layer_hook(moby, 0, pvars + 0x4C0);
    *(f32 *)(pvars + 0x528) = 0.0001f;
    *(f32 *)(pvars + 0x524) = 0.0001f;
    *(f32 *)(pvars + 0x520) = 0.0001f;
    *(f32 *)(pvars + 0x4E8) = 0.0001f;
    *(f32 *)(pvars + 0x4E4) = 0.0001f;
    *(f32 *)(pvars + 0x4E0) = 0.0001f;
    pvars[0x502] = 1;
    pvars[0x4C2] = 1;
    *(u8 **)(pvars + 0x540) = moby_spawn(0x1838, 0x80);
    moby_follow_parent(*(u8 **)(pvars + 0x540), moby);
    *(u16 *)(*(u8 **)(pvars + 0x540) + 0x34) |= 0x8000;
    *(f32 *)(*(u8 **)(pvars + 0x540) + 0x2C) = *(f32 *)(*(u8 **)(*(u8 **)(pvars + 0x540) + 0x24) + 0x24) * 0.75f;
    moby_set_colour(*(u8 **)(pvars + 0x540), 0x40, 0x10, 0x80);
    moby_attach_to_joint(moby, *(u8 **)(pvars + 0x540), 1, 0);
    left_links = (u8 **)(pvars + 0x540);
    for (i = 1; i < 5; i++) {
        left_links[i] = moby_spawn(i + 0x1838, 0x80);
        moby_follow_parent(left_links[i], moby);
        *(u16 *)(left_links[i] + 0x34) |= 0x200;
        moby_set_colour(left_links[i], 0x40, 0x10, 0x80);
        *(f32 *)(left_links[i] + 0x2C) = *(f32 *)(*(u8 **)(left_links[i] + 0x24) + 0x24) * 0.75f;
        moby_attach_to_joint(left_links[i - 1], left_links[i], 0, 0);
    }
    *(u8 **)(pvars + 0x560) = moby_spawn(0x1838, 0x80);
    moby_follow_parent(*(u8 **)(pvars + 0x560), moby);
    *(f32 *)(*(u8 **)(pvars + 0x560) + 0x2C) = *(f32 *)(*(u8 **)(*(u8 **)(pvars + 0x560) + 0x24) + 0x24) * 0.75f;
    moby_set_colour(*(u8 **)(pvars + 0x560), 0x40, 0x10, 0x80);
    moby_attach_to_joint(moby, *(u8 **)(pvars + 0x560), 0, 0);
    right_links = (u8 **)(pvars + 0x560);
    for (j = 1; j < 5; j++) {
        right_links[j] = moby_spawn(j + 0x1838, 0x80);
        moby_follow_parent(right_links[j], moby);
        *(u16 *)(right_links[j] + 0x34) |= 0x200;
        moby_set_colour(right_links[j], 0x40, 0x10, 0x80);
        *(f32 *)(right_links[j] + 0x2C) = *(f32 *)(*(u8 **)(right_links[j] + 0x24) + 0x24) * 0.75f;
        moby_attach_to_joint(right_links[j - 1], right_links[j], 0, 0);
    }
    moby_point_position(*(u8 **)(pvars + 0x540), 0, left_tip);
    moby_point_position(*(u8 **)(pvars + 0x560), 0, right_tip);
    *(vu0_q *)(pvars + 0x2C0) = *(vu0_q *)left_tip;
    *(vu0_q *)(pvars + 0x3F0) = *(vu0_q *)right_tip;
}
/* localdecomp:end func_L24_0034BC48 */

/* localdecomp:start func_L24_0034BF38 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
extern void moby_joint_matrix(char *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void chain_link_place(s32, s32, s32, void *, s32);

/* Computes the starting rest point of each of the first four links of both arms from its joint
   direction and the arm length, and aims the next link at it. */
void chain_arms_points_init(u8 *moby) {
    u8 work[0x60];
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *points;
    s32 *links;
    s32 remaining;
    s32 remaining_right;
    u8 *right_points;
    s32 *right_links;

    points = pvars + 0x250;
    links = (s32 *)(pvars + 0x540);
    remaining = 3;
    do {
        moby_joint_matrix((char *)links[0], 0, work + 0x10);
        remaining--;
        vec_set_length(work, work + 0x10, *(f32 *)(pvars + 0x584));
        vec_add_ab(points, work, work + 0x40);
        *(u128_t *)(points + 0x90) = *(u128_t *)points;
        *(u128_t *)(work + 0x50) = *(u128_t *)points;
        points += 0x10;
        chain_link_place(links[0], links[1], 0, work + 0x50, 0);
        links++;
    } while (remaining >= 0);
    right_points = pvars + 0x380;
    right_links = (s32 *)(pvars + 0x560);
    remaining_right = 3;
    do {
        moby_joint_matrix((char *)right_links[0], 0, work + 0x10);
        remaining_right--;
        vec_set_length(work, work + 0x10, *(f32 *)(pvars + 0x584));
        vec_add_ab(right_points, work, work + 0x40);
        *(u128_t *)(right_points + 0x90) = *(u128_t *)right_points;
        *(u128_t *)(work + 0x50) = *(u128_t *)right_points;
        right_points += 0x10;
        chain_link_place(right_links[0], right_links[1], 0, work + 0x50, 0);
        right_links++;
    } while (remaining_right >= 0);
}
/* localdecomp:end func_L24_0034BF38 */

/* localdecomp:start func_L24_0034C088 */
#include "vu0.h"
extern void moby_joint_matrix(char *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);

/* Recomputes the target point of each arm segment from its link's joint and the arm length,
   keeping it at least 0.25 above the ground under the current point. */
void chain_arms_targets_update(u8 *moby) {
    u8 work[0x50];
    u8 *pvars = *(u8 **)(moby + 0x68);
    char **left_links;
    char **right_links;
    s32 i;
    s32 j;
    f32 floor_z;

    left_links = (char **)(pvars + 0x540);
    for (i = 0; i < 4; i++) {
        moby_joint_matrix(left_links[i], 0, work + 0x10);
        vec_set_length(work, work + 0x10, *(f32 *)(pvars + 0x584));
        vec_add_ab(pvars + 0x2E0 + i * 16, work, work + 0x40);
        floor_z = raycast_down_height_front(pvars + 0x250 + i * 16, 2, 0, 0.5f) + 0.25f;
        if (*(f32 *)(pvars + 0x2E8 + i * 16) < floor_z) {
            *(f32 *)(pvars + 0x2E8 + i * 16) = floor_z;
        }
    }
    right_links = (char **)(pvars + 0x560);
    for (j = 0; j < 4; j++) {
        moby_joint_matrix(right_links[j], 0, work + 0x10);
        vec_set_length(work, work + 0x10, *(f32 *)(pvars + 0x584));
        vec_add_ab(pvars + 0x410 + j * 16, work, work + 0x40);
        floor_z = raycast_down_height_front(pvars + 0x380 + j * 16, 2, 0, 0.5f) + 0.25f;
        if (*(f32 *)(pvars + 0x418 + j * 16) < floor_z) {
            *(f32 *)(pvars + 0x418 + j * 16) = floor_z;
        }
    }
}
/* localdecomp:end func_L24_0034C088 */

/* localdecomp:start func_L24_0034C208 */
extern s32 level_frame_count_museum;
__asm__(".extern D_L24_001DD398, 4");
extern f32 chain_arm_ease_min_length __attribute__((section(".sdata")));
__asm__(".extern D_L24_001DD3A4, 4");
extern f32 chain_arm_ease_rate __attribute__((section(".sdata")));
extern void math_lerp_vec4(void *, void *, void *, f32);

/* Moves the arm points toward their target points, faster the shorter the arm; below the
   threshold length they snap to the targets. Does nothing in the first five frames of the level. */
void chain_arms_points_ease(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *point;
    s32 remaining;
    f32 target[4];
    f32 current[4];

    if (level_frame_count_museum >= 5) {
        point = pvars;
        point += 0x250;
        remaining = 3;
        do {
            if (*(f32 *)(pvars + 0x584) >= chain_arm_ease_min_length) {
                *(u128_t *)target = *(u128_t *)(point + 0x90);
                *(u128_t *)current = *(u128_t *)point;
                math_lerp_vec4(point, target, current, chain_arm_ease_rate / *(f32 *)(pvars + 0x584) * 0.020000001f);
            } else {
                *(u128_t *)point = *(u128_t *)(point + 0x90);
            }
            point += 0x10;
            remaining--;
        } while (remaining >= 0);
        point = pvars;
        point += 0x380;
        remaining = 3;
        do {
            if (*(f32 *)(pvars + 0x584) >= chain_arm_ease_min_length) {
                *(u128_t *)target = *(u128_t *)(point + 0x90);
                *(u128_t *)current = *(u128_t *)point;
                math_lerp_vec4(point, target, current, chain_arm_ease_rate / *(f32 *)(pvars + 0x584) * 0.020000001f);
            } else {
                *(u128_t *)point = *(u128_t *)(point + 0x90);
            }
            point += 0x10;
            remaining--;
        } while (remaining >= 0);
    }
}
/* localdecomp:end func_L24_0034C208 */

/* localdecomp:start func_L24_0034C348 */
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern void chain_link_place(s32, s32, s32, void *, s32);
extern void moby_point_position(void *, s32, void *);
extern s32 ball_damage_pushed(void *, void *, f32, s32, f32, f32, s32, s32, s32);
extern s32 coll_line_damage(void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern void draw_callback2_add(void (*)(u8 *), void *);
extern void chain_arms_draw(u8 *);
__asm__(".extern D_L24_001DD398, 4");
extern f32 chain_arm_ease_min_length __attribute__((section(".sdata")));

/* Places the links of both arms, along the eased points when the arm is extended and on their
   joints otherwise, then damages whatever each segment touches and queues the beam draw. */
void chain_arms_place_and_damage(u8 *moby) {
    u8 from[16];
    u8 to[16];
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 i;
    s32 j;
    s32 k;
    void **left_links;
    void **right_links;

    moby_attach_to_joint(moby, *(void **)(pvars + 0x540), 1, 0);
    for (i = 1; i < 5; i++) {
        if (*(f32 *)(pvars + 0x584) >= chain_arm_ease_min_length) {
            void **q = (void **)(pvars + 0x540);
            *(u128_t *)from = *(u128_t *)(pvars + 0x250 + (i - 1) * 16);
            chain_link_place((s32)q[i - 1], (s32)q[i], 0, from, 0);
        } else {
            void **q = (void **)(pvars + 0x540);
            moby_attach_to_joint(q[i - 1], q[i], 0, 0);
        }
    }
    moby_attach_to_joint(moby, *(void **)(pvars + 0x560), 0, 0);
    for (j = 1; j < 5; j++) {
        if (*(f32 *)(pvars + 0x584) >= chain_arm_ease_min_length) {
            void **q = (void **)(pvars + 0x560);
            *(u128_t *)from = *(u128_t *)(pvars + 0x380 + (j - 1) * 16);
            chain_link_place((s32)q[j - 1], (s32)q[j], 0, from, 0);
        } else {
            void **q = (void **)(pvars + 0x560);
            moby_attach_to_joint(q[j - 1], q[j], 0, 0);
        }
    }
    left_links = (void **)(pvars + 0x540);
    right_links = (void **)(pvars + 0x560);
    for (k = 1; k < 5; k++) {
        ball_damage_pushed(moby, pvars + 0x250 + (k - 1) * 16, 0.45f, 0x8000001, 20.0f, 3.0f, 0, 1, 0);
        ball_damage_pushed(moby, pvars + 0x380 + (k - 1) * 16, 0.45f, 0x8000001, 20.0f, 3.0f, 0, 1, 0);
        moby_point_position(left_links[k - 1], 0, from);
        moby_point_position(left_links[k], 1, to);
        coll_line_damage(moby, from, to, 0x8000001, 20.0f, 3.0f, 0, 1, 0);
        moby_point_position(right_links[k - 1], 0, from);
        moby_point_position(right_links[k], 1, to);
        coll_line_damage(moby, from, to, 0x8000001, 20.0f, 3.0f, 0, 1, 0);
    }
    draw_callback2_add(chain_arms_draw, moby);
}
/* localdecomp:end func_L24_0034C348 */
