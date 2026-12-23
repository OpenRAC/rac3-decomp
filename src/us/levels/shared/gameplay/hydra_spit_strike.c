#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00321A80 (src/levels/shared/L01_0031C1D0.c). */
#include "common.h"

/* localdecomp:start func_L01_00321580 */
#include "vu0.h"
typedef struct {
    f32 vector[4];
    u8 *owner;
    u32 flags;
    u8 kind;
    u8 subtype;
    u16 class_id;
    f32 damage;
    s32 enabled;
} HydraSpitDamage;
typedef int s128_00321608 __attribute__((mode(TI)));
typedef union {
    s128_00321608 q;
    f32 f[4];
} HydraArcEnd;

typedef struct {
    u8 pad0[0x6C];
    f32 f6C;
    u8 pad70[0x80];
} WeaponDamageRow;

typedef struct { u8 x0; u8 x1; u8 pad[238]; } HydraChargeWeaponRow;
typedef struct { u8 pad0[0x25C0]; u8 *moby; } Hero_00321580;
typedef struct { vu0_v4 position; u8 pad[0x450]; } Camera_0031F2E8;
extern s32 hydra_arc_count_us;
extern HydraArcEnd hydra_arc_ends_us[];
extern WeaponDamageRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern Hero_00321580 hero_us;
extern Camera_0031F2E8 D_L01_001E2A40_00321580[];
extern u8 coll_result_us[];
extern void func_00388830(f32 *, s32, f32);
extern s32 func_003CE740(void *, void *, s32, u8 *, s32);
extern f32 func_0037E250(f32, f32);
extern void func_0037E4B8(f32 *, f32, f32, f32);
extern u8 hero_gravity_down_us[];
extern u8 *particle_type_textures_us[];
extern vu0_v4 coll_hit_point_us_l01;
__asm__(".extern D_L01_001DC980, 4");
void hydra_spit_strike_us(u8 *self) {
    extern f32 vec_distance_squared(void *, void *);
    extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern s32 ball_damage_pushed(u8 *, f32 *, s32, s32, s32, s32, f32, f32, f32);
    extern f32 func_00388A28(f32, f32);
    extern void func_003886E8(void *, void *, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 func_00389380(f32, f32);
    extern u8 *particle_spawn_ember_us(f32 *, f32 *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    HydraSpitDamage hit;
    vu0_v4 delta;
    f32 velocity[4] __attribute__((aligned(16)));
    f32 position[4] __attribute__((aligned(16)));
    HydraArcEnd *end;
    WeaponDamageRow *weapon;
    u8 *cam;
    u8 *particle;
    u8 *vars;
    u8 *mob;
    s32 i;
    s32 j;
    s32 spin;
    f32 angle;
    f32 size;
    f32 speed;
    f32 elevation;

    for (i = 0; i < hydra_arc_count_us; i++) {
        end = &hydra_arc_ends_us[i];
        hit.owner = self;
        hit.flags = 0x410000;
        hit.damage = weapon_table_l01_us[item_weapon_rows_us[0x47]].f6C;
        hit.enabled = 1;
        vec_sub_ba(hit.vector, end, self + 0x10);
        func_00388830(hit.vector, (s32)hit.vector, 0.7f);
        hit.class_id = *(u16 *)(self + 0xAA);
        hit.vector[3] = 5627.9248046875f;
        hit.kind = 1;
        hit.subtype = 1;
        if (vec_distance_squared(self + 0x10, end) < 3600.0f &&
            func_003CE740(self + 0x10, end, 0, mob = hero_us.moby, (s32)&hit) != 0) {
            weapon = &weapon_table_l01_us[item_weapon_rows_us[0x47]];
            if (((HydraChargeWeaponRow *)weapon)->x1 >= 4) {
                ball_damage_pushed(self, end->f, 0x410000, 0, 1, 0, 2.0f, weapon->f6C, 0.0f);
            } else {
                ball_damage_pushed(self, end->f, 0x410000, 0, 1, 0, 1.0f, weapon->f6C, 0.0f);
            }
            vec_sub_ab(&delta, &D_L01_001E2A40_00321580, &coll_hit_point_us_l01);
            angle = func_00388A28(delta.x, delta.y);
            cam = (u8 *)coll_result_us;
            for (j = 0; j < 20; j++) {
                func_003886E8(velocity, hero_gravity_down_us, -(func_0037E250(0.2f, 3.0f) * 0.016666668f));
                spin = rand_range_signed(1.0f, 2.0f);
                size = func_0037E250(0.3f, 0.75f) * 210000.0f;
                position[0] = *(f32 *)(cam + 0x20) + rand_range_signed(0.0f, 0.2f);
                position[1] = *(f32 *)(cam + 0x24) + rand_range_signed(0.0f, 0.2f);
                position[2] = *(f32 *)(cam + 0x28) + rand_range_signed(0.0f, 0.2f);
                particle = particle_spawn_smoke_us(position, 0.0f, 1.0f, 1.01f, size, spin, velocity, 0x7F202020, 0);
                if (particle != 0) {
                    particle[3] = 0x44;
                    *(s16 *)(particle + 0xA) = 90;
                    vars = particle + 0x20;
                    particle[9] = 0x44;
                    *(f32 *)(vars + 0x1C) = 5.0f;
                    *(s32 *)(vars + 4) = 3;
                    vars[0xA] = 0x30;
                    vars[0xB] = particle[0xA];
                }
                speed = func_0037E250(1.0f, 2.0f);
                elevation = func_0037E250(0.0f, 1.3962634f);
                size = func_00389380(angle, rand_range_signed(0.0f, 1.3962634f));
                func_0037E4B8(velocity, speed * 0.016666668f, size, elevation);
                position[0] = *(f32 *)(cam + 0x20) + rand_range_signed(0.0f, 0.1f);
                position[1] = *(f32 *)(cam + 0x24) + rand_range_signed(0.0f, 0.1f);
                position[2] = *(f32 *)(cam + 0x28) + rand_range_signed(0.0f, 0.1f);
                size = func_0037E250(0.25f, 0.7f) * 210000.0f;
                particle = particle_spawn_ember_us(position, velocity, 30, 127, 0x7FFF8040, spin, size, 500.0f, 1.0f, 0.0f, 0.0f);
                if (particle != 0) {
                    particle[2] = particle_type_textures_us[0x61][6];
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00321580 */
