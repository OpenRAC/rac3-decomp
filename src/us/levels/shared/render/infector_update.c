#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "names/variants/us/levels/shared/render/infector_update.h"
/* NTSC-U counterpart of func_L01_00369700 (src/levels/shared/L01_00363E68.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
extern u8 item_weapon_rows_us[];
typedef int s128 __attribute__((mode(TI)));
extern void func_003886E8(s128 *, s128 *, f32);
#include "vu0.h"
extern void fe_func_003A4F28(s32);
#define slot_free_00366400(self, h) { \
    if ((h) != -1 && *(u8 **)(slot_00366400(h) + 0xDC) == (self) && slot_00366400(h)[0xD0] != 0) { \
        fe_func_003A4F28(h); \
    } \
    (h) = -1; \
}
#define slot_bad_00366400(self, h) ((h) == -1 || *(u8 **)(slot_00366400(h) + 0xDC) != (self) || slot_00366400(h)[0xD0] == 0)
#include "vu0.h"
typedef struct {
    u8 pad[0x1200];
    u8 *p1200;
    u8 pad2[0x24];
    s32 mode1228;
} RefractorHeldItemView;
extern RefractorHeldItemView hero_us;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void func_00388830(void *, void *, f32);
#include "vu0.h"
extern void func_003886E8(s128 *, s128 *, f32);
#include "vu0.h"
extern void func_00388830(void *, void *, f32);
extern s32 func_00388398(void *);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"


/* localdecomp:start func_L01_003688E8 */
#include "vu0.h"
typedef struct { u8 pad0; u8 kind; u8 pad2[0xEE]; } InfectorSprayWeaponRow;
typedef struct { u8 pad0[0x1A4]; u8 *table; } ParticleTextureTable;
extern s32 infector_empty_sound_armed_us;
extern u16 D_001A8BB0[];
extern u8 item_weapon_rows_us[];
extern InfectorSprayWeaponRow weapon_table_l01_us[];
__asm__(".extern D_L01_001DD830, 4");
extern s128 infector_muzzle_offset_us[] __attribute__((section(".sdata")));

