#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003071C8 (src/levels/shared/L01_003068B8.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_00306F68 */
#include "vu0.h"

typedef int s128_003071C8 __attribute__((mode(TI)));
typedef struct {
    f32 x0[3];
    f32 xC[3];
    f32 x18[3];
    f32 x24[3];
    f32 x30[3];
    f32 x3C[3];
    u8 pad48[0x50 - 0x48];
    s128_003071C8 x50;
    s128_003071C8 x60;
    u8 pad70[0x80 - 0x70];
} StormArcWobble;
typedef struct {
    u8 pad0[0x50];
    f32 x50;
    u8 pad54[0xF0 - 0x54];
} PlasmaGunWeaponRow;
typedef struct {
    f32 x0;
    s32 x4;
    s32 x8;
    f32 xC;
    f32 x10;
    u8 pad14[0x20 - 0x14];
    u8 x20[0x10];
    f32 x30;
    u8 pad34[0x3C - 0x34];
    f32 x3C;
} PlasmaStormGunVars;

typedef struct {
    u8 pad0[0x6F0];
    u8 x6F0[0x10];
    u8 pad700[0xBD8 - 0x700];
    s32 xBD8;
    u8 padBDC[0x1210 - 0xBDC];
    s32 x1210;
    u8 pad1214[0x1220 - 0x1214];
    s32 x1220;
    u8 pad1224[0x1430 - 0x1224];
    s32 x1430;
    u8 pad1434[0x16B0 - 0x1434];
    s32 x16B0;
    u8 pad16B4[0x16D4 - 0x16B4];
    s32 x16D4;
    s32 x16D8;
    u8 pad16DC[0x25C4 - 0x16DC];
    s32 x25C4;
    u8 pad25C8[0x25ED - 0x25C8];
    u8 x25ED;
    u8 pad25EE[0x2874 - 0x25EE];
    s16 x2874;
    u8 pad2876[0x28BC - 0x2876];
    s32 x28BC;
} PlasmaStormHeroView;

extern PlasmaStormHeroView hero_us;
__asm__(".extern D_001A4BE0, 16");
extern u8 *hero_pad_us;
__asm__(".extern D_001D52FC, 16");
extern u8 plasma_coil_weapon_row_us __attribute__((section(".data")));
typedef struct {
    s32 x0;
    u8 pad4[0x1C - 0x4];
    f32 x1C;
} PlasmaStormAimState;
extern PlasmaStormAimState D_L01_001E1780_00306F68 __attribute__((section(".sdata")));
extern StormArcWobble D_L01_0026FBB0[];
extern PlasmaGunWeaponRow weapon_table_l01_us[];
extern u8 camera_forward_us[];
__asm__(".extern D_L01_001DC628, 4");
extern s32 storm_gun_spark_size_max;
__asm__(".extern D_L01_001DC62C, 4");
extern f32 D_L01_001DC62C;
__asm__(".extern D_L01_001DC630_00306F68, 4");
extern f32 D_L01_001DC630_00306F68;
__asm__(".extern D_L01_001DC634, 4");
extern f32 D_L01_001DC634;
__asm__(".extern D_L01_001DC638, 4");
extern f32 storm_ball_target_filter;
__asm__(".extern D_L01_001DC63C, 4");
extern f32 D_L01_001DC63C;
__asm__(".extern D_L01_001DC640, 4");
extern s32 D_L01_001DC640;
__asm__(".extern D_L01_001DC644, 4");
extern u8 *D_L01_001DC644;
__asm__(".extern D_L01_001DC648, 4");
extern s32 D_L01_001DC648;

