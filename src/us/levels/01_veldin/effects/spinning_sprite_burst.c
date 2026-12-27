#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_003E1748 */
extern f32 D_001DF660_sda;
__asm__(".extern D_001DF660_sda, 4");
extern f32 D_001DF668_sda;
__asm__(".extern D_001DF668_sda, 4");
extern f32 D_001DF66C_sda;
__asm__(".extern D_001DF66C_sda, 4");
extern s32 D_001DF670_sda;
__asm__(".extern D_001DF670_sda, 4");
extern f32 D_001DF674_sda;
__asm__(".extern D_001DF674_sda, 4");
extern s32 D_001DF678_sda;
__asm__(".extern D_001DF678_sda, 4");
extern s32 D_001DF67C_sda;
__asm__(".extern D_001DF67C_sda, 4");
extern u8 *particle_type_textures_us[];

extern void rand_direction_us(void *, f32, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);

/* Spawns count particles with a random direction and size around obj, using `particle_spawn_spinning_sprite`, and
 * tags each with fixed flag bytes and a random colour or texture index. */
void spinning_sprite_burst_us(f32 scale, u8 *obj, s32 count) {
    u8 loc[0x10];
    struct Particle *r;
    s32 k;
    s32 i;
    s32 c1;
    s32 c2;
    f32 s1;
    f32 s2;

    rand_direction_us(loc, D_001DF660_sda * 0.5f * 0.016666668f, D_001DF660_sda * 0.016666668f);
    for (i = 0; i < count; i++) {
        rand_direction_us(loc, D_001DF668_sda * 0.5f * 0.016666668f, D_001DF668_sda * 0.016666668f);
        k = rand_int_us(-1, 1);
        if (rand_below_us(2) != 0) {
            c1 = D_001DF678_sda;
        } else {
            c1 = D_001DF67C_sda;
        }
        c2 = D_001DF67C_sda;
        s1 = D_001DF66C_sda * scale;
        s2 = s1 * 0.35f;
        r = particle_spawn_spinning_sprite(obj, loc, D_001DF670_sda, k, c1, c2 & 0xFFFFFF, s1 * 210000.0f, s2 * 210000.0f,
                              rand_range_us(D_001DF674_sda * 0.6f, D_001DF674_sda), 0);
        if (r != 0) {
            r->draw_range = 0xF2;
            r->blend = 0x44;
            r->texture = rand_below_us(6) != 0 ? *particle_type_textures_us[0x10 / 4] : particle_type_textures_us[0x184 / 4][3];
        }
    }
}
/* localdecomp:end func_L01_003E1748 */
