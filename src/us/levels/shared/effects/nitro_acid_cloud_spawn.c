#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0039B478 (src/levels/shared/L01_00396B78.c). */
#include "common.h"
#include "vu0.h"
typedef struct {
    u8 pad[112];
    f32 f112;
    u8 pad2[124];
} WeaponStatsRow;
#include "vu0.h"
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_00399F98;
extern WeaponStatsRow weapon_table_l01_us[];
extern vu0_v4 D_L01_001E2A40_00399F98;
extern WeaponStatsRow weapon_table_l01_us[];
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_00399F98;

/* localdecomp:start func_L01_00399F98 */
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec4_0039B478;
#include "vu0.h"
typedef struct {
    u8 pad0[16]; vu0_v4 position;
    u8 state; u8 pad21[15]; u8 alpha; u8 pad31; s16 flags;
    u8 pad34[0x34]; u8 *vars; u8 pad6C[0x54];
    vu0_v4 c0, d0, e0;
} AcidCloud;
extern vu0_v4 D_L01_001E2A40_00399F98;
extern u8 nitro_weapon_row_us[];
extern WeaponStatsRow weapon_table_l01_us[];
extern s32 acid_cloud_flash_alpha_us;
extern f32 acid_cloud_flash_size_us;
extern s32 D_L01_001DE134;
extern s32 D_L01_001DE130;
__asm__(".extern D_L01_001DE130, 4");
__asm__(".extern D_L01_001DE134, 4");
extern u32 acid_cloud_arc_color_us;
extern f32 acid_cloud_radius_us;
AcidCloud *nitro_acid_cloud_spawn(vu0_q *pos, s32 arg1, s32 arg2) {
    extern AcidCloud *func_003BCFB0(s32, s32);
    extern void func_00388830(void *, void *, f32);
    extern void func_003BFC18(void *, void *, s32);
    extern void func_00388758(void *, void *, void *);
    extern s32 func_0037E208(s32, s32);
    vu0_v4 v, q;
    AcidCloud *obj = func_003BCFB0(6296, 128);
    u8 *vars;
    s32 kind;
    u8 *entry;
    f32 zero;
    if (obj) {
        vars = obj->vars;
        obj->alpha = 255;
        obj->flags = 255;
        obj->state = 0;
        *(s32 *)(vars + 4) = arg1;
        *(s32 *)(vars + 8) = arg2;
        *(vu0_q *)&obj->position = *pos;
        obj->position.w = 1.0f;
        vec_sub_ab(&v, &D_L01_001E2A40_00399F98, &obj->position);
        func_00388830((Vec4_0039B478 *)&v, (Vec4_0039B478 *)&v, 1.0f);
        func_003BFC18(&obj->position, &q, 1);
        *(vu0_q *)&obj->c0 = *(vu0_q *)&v;
        func_00388758(&obj->d0, &obj->c0, &q);
        func_00388830((Vec4_0039B478 *)(&obj->d0), (Vec4_0039B478 *)(&obj->d0), 1.0f);
        func_00388758(&obj->e0, &obj->d0, &obj->c0);
        zero = 0.0f;
        obj->e0.w = zero;
        obj->d0.w = zero;
        obj->c0.w = zero;
        *(s32 *)vars = 30;
        acid_cloud_flash_alpha_us = 96;
        acid_cloud_flash_size_us = 0.005f;
        entry = (u8 *)(weapon_table_l01_us + nitro_weapon_row_us[0]);
        kind = entry[1];
        if (kind == 1) {
            D_L01_001DE130 = 8;
            D_L01_001DE134 = 8;
            acid_cloud_arc_color_us = (func_0037E208(180, 255) << 16) | 0x80000000;
            acid_cloud_radius_us = 3.5f;
        } else if (kind == 2) {
            D_L01_001DE130 = 12;
            D_L01_001DE134 = 12;
            acid_cloud_arc_color_us = func_0037E208(200, 255) | 0x800A4000;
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