extern s32 func_00388398(void *timer);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void joint_layer_hook(void *, s32, void *);
extern s32 AcquireEntitySlot(void *, s32, void *);
extern char *entity_slot_data(s32, s32);
extern f32 rand_range_signed(f32, f32);
extern f32 func_0037E250(f32, f32);
extern void func_L01_004FC518_00306F68(s32, s32);
extern u32 crosshair_colour_us(f32, f32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 timer_tick_seconds(void *);
extern s32 storm_balls_at_limit(void);
extern s32 ammo_use(s32, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_003BDA38(void *, s32, void *);
extern void aim_at_target(s32, vu0_v4 *, vu0_v4 *, f32);
extern u8 *storm_ball_spawn_us(u8 *gun, s32 level, s128_003071C8 *pos, s128_003071C8 *velocity);
extern void draw_callback_add(void *, void *);
extern void storm_gun_glow_draw_us(void);
extern f32 func_00389380(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);

void plasma_storm_update_us(u8 *obj)
{
    extern void func_00388830(f32 *,f32 *,f32);
    PlasmaStormGunVars *vars;
    s32 ready;
    s32 i;
    s32 state;
    u8 *shot;
    vu0_v4 vel;
    vu0_v4 pos;
    s128_003071C8 buf;
    f32 speed;

    ready = 1;
    vars = *(PlasmaStormGunVars **)(obj + 0x68);
    if (hero_us.x25C4 == 0x1D) {
        if (func_00388398(&hero_us.x28BC) == 0) {
            ready = 0;
        }
    } else {
        hero_us.x28BC = 0x28;
    }
    if (hero_us.x1430 != 0) {
        hero_us.xBD8 = hero_us.x1430;
    }
    switch (obj[0x20]) {
    case 0:
        vars->x0 = 0.366666675f;
        obj[0x20] = 1;
        D_L01_001E1780_00306F68.x1C = -1.0f;
        D_L01_001DC640 = 0;
        storm_gun_spark_size_max = 0;
        if (obj[0x43] != 0 || (obj[0x60] & 2)) {
            func_003BE4F0(obj, 1, 0, 0);
        }
        vars->xC = 0.0f;
        vars->x10 = 0.0f;
        joint_layer_hook(obj, 0, vars->x20);
        vars->x4 = AcquireEntitySlot(obj, 0, &buf);
        vars->x8 = (s32)entity_slot_data(*(s16 *)(obj + 0xAA), vars->x4);
        for (i = 0; i < 4; i++) {
            D_L01_0026FBB0[i].x0[0] = 0.0f;
            D_L01_0026FBB0[i].x0[1] = 0.0f;
            D_L01_0026FBB0[i].x0[2] = 0.0f;
            D_L01_0026FBB0[i].xC[0] = rand_range_signed(0.05f, 0.3f);
            D_L01_0026FBB0[i].xC[1] = rand_range_signed(0.05f, 0.3f);
            D_L01_0026FBB0[i].xC[2] = rand_range_signed(0.05f, 0.3f);
            D_L01_0026FBB0[i].x18[0] = func_0037E250(0.25f, 0.75f);
            D_L01_0026FBB0[i].x18[1] = func_0037E250(0.25f, 0.75f);
            D_L01_0026FBB0[i].x18[2] = func_0037E250(0.25f, 0.75f);
            D_L01_0026FBB0[i].x24[0] = 0.0f;
            D_L01_0026FBB0[i].x24[1] = 0.0f;
            D_L01_0026FBB0[i].x24[2] = 0.0f;
            D_L01_0026FBB0[i].x30[0] = rand_range_signed(0.05f, 0.3f);
            D_L01_0026FBB0[i].x30[1] = rand_range_signed(0.05f, 0.3f);
            D_L01_0026FBB0[i].x30[2] = rand_range_signed(0.05f, 0.3f);
            D_L01_0026FBB0[i].x3C[0] = func_0037E250(0.25f, 0.75f);
            D_L01_0026FBB0[i].x3C[1] = func_0037E250(0.25f, 0.75f);
            D_L01_0026FBB0[i].x3C[2] = func_0037E250(0.25f, 0.75f);
            qzero(&D_L01_0026FBB0[i].x50);
            qzero(&D_L01_0026FBB0[i].x60);
        }
        break;
    case 1:
        D_L01_001E1780_00306F68.x1C = -1.0f;
        if (storm_gun_spark_size_max == 0) {
            vars->xC = 0.0f;
            storm_gun_spark_size_max = 1;
        }
        if (hero_us.x25C4 == 1) {
            func_L01_004FC518_00306F68(0x1D, 1);
        }
        if (hero_us.x25C4 == 0x1D || hero_us.x16B0 != 0) {
            reticle_marker_add(0, obj, crosshair_colour_us(1.0f, 150.0f), 0, 0x21, -1, 4,
                              0.800000012f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        } else {
            hero_us.x16D4 = 0;
            hero_us.x16D8 = 0;
        }
        if (timer_tick_seconds(vars) != 0 && ready != 0 && hero_us.x25ED == 0
            && (*(s32 *)(hero_pad_us + 0x1A0) & hero_us.x1210) != 0 && storm_balls_at_limit() == 0
            && hero_us.x1220 >= 0x17) {
            if (ammo_use(-1, 1) != 0) {
                D_L01_001E1780_00306F68.x0 = 1;
                func_0039FE80(2, 0, obj);
                switch (D_L01_001DC640) {
                case 0:
                    D_L01_001DC640 = 1;
                    vars->xC = D_L01_001DC634;
                    vars->x0 = 1.0f / (&weapon_table_l01_us[plasma_coil_weapon_row_us])->x50;
                    break;
                case 2:
                    D_L01_001DC640 = 1;
                    vars->x0 = 1.0f / (&weapon_table_l01_us[plasma_coil_weapon_row_us])->x50;
                    break;
                }
            } else if ((*(s32 *)(hero_pad_us + 0x1A4) & hero_us.x1210) != 0 || D_L01_001E1780_00306F68.x0 == 1) {
                func_0039FE80(6, 0, obj);
                D_L01_001E1780_00306F68.x0 = 0;
            }
        }
        state = D_L01_001DC640;
        switch (state) {
        case 0:
            if (vars->xC < D_L01_001DC634) {
                vars->xC = vars->xC + storm_ball_target_filter;
                if (D_L01_001DC634 < vars->xC) {
                    vars->xC = D_L01_001DC634;
                }
            }
            break;
        case 1:
            vars->xC = vars->xC + D_L01_001DC62C;
            if (D_L01_001DC63C < vars->xC) {
                func_003BDA38(obj, 0, &pos);
                speed = 0.333333343f;
                if (hero_us.x2874 == state) {
                    func_00388830((f32 *)&vel, (f32 *)(obj + 0xD0), -speed);
                } else if (hero_us.x16B0 == state) {
                    func_00388830((f32 *)&vel, (f32 *)camera_forward_us, speed);
                } else {
                    func_00388830((f32 *)&vel, (f32 *)hero_us.x6F0, speed);
                }
                if (hero_us.xBD8 != 0) {
                    aim_at_target(hero_us.xBD8, &pos, &vel, speed);
                }
                shot = storm_ball_spawn_us(obj, vars->x4, (s128_003071C8 *)&pos, (s128_003071C8 *)&vel);
                D_L01_001DC644 = shot;
                if (shot != 0) {
                    *(u8 **)(shot + 0xB8) = obj;
                }
                D_L01_001DC648 = 0x32;
                D_L01_001DC640 = 2;
            }
            break;
        case 2:
            vars->xC = vars->xC - D_L01_001DC630_00306F68;
            if (vars->xC <= D_L01_001DC634) {
                vars->xC = D_L01_001DC634;
                D_L01_001DC640 = 0;
            }
            break;
        }
        if (obj[0x31] != 0) {
            draw_callback_add(storm_gun_glow_draw_us, obj);
        }
        vars->x10 = func_00389380(vars->x10, vars->xC * 0.314159274f);
        vars->x30 = func_00388978(vars->x10 * 0.5f);
        vars->x3C = func_00388960(vars->x10 * 0.5f);
        break;
    }
}
/* localdecomp:end func_L01_00306F68 */
