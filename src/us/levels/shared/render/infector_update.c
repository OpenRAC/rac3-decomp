#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_render.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
extern u8 item_weapon_rows_us[];
extern void vec_scale_us(vu0_q *, vu0_q *, f32);
#include "vu0.h"
extern void sound_stop_us(s32);
#define slot_free_00366400(self, h) { \
    if ((h) != -1 && (u8 *)((struct SoundSlot *)slot_00366400(h))->owner == (u8 *)(self) && ((struct SoundSlot *)slot_00366400(h))->state != 0) { \
        sound_stop_us(h); \
    } \
    (h) = -1; \
}
#define slot_bad_00366400(self, h) ((h) == -1 || (u8 *)((struct SoundSlot *)slot_00366400(h))->owner != (u8 *)(self) || ((struct SoundSlot *)slot_00366400(h))->state == 0)
#include "vu0.h"
extern struct Hero hero_us;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void vec_set_length_us(void *, void *, f32);
#include "vu0.h"
#include "vu0.h"
extern s32 timer_tick_us(void *);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/weapon.h"
#include "structs/render_types.h"
#include "structs/sound.h"


/* localdecomp:start func_L01_003688E8 */
#include "vu0.h"
extern s32 infector_empty_sound_armed_us;
extern u16 D_001A8BB0[];
extern struct WeaponRow weapon_table_l01_us[];
__asm__(".extern D_L01_001DD830, 4");
extern vu0_q infector_muzzle_offset_us[] __attribute__((section(".sdata")));

extern s32 game_mode_current_us;
extern struct Pad *hero_pad_us;
extern vu0_q camera_forward_us[];
extern SuckVortexRefractDrawParticleTextureTable particle_type_textures_us;
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
/* The speed is the y component of the offset vector `infector_muzzle_offset_us`. */
void infector_update_us(struct Moby *moby) {
    extern s32 hero_ground_carry_check(struct Moby *);
    extern void help_show(s32, s32);
    extern void func_L01_004FC518_003688E8(s32, s32);
    extern void vec_rotate_by_matrix_us(void *, void *, void *);
    extern s32 timer_tick_us(void *);
    extern void moby_anim_blend_flags(struct Moby *, s32, s32, s32, s32);
    extern s32 ammo_use(s32, s32);
    extern s32 moby_play_sound_us(s32, s32, struct Moby *);
    extern void hero_fire_anim_us(s32);
    extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
    extern void func_L01_00369D80_00369700(void *, void *, void *) __asm__("func_L01_00368F58");
    extern void infector_throw_spray_us(struct Moby *, void *, void *);
    extern void hero_fire_stop(void);
    extern s32 ammo_get(s32);
    extern s32 rand_int_us(s32, s32);
    extern u8 *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void gravity_up(void *, void *);
    extern f32 rand_range_us(f32, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern s32 random_next_us(void);
    extern void particle_spawn_spark_us(void *, void *, s32, f32, f32);
    struct WeaponRow *row;
    vu0_q pos;
    vu0_q direction;
    struct InfectorVars *vars = moby->pvar;
    hero_ground_carry_check(moby);
    if (moby->state == 0) {
        vars->timer = 0;
        moby->state = 1;
        vars->unk_0C = 0;
        infector_empty_sound_armed_us = 1;
        vars->unk_18 = 30;
    }
    if (D_001A8BB0[0] == 0 && (&weapon_table_l01_us[item_weapon_rows_us[0x37]])->level == 0) help_show(0x1517, 0x122);
    if (hero_us.state == 1) func_L01_004FC518_003688E8(29, 1);
    vec_rotate_by_matrix_us(&pos, infector_muzzle_offset_us, moby->matrix);
    vec_add_ab(&pos, &pos, &moby->position);
    row = &weapon_table_l01_us[item_weapon_rows_us[0x37]];
    if (row->level >= 3) moby->bangles = 7;
    if ((&weapon_table_l01_us[item_weapon_rows_us[0x37]])->level == 2) moby->bangles = 3;
    else if ((&weapon_table_l01_us[item_weapon_rows_us[0x37]])->level == 1) moby->bangles = 1;
    if ((&weapon_table_l01_us[item_weapon_rows_us[0x37]])->level != 0) ((vu0_v4 *) infector_muzzle_offset_us)->y = -0.8199999928474426f;
    else ((vu0_v4 *) infector_muzzle_offset_us)->y = -0.75f;
    timer_tick_us(vars);
    if (moby->prev_seq == moby->cur_seq && (moby->anim_flags & 2)) moby_anim_blend_flags(moby, 1, 0, 2, 0);
    if (game_mode_current_us == 0 && hero_us.no_firing == 0 &&
        ((hero_pad_us->pressed & hero_us.item_slots[0].fire_button) ||
         ((hero_pad_us->held & 8) && hero_us.state == 29)) &&
        hero_us.item_slots[0].ticks >= 23) {
        if (vars->timer == 0) {
            if (ammo_use(-1, 1)) {
                moby_play_sound_us(0, 0, moby);
                infector_empty_sound_armed_us = 1;
                hero_fire_anim_us(-1);
                moby_anim_blend_us(moby, 2, 0, 0);
                vars->timer = 45;
                if (hero_us.gun_points_up) vec_scale_us(&direction, &moby->matrix[1], -1.0f);
                else if (hero_us.state == 29 || hero_us.look_cam_mode != 0) direction = camera_forward_us[0];
                else direction = *(vu0_q *)&hero_us.body_moby->matrix[0];
                func_L01_00369D80_00369700(moby, &pos, &direction);
                infector_throw_spray_us(moby, &pos, &direction);
            } else {
                if ((hero_pad_us->pressed & hero_us.item_slots[0].fire_button) || infector_empty_sound_armed_us == 1) {
                    moby_play_sound_us(2, 0, moby);
                    infector_empty_sound_armed_us = 0;
                }
                hero_fire_stop();
            }
        }
    } else hero_fire_stop();
    if (hero_us.no_firing == 0 && hero_us.item_slots[0].ticks >= 23 && ammo_get(-1)) {
        s32 i;
        for (i = 0; i < 1; i++) {
            s32 life = (rand_int_us(10, 20));
            u8 *particle = particle_spawn_sprite_us(&pos, zero_vector_us_l01, life, 0x5A182, rand_int_us(1, 4), 0x30, 0, 63000.00390625f, 31500.001953125f, 0.000555555569f, 0);
            if (particle) particle[2] = *particle_type_textures_us.table;
        }
        gravity_up(&*(vu0_q *)&hero_us.pos, &direction);
        vec_set_length_us(&direction, &direction, rand_range_us(0.004999999888241291f, 0.014999999664723873f));
        ((vu0_v4 *) &pos)->x += rand_range_us(-0.07500000298023224f, 0.07500000298023224f);
        ((vu0_v4 *) &pos)->y += rand_range_us(-0.07500000298023224f, 0.07500000298023224f);
        ((vu0_v4 *) &pos)->z += rand_range_us(-0.07500000298023224f, 0.07500000298023224f);
        if (random_next_us() % 12 == 0) particle_spawn_spark_us(&pos, &direction, 0x4005A182, -1.0f, 0.0f);
    }
}
/* localdecomp:end func_L01_003688E8 */
