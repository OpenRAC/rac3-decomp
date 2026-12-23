#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L31_003ABC08.c, which this file was cut from */
extern s32 moby_state_entered(u8 *);
extern s32 moby_play_sound(s32, s32, u8 *);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern s32 timer_tick(u8 *);
extern void particle_emitter_update(u8 *, u8 *);
extern void moby_set_state(u8 *m, s32 a, s32 b);

/* localdecomp:start func_L31_003AC410 */
/* Ps2EeAs only uses $gp for these if it knows their size before the use; `vidcomic_spawner_frame_counter` gets
   no hint: retail reaches it through $gp only in a delay slot. */
__asm__(".extern D_L31_001DEB00, 4");
__asm__(".extern D_L31_001DEB04, 4");
__asm__(".extern D_L31_001DEB14, 4");
__asm__(".extern D_L31_001DEB18, 4");
__asm__(".extern D_L31_001DEB24, 4");
__asm__(".extern D_L31_001DEB28, 1");
extern s32 vidcomic_triggered_emitter_max_life;
extern s32 vidcomic_triggered_emitter_min_life;
extern f32 vidcomic_triggered_emitter_rate;
extern s32 vidcomic_triggered_emitter_texture;
extern s32 vidcomic_triggered_emitter_start_delay;
extern u8 vidcomic_triggered_emitter_ready;
extern s32 vidcomic_spawner_frame_counter;
extern u8 vidcomic_triggered_particle_emitter[] __attribute__((section(".sdata")));
extern u8 hero_position[];
extern void vidcomic_triggered_emitter_particle_update(u8 *, u8 *);
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(u8 *);
extern s32 moby_play_sound(s32, s32, u8 *);
extern void moby_sounds_stop(void *, s32);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern s32 timer_tick(u8 *);
extern void particle_emitter_update(u8 *, u8 *);

/* Update of an emitter moby: it sets up its particle emitter once, waits to be triggered, then
   hides and, after a set delay, keeps the emitter running. */
void vidcomic_triggered_emitter_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);

    switch (moby[0x20]) {
    case 0:
        *(f32 *)(moby + 0x14) = *(f32 *)(hero_position + 4);
        *(f32 *)(moby + 0x48) = 0.5f;
        if (vidcomic_triggered_emitter_ready == 0) {
            vidcomic_triggered_emitter_ready = 1;
            particle_emitter_init(vidcomic_triggered_particle_emitter, vidcomic_triggered_emitter_max_life, vidcomic_triggered_emitter_min_life, vidcomic_triggered_emitter_rate, vidcomic_triggered_emitter_texture, (void *)vidcomic_triggered_emitter_particle_update);
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_is_triggered(moby) != 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            if (vidcomic_spawner_frame_counter >= 11) {
                moby_play_sound(0, 0, moby);
            }
            *(s32 *)(vars + 4) = vidcomic_triggered_emitter_start_delay;
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
        }
        if (timer_tick(vars + 4) == 0 && vidcomic_spawner_frame_counter > vidcomic_triggered_emitter_start_delay) {
            particle_emitter_update(vidcomic_triggered_particle_emitter, moby);
        }
        break;
    }
}
/* localdecomp:end func_L31_003AC410 */

