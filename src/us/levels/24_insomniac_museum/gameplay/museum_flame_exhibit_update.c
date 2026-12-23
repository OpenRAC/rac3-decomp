#include "common.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L24_0034A2C8 (src/levels/24_insomniac_museum/L24_0034A2C8.c) */
/* localdecomp:start func_L24_003494A8 */
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    f32 xC;
    s32 x10;
    s32 x14;
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
    s32 x28;
    f32 x2C;
    f32 x30;
    f32 x34;
    s32 x38;
    u8 *x3C;
    s32 x40;
    s32 x44;
    s32 x48;
    s16 x4C;
    s16 x4E;
    s32 x50;
    f32 x54;
} MuseumFlameVars;

extern s32 level_current_us;
extern u8 *hero_pad_us;
extern u8 hero_position_us[];
extern void *hero_ground_moby_us[];
__asm__(".extern D_L24_001DF51C_003494A8, 4");
extern u8 *D_L24_001DF51C_003494A8;
extern u8 *D_L24_0021EFD8_003494A8[];
extern char flame_menu_label_height_us[];
extern char D_L24_001DD218_003494A8[];
extern char D_L24_001DD228_003494A8[];
extern char flame_menu_label_velocity_z_us[];
extern char flame_menu_label_lifespan_us[];
extern char flame_menu_label_red_us[];
extern char D_L24_001DD260_003494A8[];
extern char flame_menu_label_blue_us[];
extern char D_L24_001DD270_003494A8[];
extern char D_L24_001DD280_003494A8[];
extern char flame_menu_label_end_opacity_us[];
extern char flame_menu_label_init_scale_us[];
extern char flame_menu_label_end_scale_us[];
extern char flame_menu_label_gravity_us[];
extern char flame_menu_label_texture_set_us[];
extern char flame_menu_label_texture_index_us[];
extern char flame_menu_label_delay_min_us[];
extern char flame_menu_label_delay_max_us[];
extern s32 func_0037E208(s32, s32);
extern s32 func_0037E0F0(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void message_slot_release(s32, s32);
extern s32 moby_state_entered(void *);
extern u8 *tweak_menu_create(void *);
extern void MuseumTweakMenuAddItem(void *, void *, void *, s32, s32, s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

void museum_flame_exhibit_update(u8 *obj) {
    MuseumFlameVars *s = *(MuseumFlameVars **)(obj + 0x68);
    u8 *p;

    switch (obj[0x20]) {
    case 0:
        if (s->x4E < 0) {
            s->x4E = 0;
        }
        if (s->x4C > s->x4E) {
            s->x4C = s->x4E;
        } else if (s->x4C < 0) {
            s->x4C = 0;
        }
        s->xC = func_0037E208(s->x4C, s->x4E);
        obj[0x30] = 0x40;
        *(s16 *)(obj + 0x32) = 0x40;
        s->x54 = *(f32 *)(obj + 0x18);
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if ((s->x50 != -1 && hero_ground_moby_us[0] != 0 && hero_ground_moby_us[0] == D_L24_001DF51C_003494A8 + (s->x50 << 8))
            || (s->x48 != -1 && func_0037E0F0(hero_position_us, s->x48, 0) != 0)) {
            message_slot_show(0, 1, 0x1235, 1, 0, 0, 0);
            if (*(s32 *)(hero_pad_us + 0x1A4) & 0x10) {
                message_slot_release(0, 1);
                moby_set_state(obj, 2, -1);
            }
        }
        break;
    case 2:
        if (moby_state_entered(obj)) {
            s->x3C = tweak_menu_create(obj);
            if (level_current_us == 0x18) {
                MuseumTweakMenuAddItem(s->x3C, obj + 0x18, flame_menu_label_height_us, 1, s->x54, s->x54 + 5.0f);
                MuseumTweakMenuAddItem(s->x3C, &s->x0, D_L24_001DD218_003494A8, 1, -1, 1);
                MuseumTweakMenuAddItem(s->x3C, &s->x4, D_L24_001DD228_003494A8, 1, -1, 1);
                MuseumTweakMenuAddItem(s->x3C, &s->x8, flame_menu_label_velocity_z_us, 1, -1, 1);
                MuseumTweakMenuAddItem(s->x3C, &s->x10, flame_menu_label_lifespan_us, 0, 0, 30);
                MuseumTweakMenuAddItem(s->x3C, &s->x14, flame_menu_label_red_us, 0, 0, 255);
                MuseumTweakMenuAddItem(s->x3C, &s->x18, D_L24_001DD260_003494A8, 0, 0, 255);
                MuseumTweakMenuAddItem(s->x3C, &s->x1C, flame_menu_label_blue_us, 0, 0, 255);
                MuseumTweakMenuAddItem(s->x3C, &s->x20, D_L24_001DD270_003494A8, 0, -100, 100);
                MuseumTweakMenuAddItem(s->x3C, &s->x24, D_L24_001DD280_003494A8, 0, 0, 127);
                MuseumTweakMenuAddItem(s->x3C, &s->x28, flame_menu_label_end_opacity_us, 0, 0, 127);
                MuseumTweakMenuAddItem(s->x3C, &s->x2C, flame_menu_label_init_scale_us, 1, 0, 1000);
                MuseumTweakMenuAddItem(s->x3C, &s->x30, flame_menu_label_end_scale_us, 1, 0, 1000);
                MuseumTweakMenuAddItem(s->x3C, &s->x34, flame_menu_label_gravity_us, 1, -1, 1);
                MuseumTweakMenuAddItem(s->x3C, &s->x40, flame_menu_label_texture_set_us, 0, 0, 103);
                MuseumTweakMenuAddItem(s->x3C, &s->x44, flame_menu_label_texture_index_us, 0, 0, 20);
                MuseumTweakMenuAddItem(s->x3C, &s->x4C, flame_menu_label_delay_min_us, 3, 2, 60);
                MuseumTweakMenuAddItem(s->x3C, &s->x4E, flame_menu_label_delay_max_us, 3, 2, 60);
            } else {
                MuseumTweakMenuAddItem(s->x3C, &s->x0, D_L24_001DD218_003494A8, 1, -1000, 1000);
                MuseumTweakMenuAddItem(s->x3C, &s->x4, D_L24_001DD228_003494A8, 1, -1000, 1000);
                MuseumTweakMenuAddItem(s->x3C, &s->x8, flame_menu_label_velocity_z_us, 1, -1000, 1000);
                MuseumTweakMenuAddItem(s->x3C, &s->x10, flame_menu_label_lifespan_us, 0, 0, 50);
                MuseumTweakMenuAddItem(s->x3C, &s->x14, flame_menu_label_red_us, 0, 0, 255);
                MuseumTweakMenuAddItem(s->x3C, &s->x18, D_L24_001DD260_003494A8, 0, 0, 255);
                MuseumTweakMenuAddItem(s->x3C, &s->x1C, flame_menu_label_blue_us, 0, 0, 255);
                MuseumTweakMenuAddItem(s->x3C, &s->x20, D_L24_001DD270_003494A8, 0, -1000, 1000);
                MuseumTweakMenuAddItem(s->x3C, &s->x24, D_L24_001DD280_003494A8, 0, 0, 127);
                MuseumTweakMenuAddItem(s->x3C, &s->x28, flame_menu_label_end_opacity_us, 0, 0, 127);
                MuseumTweakMenuAddItem(s->x3C, &s->x2C, flame_menu_label_init_scale_us, 1, 0, 1000);
                MuseumTweakMenuAddItem(s->x3C, &s->x30, flame_menu_label_end_scale_us, 1, 0, 1000);
                MuseumTweakMenuAddItem(s->x3C, &s->x34, flame_menu_label_gravity_us, 1, -1000, 1000);
                MuseumTweakMenuAddItem(s->x3C, &s->x40, flame_menu_label_texture_set_us, 0, 0, 103);
                MuseumTweakMenuAddItem(s->x3C, &s->x44, flame_menu_label_texture_index_us, 0, 0, 20);
                MuseumTweakMenuAddItem(s->x3C, &s->x4C, flame_menu_label_delay_min_us, 3, 0, 1000);
                MuseumTweakMenuAddItem(s->x3C, &s->x4E, flame_menu_label_delay_max_us, 3, 0, 1000);
            }
        }
        if (s->x3C == 0 || *(s16 *)(s->x3C + 0xAA) != 0x118A || s->x3C[0x20] == 0xFE || s->x3C[0x20] == 0xFD) {
            moby_set_state(obj, 1, -1);
        }
        break;
    }

    if (s->xC-- == 0.0f) {
        if (s->x4C > s->x4E) {
            s->x4C = s->x4E;
        } else if (s->x4C < 0) {
            s->x4C = 0;
        }
        s->xC = func_0037E208(s->x4C, s->x4E);
        p = particle_spawn_flame(obj + 0x10, s, s->x10,
                              (s->x1C << 16) | (s->x18 << 8) | s->x14,
                              s->x20, s->x24, s->x28,
                              s->x2C * 210000.0f, s->x30 * 210000.0f, s->x34, s->x38);
        if (p != 0) {
            p[9] = 0xFF;
            p[2] = D_L24_0021EFD8_003494A8[s->x40][s->x44];
        }
    }
}
/* localdecomp:end func_L24_003494A8 */