extern s32 game_mode_current_us;
extern u8 *hero_pad_us;
extern s128 camera_forward_us[];
extern ParticleTextureTable particle_type_textures_us;
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
typedef struct {
    u8 p0[0x80];
    s128 x80;
    u8 p90[0x1210 - 0x90];
    s32 x1210;
    u8 p1214[0x1220 - 0x1214];
    s32 x1220;
    u8 p1224[0x16B0 - 0x1224];
    s32 x16B0;
    u8 p16B4[0x25C0 - 0x16B4];
    u8 *x25C0;
    s32 x25C4;
    u8 p25C8[0x25ED - 0x25C8];
    u8 x25ED;
    u8 p25EE[0x2874 - 0x25EE];
    s16 x2874;
} H_00369700;
#define H369700 (*(H_00369700 *)&D_001A4BE0)
/* The speed is the y component of the offset vector `infector_muzzle_offset_us`. */
void infector_update_us(u8 *moby) {
    extern s32 hero_ground_carry_check(u8 *);
    extern void help_show(s32, s32);
    extern void func_L01_004FC518_003688E8(s32, s32);
    extern void func_003888C8(void *, void *, void *);
    extern s32 func_00388398(void *);
    extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
    extern s32 ammo_use(s32, s32);
    extern s32 func_0039FE80(s32, s32, u8 *);
    extern void hero_fire_anim_us(s32);
    extern void func_003BE4F0(u8 *, s32, s32, s32);
    extern void infector_shot_spawn_00369700(void *, void *, void *) __asm__("func_L01_00368F58");
    extern void infector_throw_spray_us(u8 *, void *, void *);
    extern void hero_fire_stop(void);
    extern s32 ammo_get(s32);
    extern s32 func_0037E208(s32, s32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void gravity_up(void *, void *);
    extern f32 func_0037E250(f32, f32);
    extern void func_00388830(void *, void *, f32);
    extern s32 func_0013D3E0(void);
    extern void particle_spawn_spark_us(void *, void *, s32, f32, f32);
    InfectorSprayWeaponRow *row;
    s128 pos;
    s128 direction;
    u8 *vars = *(u8 **)(moby + 0x68);
    hero_ground_carry_check(moby);
    if (moby[0x20] == 0) {
        *(s32 *)vars = 0;
        moby[0x20] = 1;
        *(s32 *)(vars + 12) = 0;
        infector_empty_sound_armed_us = 1;
        *(s32 *)(vars + 24) = 30;
    }
    if (D_001A8BB0[0] == 0 && (&weapon_table_l01_us[item_weapon_rows_us[0x37]])->kind == 0) help_show(0x1517, 0x122);
    if (H369700.x25C4 == 1) func_L01_004FC518_003688E8(29, 1);
    func_003888C8(&pos, infector_muzzle_offset_us, moby + 0xC0);
    vec_add_ab(&pos, &pos, moby + 0x10);
    row = &weapon_table_l01_us[item_weapon_rows_us[0x37]];
    if (row->kind >= 3) *(s16 *)(moby + 0x7C) = 7;
    if ((&weapon_table_l01_us[item_weapon_rows_us[0x37]])->kind == 2) *(s16 *)(moby + 0x7C) = 3;
    else if ((&weapon_table_l01_us[item_weapon_rows_us[0x37]])->kind == 1) *(s16 *)(moby + 0x7C) = 1;
    if ((&weapon_table_l01_us[item_weapon_rows_us[0x37]])->kind != 0) ((f32 *)infector_muzzle_offset_us)[1] = -0.8199999928474426f;
    else ((f32 *)infector_muzzle_offset_us)[1] = -0.75f;
    func_00388398(vars);
    if (moby[0x42] == moby[0x43] && (moby[0x60] & 2)) moby_anim_blend_flags(moby, 1, 0, 2, 0);
    if (game_mode_current_us == 0 && H369700.x25ED == 0 &&
        ((*(s32 *)(hero_pad_us + 0x1A4) & H369700.x1210) ||
         ((*(s32 *)(hero_pad_us + 0x1A0) & 8) && H369700.x25C4 == 29)) &&
        H369700.x1220 >= 23) {
        if (*(s32 *)vars == 0) {
            if (ammo_use(-1, 1)) {
                func_0039FE80(0, 0, moby);
                infector_empty_sound_armed_us = 1;
                hero_fire_anim_us(-1);
                func_003BE4F0(moby, 2, 0, 0);
                *(s32 *)vars = 45;
                if (H369700.x2874) func_003886E8(&direction, (s128 *)(moby + 0xD0), -1.0f);
                else if (H369700.x25C4 == 29 || H369700.x16B0 != 0) direction = camera_forward_us[0];
                else direction = *(s128 *)(H369700.x25C0 + 0xC0);
                infector_shot_spawn_00369700(moby, &pos, &direction);
                infector_throw_spray_us(moby, &pos, &direction);
            } else {
                if ((*(s32 *)(hero_pad_us + 0x1A4) & H369700.x1210) || infector_empty_sound_armed_us == 1) {
                    func_0039FE80(2, 0, moby);
                    infector_empty_sound_armed_us = 0;
                }
                hero_fire_stop();
            }
        }
    } else hero_fire_stop();
    if (H369700.x25ED == 0 && H369700.x1220 >= 23 && ammo_get(-1)) {
        s32 i;
        for (i = 0; i < 1; i++) {
            s32 life = (func_0037E208(10, 20));
            u8 *particle = particle_spawn_sprite(&pos, zero_vector_us_l01, life, 0x5A182, func_0037E208(1, 4), 0x30, 0, 63000.00390625f, 31500.001953125f, 0.000555555569f, 0);
            if (particle) particle[2] = *particle_type_textures_us.table;
        }
        gravity_up(&H369700.x80, &direction);
        func_00388830(&direction, &direction, func_0037E250(0.004999999888241291f, 0.014999999664723873f));
        ((f32 *)&pos)[0] += func_0037E250(-0.07500000298023224f, 0.07500000298023224f);
        ((f32 *)&pos)[1] += func_0037E250(-0.07500000298023224f, 0.07500000298023224f);
        ((f32 *)&pos)[2] += func_0037E250(-0.07500000298023224f, 0.07500000298023224f);
        if (func_0013D3E0() % 12 == 0) particle_spawn_spark_us(&pos, &direction, 0x4005A182, -1.0f, 0.0f);
    }
}
/* localdecomp:end func_L01_003688E8 */
