#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L05_003DC5B8 */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4_3DC5B8;

typedef struct {
    char pad0[0x24];
    float f24;
} DaxxWreckBlowUpClassView;

typedef struct {
    char pad0[0x10];
    V4_3DC5B8 f10;
    u8 f20;
    char pad1[3];
    DaxxWreckBlowUpClassView *f24;
    char pad2[4];
    float f2C;
    char pad3[0x96 - 0x30];
    u16 f96;
} DaxxWreckBlowUpView;

extern u8 triple_beam_aim_offset_from[8];
__asm__(".extern D_L05_001D66B0, 16");
extern void moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_spawn_copy(void *, s32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Blows up a moby: sound, debris pieces chosen by the mask, a copy of class wreck_class if not
   0, an explosion above its origin scaled with the moby, and bolts. The last argument is not
   used. */
void daxx_wreck_blow_up(void *target, s32 piece_mask, s32 wreck_class, f32 unused_height) {
    DaxxWreckBlowUpView *moby = target;
    V4_3DC5B8 center;
    f32 scale;

    moby_play_sound(0, 0, moby);
    func_L01_00451FE0(moby, piece_mask, triple_beam_aim_offset_from, 4.0f, 6.0f, 7.0f, 9.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
    if (wreck_class != 0) {
        moby_spawn_copy(moby, wreck_class);
    }
    scale = moby->f2C / moby->f24->f24;
    center = moby->f10;
    center.z = center.z + scale * 7.5f;
    explosion_spawn(&center, 1, 0xF, 0, 0, 2, 5, 2, scale * 4.0f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 1, 0, 0x1000000, 0, 0x608020, 0x808020, 0x204080, 0x203080, 0, 0, 0x80408020, 0x28001080, 0x808020, 0);
    func_L01_00451E78(moby, 1, 0.0f);
}
/* localdecomp:end func_L05_003DC5B8 */

/* localdecomp:start func_L05_003DC798 */
#include "vu0.h"
typedef struct {
    char pad0[0x10];
    vu0_v4 pos;
    u8 f20;
    char pad21[3];
    void *f24;
    char pad28[4];
    f32 f2C;
    char pad30[0x66];
    u16 f96;
} DaxxWreckMoby;
typedef struct {
    char pad0[0x24];
    f32 f24;
} DaxxWreckMobyClass;

extern s32 rand_below(s32);
extern void rand_direction(void *, f32, f32);
extern void particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);

/* Puts up a cloud of smoke puffs around a point above the moby; their number (100 times the
   scale) and spread grow with its scale. The second argument is not used. */
void daxx_wreck_smoke_burst(DaxxWreckMoby *moby, f32 unused_height) {
    f32 scale = moby->f2C / ((DaxxWreckMobyClass *)moby->f24)->f24;
    s32 extra_life = rand_below(100);
    s32 i;
    vu0_v4 point;
    vu0_v4 center = moby->pos;
    vu0_v4 velocity;
    vu0_v4 offset;
    qzero(&velocity);
    center.z += scale * 7.5f;
    for (i = 0; i < scale * 100.0f; i++) {
        velocity.z = 0.0200000014f;
        rand_direction(&offset, scale * 4.5f, scale * 5.5f);
        vec_add_ab(&point, &center, &offset);
        particle_spawn_smoke_puff(&point, &velocity, 0x80B0B0B0, 0x606060, rand_below(0x85) + 0x53, extra_life + 0x12C, extra_life + 0x190, 0);
    }
}
/* localdecomp:end func_L05_003DC798 */

/* localdecomp:start func_L05_003DC900 */
void daxx_wreck_blow_up(void *q, s32 a, s32 b, f32 c);
void daxx_wreck_smoke_burst(DaxxWreckMoby *p, f32 c);
s32 damage_queue_get(DaxxWreckMoby *p, s32 a, s32 b);
void moby_set_state(DaxxWreckMoby *p, s32 a, s32 b);
void moby_remove(DaxxWreckMoby *p);

/* State machine of a destructible moby: waits for a hit and blows up, adds the smoke cloud on
   the next step and is removed on the one after. State 1 moves on after 30 frames. */
void daxx_wreck_update(DaxxWreckMoby *moby) {
    switch (moby->f20) {
    case 0:
        if (damage_queue_get(moby, -1, 0) != 0) {
            daxx_wreck_blow_up(moby, 0x1FF, 0x1EA7, 7.5f);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 1: {
        s32 frames = moby->f96 + 1;
        moby->f96 = frames;
        if ((u16)frames >= 0x1E) {
            moby_set_state(moby, 2, -1);
        }
        break;
    }
    case 2:
        daxx_wreck_smoke_burst(moby, 7.5f);
        moby_set_state(moby, 3, -1);
        break;
    case 3:
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L05_003DC900 */

/* localdecomp:start func_L05_003DC9E8 */
extern s32 daxx_wreck_smoke_total_duration;
__asm__(".extern D_L05_001DF1C0, 4");
extern s32 daxx_wreck_smoke_point_durations;
__asm__(".extern D_L05_001DF190, 4");
extern f32 daxx_wreck_smoke_point_offsets;
extern void moby_set_state(DaxxWreckMoby *p, s32 a, s32 b);
extern void vec_set_length(void *, void *, f32);
extern void vec_jitter(void *, f32);

/* In state 0, smokes from three points on the moby, each for its own time, then moves to state
   1. Times are in sixtieths of a second, converted to 50 Hz frames. */
void daxx_wreck_point_smoke_update(DaxxWreckMoby *moby) {
    f32 scale;
    s32 i;
    s32 extra_life;
    f32 *offset;
    vu0_v4 velocity;
    vu0_v4 point;
    vu0_v4 offset_vector;

    if (moby->f20 != 0) {
        return;
    }
    (*(u16 *)((u8 *)moby + 0x96))++;
    if ((daxx_wreck_smoke_total_duration * 5 + 2) / 6 < moby->f96) {
        moby_set_state(moby, 1, -1);
        return;
    }
    scale = moby->f2C / ((DaxxWreckMobyClass *)moby->f24)->f24;
    for (i = 0; i < 3; i++) {
        if (moby->f96 < ((&daxx_wreck_smoke_point_durations)[i] * 5 + 2) / 6) {
            extra_life = rand_below(30);
            offset = &(&daxx_wreck_smoke_point_offsets)[i * 4];
            point = moby->pos;
            vec_set_length(&offset_vector, (u8 *)moby + 0xC0, scale * offset[0]);
            vec_add_ba(&point, &point, &offset_vector);
            vec_set_length(&offset_vector, (u8 *)moby + 0xD0, scale * offset[1]);
            vec_add_ab(&point, &point, &offset_vector);
            point.z += scale * offset[2];
            qzero(&velocity);
            vec_set_length(&velocity, (u8 *)moby + 0xC0, -0.0200000014f);
            vec_jitter(&velocity, 0.0200000014f);
            velocity.z += 0.0600000024f;
            particle_spawn_smoke_puff(&point, &velocity, 0x80808080, 0x202020, 0x2A, extra_life + 0x1E, extra_life + 0x64, 1);
        }
    }
}
/* localdecomp:end func_L05_003DC9E8 */
