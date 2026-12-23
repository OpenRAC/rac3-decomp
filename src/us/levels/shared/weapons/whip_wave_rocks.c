#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00395288 (src/levels/shared/L01_00391F98.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern int func_0037E208(int,int);
extern float fe_func_00382538(void),func_0037E250(float,float),func_L01_00443A18(float,float);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_395020;
typedef struct { u8 pad0[0xD4]; u8 *puff_tex; u8 pad1[0x184 - 0xD8]; u8 *rock_tex; } WhipWaveParticleTextures;
extern s32 level_current_us;
extern void vec_random_direction_length(V4_395020 *v, f32 a, f32 b);
extern f32 func_0037E250(f32 a, f32 b);
extern s32 func_0037E1D8(s32 a);
extern u8 *particle_spawn_sprite(void *pos, V4_395020 *vel, s32 life, s32 col, s32 d, s32 e, s32 f, f32 a, f32 b, f32 c, s32 g);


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
extern s32 func_0037E208(s32 a, s32 b);

/* whip_wave_rocks: two 0x61 rocks thrown up where the whip's V4 shock wave casts onto some ground materials */
void whip_wave_rocks_us(void *pos, s32 high) {
    V4_395020 vel;
    f32 size;
    s32 i, col_a, col_b, pick;
    u8 *p;

    for (i = 0; i < whip_wave_rock_count_us; i++) {
        if (high == 0) {
            vec_random_direction_length(&vel, 0.0166666675f, whip_wave_rock_speed_us * 0.0166666675f);
            vel.z = fabs_asm(vel.z) + func_0037E250(whip_wave_rock_lift_min_us, whip_wave_rock_lift_max_us) * 0.0166666675f;
        } else {
            vec_random_direction_length(&vel, 0.0166666675f, 0.0416666679f);
            vel.z = fabs_asm(vel.z) + func_0037E250(7.0f, 10.5f) * 0.0166666675f;
        }
        size = func_0037E250(0.0599999986589f, 0.219999998808f);
        func_0037E1D8(3);
        if (level_current_us == 0x29) {
            pick = func_0037E1D8(3);
            col_a = 0x5A523E; col_b = 0x605129;
        } else {
            pick = func_0037E1D8(3);
            col_a = 0x273538; col_b = 0x263438;
        }
        if (pick != 0) col_a = col_b;
        p = particle_spawn_sprite(pos, &vel, (func_0037E208(90, 150)), col_a, -2, 0x7F, 0x7F, size * 210000.0f, size * 210000.0f, 0.00433333358f, 0);
        if (p != 0) {
            u8 tex = particle_type_textures_us.rock_tex[func_0037E1D8(3) + 10];
            p[3] = 0x44;
            p[2] = tex;
        }
    }
}
/* localdecomp:end func_L01_00393E28 */