/* localdecomp:start func_L31_003AC578 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003AC578;
typedef struct {
    u8 pad0[3];
    u8 kind;
    s32 color;
    u8 alpha;
    u8 pad9;
    s16 age;
    f32 size;
    V4_003AC578 pos;
} VidcomicTriggeredEmitterParticle;
typedef struct {
    u8 *anchor;
    s32 count;
    s16 life;
    u16 flags;
    u16 padC;
    u16 fade;
    f32 vx;
    f32 vz;
    f32 alpha;
} VidcomicTriggeredEmitterData;
extern f32 vidcomic_triggered_emitter_blend_speed_split;
extern s32 vidcomic_triggered_emitter_color_a;
extern s32 vidcomic_triggered_emitter_color_b;
extern f32 vidcomic_triggered_emitter_spawn_radius;
extern f32 vidcomic_triggered_emitter_roll_rate;
extern f32 vidcomic_triggered_emitter_size_fast;
extern f32 vidcomic_triggered_emitter_size_slow;
extern f32 vidcomic_triggered_emitter_speed_max;
extern f32 vidcomic_triggered_emitter_speed_min;
__asm__(".extern D_L31_001DEAF0, 4");
__asm__(".extern D_L31_001DEAF4, 4");
__asm__(".extern D_L31_001DEAF8, 4");
__asm__(".extern D_L31_001DEAFC, 4");
__asm__(".extern D_L31_001DEB08, 4");
__asm__(".extern D_L31_001DEB0C, 4");
__asm__(".extern D_L31_001DEB10, 4");
__asm__(".extern D_L31_001DEB1C, 4");
__asm__(".extern D_L31_001DEB20, 4");

/* Per-particle update callback of the vid-comic 1 emitter (particle, emitter state): on a particle's first frame
 * places it at the anchor with a random outward velocity and colour; every frame fades its alpha with age/life,
 * moves it and sets its size. */
void vidcomic_triggered_emitter_particle_update(u8 *particle, u8 *emitter) {
    extern void vec_jitter_disc_xz(void *, f32);
    extern s32 rand_color_between(s32, s32);
    extern f32 rand_range(f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern f32 vec_length(void *);
    extern f32 lerp(f32, f32, f32);
    extern f32 progress_ease_in(s32, s32, f32);
    VidcomicTriggeredEmitterParticle *p = (VidcomicTriggeredEmitterParticle *)particle;
    VidcomicTriggeredEmitterData *e = (VidcomicTriggeredEmitterData *)emitter;
    u8 *anchor;
    s32 alpha;
    s32 count;
    V4_003AC578 outward;
    f32 end_size, start_size;

    if (e == 0) return;
    anchor = e->anchor;
    count = e->count;
    if (anchor == 0) return;
    if (count == 0) return;
    if (e->flags & 1) {
        *(u128_t *)&p->pos = *(u128_t *)(anchor + 0x10);
        vec_jitter_disc_xz(&p->pos, vidcomic_triggered_emitter_spawn_radius);
        p->color = rand_color_between(vidcomic_triggered_emitter_color_a, vidcomic_triggered_emitter_color_b);
        e->alpha = (f32)(p->color >> 24);
        __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "=m"(outward) : "m"(p->pos), "m"(*(V4_003AC578 *)(anchor + 0x10)) : "vf1", "vf2");
        vec_set_length(&outward, &outward, rand_range(vidcomic_triggered_emitter_speed_min, vidcomic_triggered_emitter_speed_max));
        e->vx = outward.x;
        e->vz = outward.z;
        if (vec_length(&outward) < vidcomic_triggered_emitter_blend_speed_split * (vidcomic_triggered_emitter_speed_min + vidcomic_triggered_emitter_speed_max)) {
            p->kind = 0x44;
        } else {
            p->kind = 0x48;
        }
        p->size = lerp(vidcomic_triggered_emitter_size_slow, vidcomic_triggered_emitter_size_fast,
                                (vec_length(&outward) - vidcomic_triggered_emitter_speed_min) / (vidcomic_triggered_emitter_speed_max - vidcomic_triggered_emitter_speed_min));
    }
    alpha = (s32)(e->alpha * (f32)p->age / (f32)e->life);
    p->color = (p->color & 0xFFFFFF) | (alpha << 24);
    p->pos.x = p->pos.x + e->vx;
    p->pos.z = p->pos.z + e->vz;
    start_size = (f32)(e->fade & 0xFF);
    end_size = start_size + vidcomic_triggered_emitter_roll_rate * (f32)e->life * (f32)(e->fade >> 8) * 0.00390625f;
    p->alpha = (s32)lerp(start_size, end_size, progress_ease_in(p->age, e->life, 0.0f)) % 256;
}
/* localdecomp:end func_L31_003AC578 */
