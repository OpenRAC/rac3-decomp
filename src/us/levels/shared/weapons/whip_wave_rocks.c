#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/particle.h"
extern int rand_int_us(int,int);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
typedef struct {
    /* 0x000 */ u8 pad0[0xD4];
    /* 0x0D4 */ u8 *puff_tex;
    /* 0x0D8 */ u8 pad1[0x184 - 0xD8];
    /* 0x184 */ u8 *rock_tex;
} WhipWaveParticleTextures;
extern s32 level_current_us;
extern void vec_random_direction_length(vu0_v4 *v, f32 a, f32 b);
extern f32 rand_range_us(f32 a, f32 b);
extern s32 rand_below_us(s32 a);
extern struct Particle *particle_spawn_sprite_us(void *pos, vu0_v4 *vel, s32 life, s32 col, s32 d, s32 e, s32 f, f32 a, f32 b, f32 c, s32 g);


/* localdecomp:start func_L01_00393E28 */
extern WhipWaveParticleTextures particle_type_textures_us;
extern s32 whip_wave_rock_count_us;
__asm__(".extern D_L01_001DE0D0, 4");
extern f32 whip_wave_rock_speed_us;
__asm__(".extern D_L01_001DE0D4, 4");
extern f32 whip_wave_rock_lift_min_us;
__asm__(".extern D_L01_001DE0D8, 4");
extern f32 whip_wave_rock_lift_max_us;
__asm__(".extern D_L01_001DE0DC, 4");
extern s32 rand_int_us(s32 a, s32 b);

/* Two 0x61 rocks thrown up where the whip's V4 shock wave casts onto some ground materials. */
void whip_wave_rocks_us(void *pos, s32 high) {
    vu0_v4 vel;
    f32 size;
    s32 i, col_a, col_b, pick;
    struct Particle *p;

    for (i = 0; i < whip_wave_rock_count_us; i++) {
        if (high == 0) {
            vec_random_direction_length(&vel, 0.0166666675f, whip_wave_rock_speed_us * 0.0166666675f);
            vel.z = fabs_asm(vel.z) + rand_range_us(whip_wave_rock_lift_min_us, whip_wave_rock_lift_max_us) * 0.0166666675f;
        } else {
            vec_random_direction_length(&vel, 0.0166666675f, 0.0416666679f);
            vel.z = fabs_asm(vel.z) + rand_range_us(7.0f, 10.5f) * 0.0166666675f;
        }
        size = rand_range_us(0.0599999986589f, 0.219999998808f);
        rand_below_us(3);
        if (level_current_us == 0x29) {
            pick = rand_below_us(3);
            col_a = 0x5A523E; col_b = 0x605129;
        } else {
            pick = rand_below_us(3);
            col_a = 0x273538; col_b = 0x263438;
        }
        if (pick != 0) col_a = col_b;
        p = particle_spawn_sprite_us(pos, &vel, (rand_int_us(90, 150)), col_a, -2, 0x7F, 0x7F, size * 210000.0f, size * 210000.0f, 0.00433333358f, 0);
        if (p != 0) {
            u8 tex = particle_type_textures_us.rock_tex[rand_below_us(3) + 10];
            p->blend = 0x44;
            p->texture = tex;
        }
    }
}
/* localdecomp:end func_L01_00393E28 */
