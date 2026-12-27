#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"

/* localdecomp:start func_L30_003B1680 */
extern s32 D_001DECD4_sda;
__asm__(".extern D_001DECD4_sda, 4");
extern f32 D_001DECE0_sda;
__asm__(".extern D_001DECE0_sda, 4");
extern f32 D_001DECE4_sda;
__asm__(".extern D_001DECE4_sda, 4");
extern s32 D_001DECD8_sda;
__asm__(".extern D_001DECD8_sda, 4");
extern s32 D_001DECDC_sda;
__asm__(".extern D_001DECDC_sda, 4");
extern s32 D_001DECB8_sda;
__asm__(".extern D_001DECB8_sda, 4");
extern f32 D_001DECB4_sda;
__asm__(".extern D_001DECB4_sda, 4");
extern s32 D_001DEC9C_sda;
__asm__(".extern D_001DEC9C_sda, 4");
extern s32 D_001DECA8_sda;
__asm__(".extern D_001DECA8_sda, 4");
extern s32 D_001DECA0_sda;
__asm__(".extern D_001DECA0_sda, 4");
extern s32 D_001DECAC_sda;
__asm__(".extern D_001DECAC_sda, 4");
extern s32 D_001DECA4_sda;
__asm__(".extern D_001DECA4_sda, 4");
extern s32 D_001DECB0_sda;
__asm__(".extern D_001DECB0_sda, 4");
extern s32 D_001DECC0_sda;
__asm__(".extern D_001DECC0_sda, 4");
extern s32 D_001DECC8_sda;
__asm__(".extern D_001DECC8_sda, 4");
extern f32 D_001DECCC_sda;
__asm__(".extern D_001DECCC_sda, 4");
extern f32 D_001DECD0_sda;
__asm__(".extern D_001DECD0_sda, 4");
extern s32 D_001DECBC_sda;
__asm__(".extern D_001DECBC_sda, 4");
extern s32 D_001DECC4_sda;
__asm__(".extern D_001DECC4_sda, 4");
extern u8 *D_L30_0021F098[];
extern u8 *crawler_particle_texture_table_us[];
extern u8 *D_L30_0021F204[];
extern u8 *D_L30_0021F208[];
extern void rand_direction_us(void *, f32, f32);
extern struct Particle *particle_spawn_fading_sprite(void *, s32, s32, f32, f32, s32);

/* Spawns a burst of effect particles at a position: a loop of random-direction particles with
 * downward y, then several fixed particles of different sizes at the point, some tinted from a
 * colour table. */
void vidcomic_explosion_flash_us(u8 *a0) {
    vu0_v4 v;
    s32 i;
    struct Particle *r;

    for (i = 0; i < D_001DECD4_sda; i++) {
        rand_direction_us(&v, D_001DECE0_sda, D_001DECE0_sda * 0.5f);
        v.y = -fabs_asm(v.y);
        vec_add_ba(&v, &v, a0);
        r = particle_spawn_fading_sprite(&v, D_001DECD8_sda, D_001DECDC_sda, D_001DECE4_sda, D_001DECE4_sda * 0.4f, D_001DECB8_sda);
        if (r != 0) {
            r->texture = D_L30_0021F098[0x16C / 4][2];
        }
    }
    particle_spawn_fading_sprite(a0, D_001DEC9C_sda, D_001DECA8_sda, D_001DECB4_sda * 0.65f, D_001DECB4_sda * 0.1f, D_001DECB8_sda);
    r = particle_spawn_fading_sprite(a0, D_001DECA0_sda, D_001DECAC_sda, D_001DECB4_sda * 1.75f, D_001DECB4_sda * 0.4f, D_001DECB8_sda);
    if (r != 0) {
        r->texture = crawler_particle_texture_table_us[0][2];
    }
    particle_spawn_fading_sprite(a0, D_001DECA4_sda, D_001DECB0_sda, D_001DECB4_sda * 1.35f, D_001DECB4_sda * 0.15f, D_001DECB8_sda);
    r = particle_spawn_fading_sprite(a0, D_001DECC0_sda, D_001DECC8_sda, D_001DECCC_sda, D_001DECD0_sda, D_001DECBC_sda);
    if (r != 0) {
        r->texture = D_L30_0021F204[0][2];
    }
    r = particle_spawn_fading_sprite(a0, D_001DECC4_sda, D_001DECC8_sda, D_001DECCC_sda * 0.7f, D_001DECD0_sda, D_001DECBC_sda);
    if (r != 0) {
        r->texture = D_L30_0021F208[0][4];
    }
}
/* localdecomp:end func_L30_003B1680 */
