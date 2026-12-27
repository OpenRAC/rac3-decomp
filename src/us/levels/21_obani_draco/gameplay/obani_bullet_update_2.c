#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_21.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
#include "vu0.h"
extern void obani_shot_emit_trail_us(u8 *arg0);

/* localdecomp:start func_L21_003AF6C8 */
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern u8 D_L21_001D66B0_003AF6C8;
extern u8 *D_L21_0021E6C4[];

/* Emits one trail sprite at the shot's position, living 20 to 30 frames with a random spin. */
void obani_shot_emit_trail_us(u8 *moby) {
    u8 *pos;
    s32 life;
    struct Particle *r;

    pos = moby + 0x10;
    life = rand_int_us(0x14, 0x1E);
    r = particle_spawn_sprite_us(pos, &D_L21_001D66B0_003AF6C8, life, 0x7FFFFFFF, rand_int_us(-5, 5), 0x4F, 0, 210000.0f, 0.0f, -0.00027777778450399637f, 0);
    if (r != 0) {
        r->texture = D_L21_0021E6C4[0][3];
    }
}
/* localdecomp:end func_L21_003AF6C8 */
