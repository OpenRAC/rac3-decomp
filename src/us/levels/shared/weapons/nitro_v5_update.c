#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0038A708 (src/levels/shared/L01_00386B38.c). */
#include "common.h"
#include "vu0.h"
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) S_38C110v;
#include "vu0.h"
extern u8 *hero_pad_us;
extern s32 level_current_us;
extern s32 func_00388398(void *);
extern void func_00388830(void *, void *, f32);
extern void func_003BDA38(void *, s32, void *);
extern s32 func_0039FE80(s32, s32, void *);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void func_00388830(void *, void *, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"


/* localdecomp:start func_L01_003893E8 */
typedef struct {
    u8 pad_0[0x1D8];
    s32 i1D8;                  /* 0x1D8 */
    u8 pad_1DC[0x6F0 - 0x1DC];
    S_38C110v aim;             /* 0x6F0 */
    u8 pad_700[0x1210 - 0x700];
    s32 fire_button;           /* 0x1210 */
    u8 pad_1214[0x1220 - 0x1214];
    s32 i1220;                 /* 0x1220 */
    u8 pad_1224[0x1430 - 0x1224];
    u8 *lockon_target;         /* 0x1430 */
    u8 pad_1434[0x25C0 - 0x1434];
    u8 *moby;                  /* 0x25C0 */
    s32 state;                 /* 0x25C4 */
    u8 pad_25C8[0x25E9 - 0x25C8];
    u8 b25E9;                  /* 0x25E9 */
    u8 pad_25EA[0x25ED - 0x25EA];
    u8 no_firing;              /* 0x25ED */
    u8 pad_25EE[0x28BC - 0x25EE];
    s32 aiming_fire_wait;      /* 0x28BC */
} Hero_0038A708;
typedef struct {
    u8 pad_0[0x10];
    u8 landing[0x10];          /* 0x10 */
    f32 timer;                 /* 0x20 */
    s32 w24;                   /* 0x24 */
    s32 w28;                   /* 0x28 */
    s32 rumble;                /* 0x2C */
} NitroGunVars;
typedef struct {
    u8 pad_0[0x20];
    u8 phase;                  /* 0x20 */
    u8 pad_21[0x42 - 0x21];
    u8 b42;                    /* 0x42 */
    u8 b43;                    /* 0x43 */
    u8 pad_44[0x60 - 0x44];
    u8 b60;                    /* 0x60 */
    u8 pad_61[0x68 - 0x61];
    NitroGunVars *vars;       /* 0x68 */
} NitroGunMoby;
typedef struct { u8 pad_0[0x50]; f32 rate; u8 pad_54[0xF0 - 0x54]; } Row_0038A708;
typedef struct { s32 w[5]; } Skip_0038A708;
typedef struct { s32 w[6]; } Skip2_0038A708;
extern Hero_0038A708 hero_us;
extern u8 *hero_pad_us;
extern s32 level_current_us;
extern u8 nitro_weapon_row_us[];
extern u8 D_L01_001DB030;
extern s32 level_custom_gravity_us;
extern s32 D_L01_001E1F90;
extern f32 D_L01_001DDEE8;
__asm__(".extern D_L01_001DDEE8, 4");
extern f32 D_L01_001DDEEC;
__asm__(".extern D_L01_001DDEEC, 4");
extern f32 D_L01_001DDEF0;
__asm__(".extern D_L01_001DDEF0, 4");
extern f32 D_L01_001DDEF4;
__asm__(".extern D_L01_001DDEF4, 4");
extern Skip_0038A708 D_L01_001DDEF8;
extern Skip2_0038A708 D_L01_001DDF10;
extern u8 D_L01_002B3CE0[];
extern Row_0038A708 weapon_table_l01_us[];
extern void func_003BDA38(void *, s32, void *);
extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
extern u8 *func_0037E0B8(void *);
extern s32 func_00388398(void *);
extern u8 *gun_aim_target(void *, void *, f32, f32, f32, f32, void *, s32, s32, s32, f32, s32, void *, s32, s32, s32);
extern void nitro_v5_arc(void *, void *, void *, s32, f32, f32, f32, f32);
extern s32 throw_landing_find_us(f32, void *, void *, void *, void *, void *, s32, s32);
extern void hero_fire_stop(void);
extern s32 ammo_use(s32, s32);
extern void hero_fire_anim_us(s32);
extern s32 rumble_start(void *, void *);
extern void func_00389158(void *, void *, void *, f32);
extern f32 func_00388770(void *);
extern void func_00388830(void *, void *, f32);
extern void func_L01_00361880(void *, void *, void *, s32, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern s32 ammo_get(s32);
extern void rumble_stop(s32, void *);
extern s32 timer_tick_seconds(void *);
extern void draw_callback_add(void *, void *);
extern void nitro_v5_marker_draw(void *);

void nitro_v5_update_us(NitroGunMoby *m)
{
    NitroGunVars *vars = m->vars;
    u8 *target;
    S_38C110v pos;
    union { Skip_0038A708 skip; S_38C110v dir; } u;
    Skip2_0038A708 skip2;
    s32 at;
    s32 at2;
    s32 can_fire;

    func_003BDA38(m, 0, &pos);
    if (m->b42 == m->b43 && (m->b60 & 2))
        moby_anim_blend_flags((u8 *)m, 1, 0, 2, 0);
    target = 0;
    if (hero_us.lockon_target != 0 && hero_us.lockon_target[0x20] != 0xFE &&
        hero_us.lockon_target[0x20] != 0xFD) {
        f32 *health = (f32 *)func_0037E0B8(hero_us.lockon_target);
        if (health != 0 && 0.0f < *health)
            target = hero_us.lockon_target;
    }
    can_fire = 1;
    if (hero_us.state == 0x1D || hero_us.state == 1) {
        if (func_00388398(&hero_us.aiming_fire_wait) == 0)
            can_fire = 0;
    } else {
        hero_us.aiming_fire_wait = 0x28;
        if (target == 0) {
            u.skip = D_L01_001DDEF8;
            target = gun_aim_target(&pos, &hero_us.aim, 0.39269909262657166f, 1.5707963705062866f,
                                       11.100000381469727f, 0.0f, &at, 0, 0, 0, 0.0f, 0, &u.skip, 1, -1, 0);
        }
    }
    if (D_L01_001DB030 != 0 && level_current_us == 5) {
        skip2 = D_L01_001DDF10;
        target = gun_aim_target(&pos, &hero_us.aim, 0.8726646304130554f, 1.0471975803375244f,
                                   30.0f, 0.0f, &at2, 0, 0, 0, 0.0f, 0, &skip2, 1, -1, 0);
        if (target != 0 && *(s16 *)(target + 0xAA) == 0x1A13) {
            D_L01_001DDEE8 = 10.0f;
            D_L01_001DDEF4 = 50.0f;
        } else {
            D_L01_001DDEE8 = 12.0f;
            D_L01_001DDEF4 = 12.5f;
        }
    } else if (level_custom_gravity_us != 0) {
        D_L01_001DDEE8 = 6.0f;
        D_L01_001DDEF4 = 12.5f;
    } else {
        D_L01_001DDEE8 = 12.0f;
        D_L01_001DDEF4 = 12.5f;
    }
    nitro_v5_arc(&u.dir, &pos, target, 0, D_L01_001DDEEC, D_L01_001DDEE8,
                      D_L01_001DDEF4 * 0.0166666675f, D_L01_001DDEF0 * 0.000277777785f);
    vars->w24 = throw_landing_find_us(D_L01_001DDEF0 * 0.000277777785f, &pos, &u.dir, vars, vars->landing,
                                  m, 0, 0);
    switch (m->phase) {
    case 0:
        m->phase = 1;
        vars->rumble = -1;
        vars->timer = 0.0f;
        vars->w28 = 0;
    case 1:
        if (hero_us.i1D8 >= 0x15)
            hero_fire_stop();
        if (can_fire && vars->timer == 0.0f && hero_us.no_firing == 0 &&
            (*(s32 *)(hero_pad_us + 0x1A0) & hero_us.fire_button) &&
            hero_us.i1220 >= 0x17) {
            if (ammo_use(-1, 1)) {
                D_L01_001E1F90 = 1;
                hero_fire_anim_us(-1);
                vars->rumble = rumble_start(D_L01_002B3CE0, 0);
                moby_anim_blend_flags((u8 *)m, 2, 0, 2, 0);
                if (target != 0)
                    func_00389158(&u.dir, &u.dir, hero_us.moby + 0xD0, -0.17453292012214661f);
                else
                    func_00389158(&u.dir, &u.dir, hero_us.moby + 0xD0, 0.08726646006107330f);
                if (func_00388770(&u.dir) > 0.5f)
                    func_00388830(&u.dir, &u.dir, 0.366666675f);
                func_L01_00361880(&pos, &u.dir, m, 1, 0);
                func_0039FE80(0, 0, m);
                vars->timer = 1.0f / (weapon_table_l01_us + nitro_weapon_row_us[0])->rate;
            } else if ((*(s32 *)(hero_pad_us + 0x1A4) & hero_us.fire_button) || D_L01_001E1F90 == 1) {
                func_0039FE80(1, 0, m);
                D_L01_001E1F90 = 0;
            }
            if (!((*(s32 *)(hero_pad_us + 0x1A0) & hero_us.fire_button) && ammo_get(-1) &&
                  hero_us.b25E9 != 0) && vars->rumble >= 0) {
                rumble_stop(vars->rumble, 0);
                vars->rumble = -1;
            }
        }
        break;
    }
    timer_tick_seconds(&vars->timer);
    draw_callback_add(nitro_v5_marker_draw, m);
}
/* localdecomp:end func_L01_003893E8 */
