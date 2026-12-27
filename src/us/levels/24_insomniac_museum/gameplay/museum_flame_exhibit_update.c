#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_particles.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/particle.h"

/* localdecomp:start func_L24_003494A8 */
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    f32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    f32 unk_2C;
    f32 unk_30;
    f32 unk_34;
    s32 unk_38;
    u8 *unk_3C;
    s32 unk_40;
    s32 unk_44;
    s32 unk_48;
    s16 unk_4C;
    s16 unk_4E;
    s32 unk_50;
    f32 unk_54;
} MuseumFlameVars;

extern s32 level_current_us;
extern struct Pad *hero_pad_us;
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
extern s32 rand_int_us(s32, s32);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void message_slot_release(s32, s32);
extern s32 moby_state_entered(void *);
extern u8 *tweak_menu_create(void *);
extern void MuseumTweakMenuAddItem(void *, void *, void *, s32, s32, s32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Update of a tweakable flame exhibit. State 1 waits for the hero to stand on its trigger moby or
   in its cuboid and press triangle, state 2 shows a tweak menu for the flame's values; in every
   state it emits a flame particle after a random delay. */
void museum_flame_exhibit_update_us(struct Moby *obj) {
    struct MuseumFlameExhibitVars *s = obj->pvar;
    struct Particle *p;

    switch (obj->state) {
    case 0:
        if (s->delay_max < 0) {
            s->delay_max = 0;
        }
        if (s->delay_min > s->delay_max) {
            s->delay_min = s->delay_max;
        } else if (s->delay_min < 0) {
            s->delay_min = 0;
        }
        s->delay = rand_int_us(s->delay_min, s->delay_max);
        obj->update_dist = 0x40;
        obj->draw_dist = 0x40;
        s->start_z = obj->position.z;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if ((s->trigger_moby != -1 && hero_ground_moby_us[0] != 0 && hero_ground_moby_us[0] == D_L24_001DF51C_003494A8 + (s->trigger_moby << 8))
            || (s->cuboid != -1 && point_in_cuboid_us(hero_position_us, s->cuboid, 0) != 0)) {
            message_slot_show(0, 1, 0x1235, 1, 0, 0, 0);
            if (hero_pad_us->pressed & 0x10) {
                message_slot_release(0, 1);
                moby_set_state(obj, 2, -1);
            }
        }
        break;
    case 2:
        if (moby_state_entered(obj)) {
            s->menu = tweak_menu_create(obj);
            if (level_current_us == 0x18) {
                MuseumTweakMenuAddItem(&s->menu->bsphere, &obj->position.z, flame_menu_label_height_us, 1, s->start_z, s->start_z + 5.0f);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &((MuseumFlameVars *)s)->unk_00, D_L24_001DD218_003494A8, 1, -1, 1);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->unk_04, D_L24_001DD228_003494A8, 1, -1, 1);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->unk_08, flame_menu_label_velocity_z_us, 1, -1, 1);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->life, flame_menu_label_lifespan_us, 0, 0, 30);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->unk_14, flame_menu_label_red_us, 0, 0, 255);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->green, D_L24_001DD260_003494A8, 0, 0, 255);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->blue, flame_menu_label_blue_us, 0, 0, 255);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->spin, D_L24_001DD270_003494A8, 0, -100, 100);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->alpha, D_L24_001DD280_003494A8, 0, 0, 127);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->end_alpha, flame_menu_label_end_opacity_us, 0, 0, 127);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->unk_2C, flame_menu_label_init_scale_us, 1, 0, 1000);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->unk_30, flame_menu_label_end_scale_us, 1, 0, 1000);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->end_size, flame_menu_label_gravity_us, 1, -1, 1);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->texture_set, flame_menu_label_texture_set_us, 0, 0, 103);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->texture_index, flame_menu_label_texture_index_us, 0, 0, 20);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->delay_min, flame_menu_label_delay_min_us, 3, 2, 60);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->delay_max, flame_menu_label_delay_max_us, 3, 2, 60);
            } else {
                MuseumTweakMenuAddItem(&s->menu->bsphere, &((MuseumFlameVars *)s)->unk_00, D_L24_001DD218_003494A8, 1, -1000, 1000);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->unk_04, D_L24_001DD228_003494A8, 1, -1000, 1000);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->unk_08, flame_menu_label_velocity_z_us, 1, -1000, 1000);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->life, flame_menu_label_lifespan_us, 0, 0, 50);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->unk_14, flame_menu_label_red_us, 0, 0, 255);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->green, D_L24_001DD260_003494A8, 0, 0, 255);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->blue, flame_menu_label_blue_us, 0, 0, 255);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->spin, D_L24_001DD270_003494A8, 0, -1000, 1000);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->alpha, D_L24_001DD280_003494A8, 0, 0, 127);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->end_alpha, flame_menu_label_end_opacity_us, 0, 0, 127);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->unk_2C, flame_menu_label_init_scale_us, 1, 0, 1000);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->unk_30, flame_menu_label_end_scale_us, 1, 0, 1000);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->end_size, flame_menu_label_gravity_us, 1, -1000, 1000);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->texture_set, flame_menu_label_texture_set_us, 0, 0, 103);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->texture_index, flame_menu_label_texture_index_us, 0, 0, 20);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->delay_min, flame_menu_label_delay_min_us, 3, 0, 1000);
                MuseumTweakMenuAddItem(&s->menu->bsphere, &s->delay_max, flame_menu_label_delay_max_us, 3, 0, 1000);
            }
        }
        if (&s->menu->bsphere == 0 || s->menu->oclass != 0x118A || s->menu->state == 0xFE || s->menu->state == 0xFD) {
            moby_set_state(obj, 1, -1);
        }
        break;
    }

    if (s->delay-- == 0.0f) {
        if (s->delay_min > s->delay_max) {
            s->delay_min = s->delay_max;
        } else if (s->delay_min < 0) {
            s->delay_min = 0;
        }
        s->delay = rand_int_us(s->delay_min, s->delay_max);
        p = particle_spawn_flame(&obj->position, s, s->life,
                              (s->blue << 16) | (s->green << 8) | s->unk_14,
                              s->spin, s->alpha, s->end_alpha,
                              s->unk_2C * 210000.0f, s->unk_30 * 210000.0f, s->end_size, s->gravity);
        if (p != 0) {
            p->draw_range = 0xFF;
            p->texture = D_L24_0021EFD8_003494A8[s->texture_set][s->texture_index];
        }
    }
}
/* localdecomp:end func_L24_003494A8 */
