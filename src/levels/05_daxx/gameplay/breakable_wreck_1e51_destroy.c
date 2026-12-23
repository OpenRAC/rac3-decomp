#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L05_003DB7A0 */
#include "vu0.h"
typedef int q_3DB7A0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3DB7A0;

extern u8 triple_beam_aim_offset_from[8];
__asm__(".extern D_L05_001D66B0, 16");
extern f32 breakable_wreck_1e51_effect_height;
__asm__(".extern D_L05_001DF158, 4");
extern void func_L01_00451FE0(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);

/* Destroys a breakable object: sound, debris, a moby of class 0x1E51 in its place, falling
   particles, an explosion and bolts, then removes the original. */
void breakable_wreck_1e51_destroy(u8 *moby) {
    V4_3DB7A0 point;
    V4_3DB7A0 velocity;
    q_3DB7A0 zero;
    u8 *wreck;

    func_L01_00451FE0(moby, 0x1FF, triple_beam_aim_offset_from, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    wreck = moby_spawn_at_moby(moby, 0x1E51, 0);
    *(s32 *)(moby + 0x98) = 0;
    moby[0x31] = 0;
    *(u16 *)(moby + 0x34) |= 1;
    if (wreck != 0) {
        *(s32 *)(wreck + 0x98) = *(s32 *)(*(u8 **)(wreck + 0x24) + 0x10);
    }
    zero = 0;
    *(q_3DB7A0 *)&velocity = zero;
    velocity.z = breakable_wreck_1e51_effect_height;
    point = velocity;
    *(q_3DB7A0 *)&velocity = zero;
    velocity.z = -0.140000015f;
    moby_particle_spray(moby, &point, 0.100000001f, &velocity, 0x50, 3, 0, 0.180000007f, 2.5f, 20.0f, 1.0f);
    vec_add_ba(&point, &point, moby + 0x10);
    explosion_spawn(&point, 0, 0, 0, 0, 2, 5, 0, 1.0f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x7FD68F, 0xFF8400, 0, 0, 0, 0, 0x7F60A0FF, 0x280000FF, 0, 0);
    func_L01_00451E78(moby, 1, 0.0f);
    moby_remove(moby);
}
/* localdecomp:end func_L05_003DB7A0 */

/* localdecomp:start func_L05_003DB9B8 */
s32 damage_queue_get(s32, s32, s32);
void breakable_wreck_1e51_destroy(u8 *o);

/* Update of that breakable object: destroys it when a hit is queued on it. */
void breakable_wreck_1e51_update(s32 moby) {
    if (damage_queue_get(moby, -1, 0) != 0) {
        breakable_wreck_1e51_destroy((u8 *)moby);
    }
}
/* localdecomp:end func_L05_003DB9B8 */

/* localdecomp:start func_L05_003DB9F8 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3DB9F8;

typedef struct SideJetEmitterMoby {
    u8 pad0[0x68];
    s32 *f68;
} SideJetEmitterMoby;

extern f32 D_001DF15C_sda;
__asm__(".extern D_001DF15C_sda, 4");

extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 rand_int(s32, s32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);

/* Sprays particles to both sides of the moby along its own axes, then stores a random wait of 90
   to 180 sixtieths of a second (in 50 Hz frames) in the first pvars word. */
void side_jet_emitter_spray(SideJetEmitterMoby *moby) {
    V4_3DB9F8 point;
    V4_3DB9F8 velocity;
    u128_t zero;
    s32 *timer;
    s32 value;
    u8 *axes;

    timer = moby->f68;
    axes = (u8 *)moby + 0xC0;
    zero = 0;
    *(u128_t *)&velocity = zero;
    velocity.z = D_001DF15C_sda;
    point = velocity;
    *(u128_t *)&velocity = zero;
    velocity.x = 0.040000003f;
    velocity.z = -0.040000003f;
    vec_rotate_by_matrix(&velocity, &velocity, axes);
    value = rand_int(3, 6);
    moby_particle_spray(moby, &point, 0.0f, &velocity, value, 0, 0, 0.040000003f, 1.5f, 15.0f, 1.0f);
    velocity.x = -0.040000003f;
    velocity.z = -0.048000004f;
    vec_rotate_by_matrix(&velocity, &velocity, axes);
    value = rand_int(3, 6);
    moby_particle_spray(moby, &point, 0.0f, &velocity, value, 1, 0, 0.040000003f, 1.5f, 15.0f, 1.0f);
    value = rand_int(0x5A, 0xB4);
    *timer = (value * 5 + 2) / 6;
}
/* localdecomp:end func_L05_003DB9F8 */
