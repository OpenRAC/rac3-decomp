#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_effects_records.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
extern vu0_v4 D_L01_001E2A40_00399F98;
extern struct WeaponRow weapon_table_l01_us[];
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L01_00399F98 */
#include "vu0.h"
extern u8 nitro_weapon_row_us[];
extern s32 acid_cloud_flash_alpha_us;
extern f32 acid_cloud_flash_size_us;
extern s32 D_L01_001DE134;
extern s32 D_L01_001DE130;
__asm__(".extern D_L01_001DE130, 4");
__asm__(".extern D_L01_001DE134, 4");
extern u32 acid_cloud_arc_color_us;
extern f32 acid_cloud_radius_us;
/* Spawns a Nitro Launcher acid cloud (class 0x1898) at pos with its basis facing the camera, and
   returns it or 0. The weapon's upgrade level sets the number of arcs, points per arc, color and
   radius. */
AcidCloud *nitro_acid_cloud_spawn_us(vu0_q *pos, s32 blast, s32 arg2) {
    extern struct Moby *moby_spawn_us(s32, s32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void gravity_direction_us(void *, void *, s32);
    extern void vec3_cross_us(void *, void *, void *);
    extern s32 rand_int_us(s32, s32);
    vu0_v4 v, q;
    struct Moby *obj = moby_spawn_us(6296, 128);
    struct NitroAcidCloudRecord *vars;
    s32 kind;
    u8 *entry;
    f32 zero;
    if (obj) {
        vars = obj->pvar;
        obj->update_dist = 255;
        obj->draw_dist = 255;
        obj->state = 0;
        vars->owner = blast;
        vars->unk_08 = arg2;
        *(vu0_q *)&obj->position = *pos;
        obj->position.w = 1.0f;
        vec_sub_ab(&v, &D_L01_001E2A40_00399F98, &obj->position);
        vec_set_length_us(&v, &v, 1.0f);
        gravity_direction_us(&obj->position, &q, 1);
        obj->matrix[0] = v;
        vec3_cross_us(&obj->matrix[1], &obj->matrix[0], &q);
        vec_set_length_us((&obj->matrix[1]), (&obj->matrix[1]), 1.0f);
        vec3_cross_us(&obj->matrix[2], &obj->matrix[1], &obj->matrix[0]);
        zero = 0.0f;
        obj->matrix[2].w = zero;
        obj->matrix[1].w = zero;
        obj->matrix[0].w = zero;
        vars->unk_00 = 30;
        acid_cloud_flash_alpha_us = 96;
        acid_cloud_flash_size_us = 0.005f;
        entry = (u8 *)(weapon_table_l01_us + nitro_weapon_row_us[0]);
        kind = entry[1];
        if (kind == 1) {
            D_L01_001DE130 = 8;
            D_L01_001DE134 = 8;
            acid_cloud_arc_color_us = (rand_int_us(180, 255) << 16) | 0x80000000;
            acid_cloud_radius_us = 3.5f;
        } else if (kind == 2) {
            D_L01_001DE130 = 12;
            D_L01_001DE134 = 12;
            acid_cloud_arc_color_us = rand_int_us(200, 255) | 0x800A4000;
            acid_cloud_radius_us = 3.75f;
        } else if (kind >= 3) {
            D_L01_001DE130 = 16;
            D_L01_001DE134 = 16;
            acid_cloud_arc_color_us = 0x800000FF;
            acid_cloud_radius_us = 4.0f;
        }
    }
    return obj;
}
/* localdecomp:end func_L01_00399F98 */
