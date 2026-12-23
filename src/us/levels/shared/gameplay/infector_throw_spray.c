#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

typedef struct { u8 pad0; u8 kind; u8 pad2[0xEE]; } InfectorSprayWeaponRow;
extern u8 item_weapon_rows_us[];
extern InfectorSprayWeaponRow weapon_table_l01_us[];

/* localdecomp:start func_L01_00368FE8 */
typedef struct {
    u8 pad0[0x25C0];
    u8 *x25C0;
} InfectorSprayHeroView;
extern InfectorSprayHeroView D_001A4BE0_00369E28;
extern u8 *D_L01_00221118_00369E28[];
extern vu0_v4 D_L01_001EAAA0_00369E28;

void infector_throw_spray_us(u8 *moby, vu0_v4 *pos, vu0_v4 *vel) {
    extern f32 func_0037E250(f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern void func_00388830(void *, void *, f32);
    extern s32 func_003CE740(void *, void *, s32, void *, s32);
    extern void func_003886C0(void *, void *, void *, f32);
    extern void gravity_up(void *, void *);
    extern s32 hero_ground_carry_check(void);
    /* The level 33 copy calls its own instance of this helper. */
    extern void func_L01_00368E20_00368FE8(vu0_v4 *pos);
    extern void func_00389158(void *, void *, void *, f32);
    extern s32 func_0037E1D8(s32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void particle_spawn_spark_us(void *, void *, s32, f32, f32);
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 d;
    s32 i;
    s32 j;
    s32 n;
    s32 m;
    u8 *p;
    vu0_v4 *pd;
    vu0_v4 *pc;
    vu0_v4 *pb;

    if ((&weapon_table_l01_us[item_weapon_rows_us[0x37]])->kind >= 2) {
        a = *(vu0_v4 *)(D_001A4BE0_00369E28.x25C0 + 0xC0);
        n = 16;
        m = 8;
        func_00388830(&a, &a, 12.0f);
        vec_add_ab(&b, &a, pos);
        pb = &b;
        pd = &d;
        pc = &c;
        for (j = 0; j < m; j++) {
            func_003886C0(&d, pos, pb, func_0037E250(0.0f, 1.0f));
            gravity_up(&d, &c);
            func_00388830(&c, &c, -5.0f);
            vec_add_ab(&c, &d, &c);
            if (hero_ground_carry_check() == 0 && func_003CE740(pd, pc, 0, D_001A4BE0_00369E28.x25C0, 0) != 0) {
                func_L01_00368E20_00368FE8(&D_L01_001EAAA0_00369E28);
            }
        }
        for (i = 0; i < n + 4; i++) {
            s32 life;
            func_00389158(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xD0, func_0037E250(-2.0f, 1.0f) * 0.017453292f);
            func_00389158(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xE0, func_0037E250(-3.0f, 3.0f) * 0.017453292f);
            func_00388830(vel, vel, func_0037E250(0.2f, 0.6f));
            life = func_0037E208(30, 50);
            p = particle_spawn_sprite(pos, vel, life, 0x5A182, func_0037E208(1, 4), 0x30, 0, 63000.004f, 42000.0f, 0.001388888923f, 0);
            if (p != 0) {
                p[3] = func_0037E1D8(2) ? 0x48 : 0x44;
                p[2] = *D_L01_00221118_00369E28[105];
            }
        }
        for (i = 0; i < n; i++) {
            s32 life;
            func_00389158(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xD0, func_0037E250(-0.5f, 1.0f) * 0.017453292f);
            func_00389158(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xE0, func_0037E250(-1.0f, 1.0f) * 0.017453292f);
            func_00388830(vel, vel, func_0037E250(0.2f, 0.5f));
            life = func_0037E208(30, 50);
            p = particle_spawn_sprite(pos, vel, life, 0x5A182, func_0037E208(-1, -3), 0x20, 0, 84000.0f, 168000.0f, 0.001388888923f, 0);
            if (p != 0) {
                p[3] = func_0037E1D8(2) ? 0x48 : 0x44;
                p[2] = *D_L01_00221118_00369E28[23];
            }
        }
        for (i = 0; i < m + 4; i++) {
            func_00389158(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xD0, func_0037E250(-2.0f, 1.0f) * 0.017453292f);
            func_00389158(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xE0, func_0037E250(-3.0f, 3.0f) * 0.017453292f);
            func_00388830(vel, vel, func_0037E250(0.2f, 0.6f));
            p = particle_spawn_sprite(pos, vel, func_0037E208(30, 50), 0x5A182, -1, 0x30, 0, 63000.004f, 21000.0f, 0.001111111138f, 0);
            if (p != 0) {
                p[3] = func_0037E1D8(2) ? 0x48 : 0x44;
                p[2] = *D_L01_00221118_00369E28[34];
            }
            func_00388830(vel, vel, func_0037E250(0.25f, 0.5f));
        }
        for (i = 0; i < m + 4; i++) {
            func_00389158(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xD0, func_0037E250(-2.0f, 1.0f) * 0.017453292f);
            func_00389158(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xE0, func_0037E250(-3.0f, 3.0f) * 0.017453292f);
            func_00388830(vel, vel, func_0037E250(0.2f, 0.5f));
            particle_spawn_spark_us(pos, vel, 0x4005A182, -1.0f, -0.00555555569f);
        }
    } else {
        n = 16;
        m = 8;
        for (i = 0; i < n; i++) {
            s32 life;
            func_00389158(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xD0, func_0037E250(-2.5f, 1.0f) * 0.017453292f);
            func_00389158(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xE0, func_0037E250(-4.0f, 4.0f) * 0.017453292f);
            func_00388830(vel, vel, func_0037E250(0.1f, 0.5f));
            life = func_0037E208(30, 50);
            p = particle_spawn_sprite(pos, vel, life, 0x5A182, func_0037E208(1, 4), 0x30, 0, 63000.004f, 42000.0f, 0.0002777777845f, 0);
            if (p != 0) {
                p[3] = func_0037E1D8(2) ? 0x48 : 0x44;
                p[2] = *D_L01_00221118_00369E28[105];
            }
        }
        for (i = 0; i < m + 4; i++) {
            s32 life;
            func_00389158(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xD0, func_0037E250(-0.5f, 1.0f) * 0.017453292f);
            func_00389158(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xE0, func_0037E250(-1.0f, 1.0f) * 0.017453292f);
            func_00388830(vel, vel, func_0037E250(0.1f, 0.4f));
            life = func_0037E208(20, 40);
            p = particle_spawn_sprite(pos, vel, life, 0x5A182, func_0037E208(-1, -3), 0x20, 0, 84000.0f, 168000.0f, 0.0f, 0);
            if (p != 0) {
                p[3] = func_0037E1D8(2) ? 0x48 : 0x44;
                p[2] = *D_L01_00221118_00369E28[23];
            }
        }
        for (i = 0; i < m; i++) {
            func_00389158(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xD0, func_0037E250(-2.5f, 1.0f) * 0.017453292f);
            func_00389158(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xE0, func_0037E250(-4.0f, 4.0f) * 0.017453292f);
            func_00388830(vel, vel, func_0037E250(0.1f, 0.5f));
            p = particle_spawn_sprite(pos, vel, func_0037E208(20, 40), 0x5A182, -1, 0x30, 0, 63000.004f, 21000.0f, 0.0f, 0);
            if (p != 0) {
                p[3] = func_0037E1D8(2) ? 0x48 : 0x44;
                p[2] = *D_L01_00221118_00369E28[34];
            }
            func_00388830(vel, vel, func_0037E250(0.25f, 0.5f));
        }
        for (i = 0; i < m; i++) {
            func_00389158(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xD0, func_0037E250(-2.5f, 1.0f) * 0.017453292f);
            func_00389158(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xE0, func_0037E250(-4.0f, 4.0f) * 0.017453292f);
            func_00388830(vel, vel, func_0037E250(0.1f, 0.4f));
            particle_spawn_spark_us(pos, vel, 0x4005A182, -1.0f, -0.00555555569f);
        }
    }
}
/* localdecomp:end func_L01_00368FE8 */
