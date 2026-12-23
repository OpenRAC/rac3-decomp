#include "names/us/levels/data_01.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0039FBD0 (src/levels/shared/L01_0039E1B0.c). */
#include "common.h"
#include "vu0.h"
extern void func_00388E38(void *, void *);
extern void func_003BF360(void *, void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);


/* localdecomp:start func_L01_0039E5D8 */
typedef int u128_t_0039FBD0 __attribute__((mode(TI)));

typedef struct WeaponRow {
    u8 b0;
    u8 b1;
    u8 pad2[0xEE];
} WeaponRow;

extern s32 gravity_cylinder_mode;
__asm__(".extern D_L01_001D6740, 16");
extern s32 level_custom_gravity_us;
__asm__(".extern D_L01_001D673C, 16");
extern s32 D_L01_001D67B0;
__asm__(".extern D_L01_001D67B0, 16");
extern s32 D_L01_001D67B0_001D67B0 __attribute__((section(".sdata")));
extern u8 item_weapon_rows_us[];
extern WeaponRow weapon_table_l01_us[];
extern f32 hero_us[];
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");

extern u8 *func_003BCFB0(s32, s32);
extern f32 func_0037E250(f32, f32);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern void func_00388E38(void *, void *);
extern void func_003BF360(void *, void *);
extern f32 func_00388A28(f32, f32);
extern s32 func_0037E208(s32, s32);
extern void duck_list_add(void *);
extern u8 *func_0037E0B8(void *);
extern void skill_point_award(s32);
extern void moby_killed_us(void *, s32, s32);
extern void func_003BD360(void *);
extern void func_003C26C8(void *);

u8 *qwack_duck_v4_spawn_us(u8 *o) {
    u8 *obj;
    u8 *p;
    u8 *t;
    f32 tmp[16] __attribute__((aligned(16)));
    f32 f;

    obj = func_003BCFB0(0x189B, 0xC0);
    if (obj != 0) {
        obj[0x30] = 0x7F;
        *(s16 *)(obj + 0x32) = 0x7F;
        obj[0x31] = 1;
        p = *(u8 **)(obj + 0x68);
        *(f32 *)(obj + 0x48) = func_0037E250(0.85f, 1.15f);
        *(u16 *)(obj + 0x34) |= 0x20;
        moby_set_colour(obj, 0x40, 0x10, 0x10);
        *(u128_t_0039FBD0 *)(obj + 0x10) = *(u128_t_0039FBD0 *)(o + 0x10);
        if (gravity_cylinder_mode != 0 || level_custom_gravity_us != 0) {
            func_00388E38(&tmp, o + 0xC0);
            func_003BF360(&tmp, obj + 0xF0);
        } else {
            qzero(obj + 0xF0);
            *(f32 *)(obj + 0xF8) = func_00388A28(*(f32 *)(obj + 0x10) - hero_us[0x80 / 4], *(f32 *)(obj + 0x14) - hero_us[0x84 / 4]);
        }
        obj[0x20] = 1;
        *(s16 *)(p + 0x76) = 0;
        *(s16 *)(p + 0x74) = func_0037E208(120, 300);
        *(s32 *)(p + 0x90) = 0x258;
        *(s32 *)(p + 0x94) = 15;
        *(s32 *)(p + 0x7C) = 0;
        *(s32 *)(p + 0x98) = 0;
        if (((WeaponRow *)(item_weapon_rows_us[0x8F] * 0xF0 + (u32)weapon_table_l01_us))->b1 >= 4) {
            *(s32 *)(p + 0xA4) = 1;
        } else {
            *(s32 *)(p + 0xA4) = 0;
        }
        if (level_custom_gravity_us != 0) {
            obj[0x20] = 0xA;
        } else {
            obj[0x20] = 4;
        }
        *(u8 **)p = p + 0x30;
        p[0x39] = 1;
        *(s32 *)(obj + 0x98) = *(s32 *)(*(u8 **)(obj + 0x24) + 0x10);
        duck_list_add(obj);
        *(s32 *)(p + 0xA8) = (func_0037E208(100, 350));
        f = 1.0f;
        if (((WeaponRow *)(item_weapon_rows_us[0x8F] * 0xF0 + (u32)weapon_table_l01_us))->b1 != 0) {
            f = 4.0f;
        }
        *(f32 *)(p + 0x88) = f;
        *(s32 *)(p + 0x80) = -1;
        t = func_0037E0B8(o);
        if (t != 0) {
            t[0x17] = 0x8F;
        }
        if (level_current_us == 5 && *(s16 *)(o + 0xAA) == 0x19DB) {
            D_L01_001D67B0_001D67B0 = D_L01_001D67B0 + 1;
            if (D_L01_001D67B0_001D67B0 >= 0xF) {
                skill_point_award(7);
            }
        }
        if ((*(u16 *)(obj + 0x34) & 0x1000) != 0) {
            moby_killed_us(o, 0, 3);
        }
        if (t != 0 && t[0xE] == 1) {
            t[0xE] = 2;
        } else {
            func_003BD360(o);
        }
        func_003C26C8(obj);
    }
    return obj;
}
/* localdecomp:end func_L01_0039E5D8 */
