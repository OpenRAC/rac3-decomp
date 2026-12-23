#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L30_00341D88.c, which this file was cut from */
extern void moby_set_state(u8 *, s32, s32);
extern s32 vidcomic_bomber_snap_to_ground(u8 *);
extern void vidcomic_bomber_burst(u8 *);

/* localdecomp:start func_L30_00342980 */
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern f32 vidcomic_bomber_ground_probe_margin;
__asm__(".extern D_L30_001DCE2C, 4");
extern u8 vidcomic_coll_hit_height[];

/* Probes for the ground with the moby's collision sphere. When the contact is no higher than the
   probe's center, snaps the moby's z to it and returns 1; otherwise returns 0. */
s32 vidcomic_bomber_snap_to_ground(u8 *moby) {
    u128_t probe = *(u128_t *)(moby + 0x10);
    u8 *pvars = *(u8 **)(moby + 0x68);
    *(f32 *)((u8 *)&probe + 8) += *(f32 *)(pvars + 0x74);
    if (coll_sphere_push(&probe, 2, moby, *(f32 *)(pvars + 0x70) + vidcomic_bomber_ground_probe_margin) != 0) {
        if (*(f32 *)vidcomic_coll_hit_height <= *(f32 *)((u8 *)&probe + 8)) {
            *(f32 *)(moby + 0x18) = *(f32 *)vidcomic_coll_hit_height;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L30_00342980 */

/* localdecomp:start func_L30_00342A08 */
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern f32 rand_range_signed(f32, f32);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern u8 *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern void particle_spawn_glare(void *, void *, s32, f32);
__asm__(".extern D_L30_001DCE44, 4");
extern f32 vidcomic_bomber_burst_smoke_speed;

typedef struct {
    f32 x, y, z, w;
} VidcomicBurstVector;

/* The bomber's landing burst: spawns a ring of 48 smoke particles flying out from the moby in
   the x-y plane and, for about one in nine of them, a glare streak thrown upwards from nearby. */
void vidcomic_bomber_burst(u8 *moby) {
    VidcomicBurstVector ring_velocity __attribute__((aligned(16)));
    VidcomicBurstVector glare_velocity __attribute__((aligned(16)));
    VidcomicBurstVector glare_position __attribute__((aligned(16)));
    s32 i;
    s32 texture;
    u8 *particle;
    f32 angle;

    *(u128_t *)&ring_velocity = 0;
    *(u128_t *)&glare_velocity = 0;
    ring_velocity.w = 1.0f;
    glare_velocity.w = 1.0f;
    for (i = 0; i < 48; i++) {
        angle = (f32)i / 48.0f * 6.2831855f;
        ring_velocity.x = vidcomic_bomber_burst_smoke_speed * 0.020000001f * fast_sin(angle);
        ring_velocity.y = vidcomic_bomber_burst_smoke_speed * 0.020000001f * fast_cos(angle);
        texture = rand_int(0, 2) - 1;
        particle = particle_spawn_smoke(moby + 0x10, 0.1f, 1.0f, 1.0f, rand_range(0.25f, 1.0f) * 210000.0f, texture, &ring_velocity, 0x207F7F7F, 0);
        if (particle != 0) {
            u8 *particle_data = particle + 0x20;
            *(s16 *)(particle + 0xA) = 50;
            *(s32 *)(particle_data + 4) = 2;
            particle_data[0xA] = 0x20;
            particle_data[0xB] = particle[0xA];
        }
        if (rand_below(9) != 0) {
            continue;
        }
        *(u128_t *)&glare_position = *(u128_t *)(moby + 0x10);
        glare_velocity.x = ring_velocity.x * rand_range(1.0f, 3.0f);
        glare_velocity.y = ring_velocity.y * rand_range(1.0f, 3.0f);
        glare_velocity.z = rand_range(1.0f, 4.0f) * 0.020000001f;
        glare_position.x += rand_range_signed(0.0f, 0.4f);
        glare_position.y += rand_range_signed(0.0f, 0.4f);
        particle_spawn_glare(&glare_position, &glare_velocity, (rand_int(20, 30) * 5 + 2) / 6, 0.0f);
    }
}
/* localdecomp:end func_L30_00342A08 */

/* localdecomp:start func_L30_00342C80 */
extern u8 *moby_spawn(s32, s32);
extern void moby_set_state(u8 *, s32, s32);

/* Spawns a moby of class 0x1398 (probably the vid-comic bomber enemy) at pos with the given
   velocity, with its class scale multiplied by scale and value stored in its pvars at +0x7C.
   Returns the moby, or 0 when none is free. */
u8 *vidcomic_bomber_spawn(void *pos, void *velocity, f32 scale, f32 value) {
    u8 *moby = moby_spawn(0x1398, 0x80);
    u8 *pvars;

    if (moby == 0) {
        return 0;
    }
    *(u128_t *)(moby + 0x10) = *(u128_t *)pos;
    moby[0x30] = 0xFF;
    *(u16 *)(moby + 0x32) = 0x40;
    pvars = *(u8 **)(moby + 0x68);
    *(f32 *)(moby + 0x2C) = scale * *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    *(u128_t *)(pvars + 0x60) = *(u128_t *)velocity;
    *(f32 *)(pvars + 0x7C) = value;
    *(s32 *)(pvars + 0x84) = 3;
    moby_set_state(moby, 0, -1);
    return moby;
}
/* localdecomp:end func_L30_00342C80 */
