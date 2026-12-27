#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_33.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* NTSC-U version of `vidcomic_glob_spawn`: level data 0x40/0x80 higher, rate -1/180 for -0.008. */
/* localdecomp:start func_L33_0034F2C8 */
extern u8 *moby_spawn_us(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern void refresh_moby_spatial_bounds_from_basis_us(void *);
extern f32 rand_range_us(f32, f32);
extern f32 angle_wrap_us(f32);
extern void moby_set_state(void *, s32, s32);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern s32 moby_play_sound_us(s32, s32, void *);
void vidcomic_glob_set_split(u8 *, f32, f32, s32, s32, s32, f32, f32, f32);
extern void vidcomic_debris_particle_update(u8 *, u8 *);
void vidcomic_glob_trail_particle_update(u8 *, u8 *);


typedef struct {
    u8 obj[0x10];
    s32 val;
} GlobEmitter;

extern GlobEmitter vidcomic_glob_burst_emitter_us __attribute__((section(".sdata")));
extern GlobEmitter vidcomic_glob_trail_emitter_us __attribute__((section(".sdata")));
extern s32 vidcomic_glob_emitters_ready_us;
__asm__(".extern D_L33_001DD810, 4");
extern s32 D_L33_001DD814_0034F2C8;
__asm__(".extern D_L33_001DD814_0034F2C8, 4");
extern f32 D_L33_001DD81C_0034F2C8;
__asm__(".extern D_L33_001DD81C_0034F2C8, 4");
extern f32 D_L33_001DD820_0034F2C8;
__asm__(".extern D_L33_001DD820_0034F2C8, 4");
extern s32 D_L33_001DD838_0034F2C8;
__asm__(".extern D_L33_001DD838_0034F2C8, 4");
extern s32 vidcomic_glob_burst_min_life_us;
__asm__(".extern D_L33_001DD83C, 4");
extern f32 D_L33_001DD84C_0034F2C8;
__asm__(".extern D_L33_001DD84C_0034F2C8, 4");
extern s32 D_L33_001DD850_0034F2C8;
__asm__(".extern D_L33_001DD850_0034F2C8, 4");
extern s32 vidcomic_glob_trail_blend_us;
__asm__(".extern D_L33_001DD864, 4");
extern s32 vidcomic_glob_trail_max_life_us;
__asm__(".extern D_L33_001DD868, 4");
extern s32 vidcomic_glob_trail_min_life_us;
__asm__(".extern D_L33_001DD86C, 4");
extern f32 vidcomic_glob_trail_rate_us;
__asm__(".extern D_L33_001DD87C, 4");
extern s32 vidcomic_glob_trail_texture_us;
__asm__(".extern D_L33_001DD880, 4");

typedef struct {
    vu0_v4 src;
    u8 pad10[4];
    f32 gravity;
    s32 unk_18;
    void *owner;
    f32 radius;
    s32 sound_handle;
    f32 spin;
    u8 pad2C[0x10];
    s32 split_class;
} GlobVars;


/*
 * Spawns a glob (class 0x174B) at pos with the given velocity, owner, opacity, gravity, radius,
 * size and spin; returns it or 0. A bouncy glob starts in state 2 with preset splitting, otherwise
 * state 1, with a sound when asked. Caller aliases distinguish NTSC-U objects from other callers'
 * same-name data.
 */
void *vidcomic_glob_spawn_us(void *pos, void *src, void *owner, s32 flag, s32 snd, f32 alpha, f32 f1, f32 f2, f32 scale, f32 f3) {
    struct Moby *m;
    GlobVars *v;

    m = (struct Moby *)moby_spawn_us(0x174B, 0x80);
    if (m == 0) {
        return 0;
    }
    moby_follow_parent((u8 *)m, 0);
    m->position = *(vu0_v4 *)pos;
    refresh_moby_spatial_bounds_from_basis_us(m);
    m->mode_flags &= ~5;
    m->rotation.x = angle_wrap_us(rand_range_us(-D_L33_001DD81C_0034F2C8, D_L33_001DD81C_0034F2C8));
    m->rotation.y = angle_wrap_us(rand_range_us(0.0f, 6.2831855f));
    m->rotation.z = angle_wrap_us(rand_range_us(-D_L33_001DD820_0034F2C8, D_L33_001DD820_0034F2C8));
    m->scale = scale * ((struct MobyClass *)*(u8 **)&m->pclass)->scale;
    m->opacity = (s32)(alpha * 128.0f);
    if (m->opacity < 0x7F) {
        m->mode_flags |= 8;
    }
    v = *(GlobVars **)&m->pvar;
    *(vu0_q *)v = *(vu0_q *)src;
    v->gravity = f1;
    v->unk_18 = D_L33_001DD814_0034F2C8;
    v->owner = owner;
    v->radius = f2;
    v->sound_handle = -1;
    v->spin = f3;
    v->split_class = -1;
    m->collision = 0;
    moby_set_state(m, 1, -1);
    if (vidcomic_glob_emitters_ready_us == 0) {
        particle_emitter_init(vidcomic_glob_burst_emitter_us.obj, D_L33_001DD838_0034F2C8, vidcomic_glob_burst_min_life_us, D_L33_001DD84C_0034F2C8, D_L33_001DD850_0034F2C8, vidcomic_debris_particle_update);
        particle_emitter_init(vidcomic_glob_trail_emitter_us.obj, vidcomic_glob_trail_max_life_us, vidcomic_glob_trail_min_life_us, vidcomic_glob_trail_rate_us, vidcomic_glob_trail_texture_us, vidcomic_glob_trail_particle_update);
        vidcomic_glob_emitters_ready_us = 1;
        vidcomic_glob_trail_emitter_us.val = vidcomic_glob_trail_blend_us;
    }
    if (flag) {
        vidcomic_glob_set_split((u8 *)m, 0.5f, -0.00555555569f, 3, 5, 0x174B, 0.4f, 0.3f, 0.7f);
        moby_set_state(m, 2, -1);
    } else {
        if (snd) {
            moby_play_sound_us(0, 0, m);
        }
        moby_set_state(m, 1, -1);
    }
    return m;
}
/* localdecomp:end func_L33_0034F2C8 */
