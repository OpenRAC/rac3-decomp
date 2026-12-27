#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_0034B208 */
#include "vu0.h"
extern f32 D_001DD4B8_sda;
__asm__(".extern D_001DD4B8_sda, 4");
extern f32 D_001DD4BC_sda;
__asm__(".extern D_001DD4BC_sda, 4");
extern f32 D_001DD4C0_sda;
__asm__(".extern D_001DD4C0_sda, 4");
extern s32 D_001DD4C4_sda;
__asm__(".extern D_001DD4C4_sda, 4");
extern f32 D_001DD4C8_sda;
__asm__(".extern D_001DD4C8_sda, 4");
extern f32 D_001DD4CC_sda;
__asm__(".extern D_001DD4CC_sda, 4");
extern f32 D_001DD4D0_sda;
__asm__(".extern D_001DD4D0_sda, 4");
extern f32 D_001DD4D4_sda;
__asm__(".extern D_001DD4D4_sda, 4");
extern s32 D_001DD4D8_sda;
__asm__(".extern D_001DD4D8_sda, 4");
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern s32 colour_lerp_us(s32, s32, f32);
extern u8 *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void particle_spawn_sparkle(f32 *, s32, s32, s32, s32, void *, f32, f32, f32, s32);

typedef struct Vars_34C0E8 {
    u8 pad0[0x20];
    s32 unk_20;
    s32 unk_24;
    u8 pad28[4];
    f32 unk_2C;
} Vars_34C0E8;

/* Spawns the projectile's sparkle effect each frame: sprite particles at random offsets with a
 * colour from colour_lerp, and, half the time, two particle_spawn_sparkle sparkles. */
void vidcomic_shot_emit_particles_us(void *moby) {
    struct Moby *obj = moby;
    Vars_34C0E8 *vars = obj->pvar;
    f32 lv[4];
    f32 vel[4];
    s32 dir;

    vars->unk_2C = vars->unk_2C + D_001DD4D4_sda;
    if (vars->unk_2C > 1.0f) {
        do {
            f32 size;
            s32 col;
            vars->unk_2C = vars->unk_2C - 1.0f;
            qzero(lv);
            lv[0] = rand_range_us(-D_001DD4C8_sda, D_001DD4C8_sda);
            lv[2] = rand_range_us(-D_001DD4C8_sda, D_001DD4C8_sda);
            vec_add_ba(lv, lv, &obj->position);
            qzero(vel);
            col = colour_lerp_us(vars->unk_20, vars->unk_24, rand_range_us(0.0f, 1.0f));
            size = rand_range_us(D_001DD4CC_sda, D_001DD4D0_sda);
            particle_spawn_sprite_us(lv, vel, D_001DD4C4_sda, col, rand_int_us(-4, 4), 0x80, 0, size, 0.0f, D_001DD4C0_sda, D_001DD4D8_sda);
        } while (vars->unk_2C > 1.0f);
    }
    if (rand_below_us(2) == 0) {
        f32 size = rand_range_us(D_001DD4B8_sda, D_001DD4BC_sda);
        dir = rand_below_us(2);
        if (dir == 0) {
            dir--;
        }
        particle_spawn_sparkle((&obj->position), 5, 0x7F7F2020, 0, dir, vars, size * 0.1f, size, 0.0f, 0);
        particle_spawn_sparkle((f32 *)(&obj->position), 5, 0x7F7F7F7F, 1, -dir, vars, size * 0.07f, size * 0.7f, 0.0f, 0);
    }
}
/* localdecomp:end func_L30_0034B208 */
