#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/particle.h"

/* localdecomp:start func_L30_003A1358 */
#include "vu0.h"


__asm__(".extern D_L30_001DEA40, 8");
extern vu0_v4 D_L30_001DEA40 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DE948_003A1358, 4");
__asm__(".extern D_L30_001DE94C, 4");
__asm__(".extern D_L30_001DE954_003A1358, 4");
__asm__(".extern D_L30_001DE958_003A1358, 4");
__asm__(".extern D_L30_001DE95C_003A1358, 4");
__asm__(".extern D_L30_001DE960_003A1358, 4");
__asm__(".extern D_L30_001DE964_003A1358, 4");

extern s32 D_L30_001DE948_003A1358;
extern f32 D_L30_001DE94C;
extern s32 D_L30_001DE954_003A1358;
extern s32 D_L30_001DE958_003A1358;
extern f32 D_L30_001DE95C_003A1358;
extern f32 D_L30_001DE960_003A1358;
extern s32 D_L30_001DE964_003A1358;
extern s32 D_L30_001D66B0_003A1358;
extern u8 *D_L30_0021F16C_003A1358 __attribute__((section(".data")));
extern u8 *D_L30_0021F208_003A1358 __attribute__((section(".data")));
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 vec_length_us(void *);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern s32 colour_lerp_us(s32, s32, f32);
extern struct Particle *particle_spawn_fading_sprite(void *, s32, s32, f32, f32, s32);

/* Draws the glow at an offset point of the moby: two particles whose size, opacity and color grow
   as the offset points towards negative y (probably towards the camera). */
void vidcomic_enemy_glow_spawn_us(struct Moby *a0) {
    vu0_v4 dir;
    vu0_v4 p;
    f32 f;
#ifdef VERSION_KR
    f32 part;
#endif
    s32 c;
    struct Particle *r;

    vec_rotate_by_matrix_us(&dir, &D_L30_001DEA40, &a0->matrix[0]);
    vec_add_ba(&p, &dir, &a0->position);
    f = -dir.y / vec_length_us(&dir);
    if (f >= -0.1f) {
        if (f < 0.6f) {
            f = 0.6f;
        }
        c = (u8)(s32)(f * 96.0f);
#ifdef VERSION_KR
        part = (f + 1.0f) * 0.5f;
#endif
        r = particle_spawn_sprite_us(&p, &D_L30_001D66B0_003A1358, 2, D_L30_001DE948_003A1358 | (c << 24), 0, c, c, BY_VERSION((f * (D_L30_001DE94C * 0.5f) + D_L30_001DE94C * 0.5f) * 210000.0f, (f * (D_L30_001DE94C * 0.5f) + D_L30_001DE94C * 0.5f) * 210000.0f, D_L30_001DE94C * part * 210000.0f),
                              BY_VERSION((f * (D_L30_001DE94C * 0.5f) + D_L30_001DE94C * 0.5f) * 210000.0f, (f * (D_L30_001DE94C * 0.5f) + D_L30_001DE94C * 0.5f) * 210000.0f, D_L30_001DE94C * part * 210000.0f),
                              0.0f, 0);
        if (r != 0) {
            r->texture = D_L30_0021F16C_003A1358[0];
        }
    }
    {
        s32 col = colour_lerp_us(D_L30_001DE954_003A1358, D_L30_001DE958_003A1358, f);
        r = particle_spawn_fading_sprite(&p, col, col & 0xFFFFFF,
                              D_L30_001DE95C_003A1358 * (f * 0.35f + 0.35f + 0.3f), D_L30_001DE960_003A1358, D_L30_001DE964_003A1358);
        if (r != 0) {
            r->texture = D_L30_0021F208_003A1358[1];
        }
    }
}
/* localdecomp:end func_L30_003A1358 */
