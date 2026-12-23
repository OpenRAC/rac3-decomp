#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/ring_shot_emit_sparkle.h"
#include "vu0.h"

/* localdecomp:start func_L03_003B8F10 */
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, s32 delay, f32 unk);
extern u8 zero_vector[8];

/* Spawns one sparkle particle at the moby, of random size and spin direction. */
void ring_shot_emit_sparkle(u8 *moby) {
    f32 size = rand_range(1.0f, 2.0f);
    s32 spin = rand_below(2);
    if (spin == 0) {
        spin--;
    }
    particle_spawn_sparkle(moby + 0x10, 0x11, size * 0.3f, size, 0x88202080, 0, spin, zero_vector, 0, 0.0f);
}
/* localdecomp:end func_L03_003B8F10 */

/* localdecomp:start func_L03_003B8FA0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003B8FA0;
extern void vec_random_direction_length(f32 *, f32, f32);

/* Spawns a burst of n pairs of sparkle particles in two colors, flying out from a point in
   random directions and spinning opposite ways. */
void ring_shot_burst(V4_003B8FA0 *center, s32 count, s32 color_a, s32 color_b) {
    V4_003B8FA0 pos;
    V4_003B8FA0 vel;
    f32 size;
    s32 spin;
    u8 *p;
    u8 *origin_ptr = (u8 *)&pos;
    s32 i;

    pos = *center;
    for (i = 0; i < count; i++) {
        size = rand_range(1.0f, 2.0f);
        spin = rand_below(2);
        if (spin == 0) {
            spin--;
        }
        vec_random_direction_length((f32 *)&vel, 0.05f, 0.25f);
        p = particle_spawn_sparkle(origin_ptr, 0x11, size * 0.1f, size, color_a, 0, spin, &vel, 0, 0.0028800003f);
        if (p != 0) {
            p[9] = 0x74;
        }
        p = particle_spawn_sparkle(origin_ptr, 0x11, size * 0.07f, size * 0.7f, color_b, 1, -spin, &vel, 0, 0.0028800003f);
        if (p != 0) {
            p[9] = 0x74;
        }
    }
}
/* localdecomp:end func_L03_003B8FA0 */

/* localdecomp:start func_L03_003B9130 */
extern void vec_random_direction_length(f32 *, f32, f32);
extern void vec_scale(void *, void *, f32);
__asm__(".extern D_L03_001DEA8C, 4");
__asm__(".extern D_L03_001DEA90, 4");
__asm__(".extern D_L03_001DEA94, 4");
__asm__(".extern D_L03_001DEA98, 4");
extern f32 ring_shot_trail_speed_min;
extern f32 ring_shot_trail_speed_max;
extern u8 D_L03_001DEA94;
extern f32 ring_shot_trail_particle_size;

typedef struct {
    u8 *m;
    s32 w4;
    s16 h8;
    u16 hA;
    s32 pad0C;
    f32 v10[3];
} RingShotParticleSourceUs;

/* Particle update for a shot's trail: gives a new particle a random velocity, then places it
   that velocity times its age from the shot and fades it. */
void ring_shot_particle_update(u8 *particle, RingShotParticleSourceUs *source) {
    u8 *moby;
    vu0_v4 offset;
    s32 i;
    f32 age;
    f32 c;
    s32 w;
    if (source == 0) {
        return;
    }
    moby = source->m;
    w = source->w4;
    if (moby == 0 || w == 0) {
        return;
    }
    if ((u8)(moby[0x20] + 2) < 2) {
        *(s16 *)(particle + 0xA) = 0;
        return;
    }
    if (source->hA & 1) {
        particle[2] = D_L03_001DEA94;
        *(vu0_q *)(particle + 0x10) = *(vu0_q *)(moby + 0x10);
        vec_random_direction_length(&offset.x, ring_shot_trail_speed_min * 0.020000001f, ring_shot_trail_speed_max * 0.020000001f);
        c = ring_shot_trail_particle_size * 210000.0f;
        source->v10[0] = offset.x;
        source->v10[1] = offset.y;
        source->v10[2] = offset.z;
        *(u32 *)(particle + 4) = 0x88202080;
        *(f32 *)(particle + 0xC) = c;
    }
    *(u32 *)(particle + 4) = (*(u32 *)(particle + 4) & 0xFFFFFF) | ((s32)((f32)*(s16 *)(particle + 0xA) * 128.0f / (f32)source->h8) << 24);
    for (i = 0; i < 3; i++) {
        (&offset.x)[i] = source->v10[i];
    }
    age = (f32)(source->h8 - *(s16 *)(particle + 0xA));
    if (age < 1.0f) {
        age = 1.0f;
    }
    vec_scale(&offset, &offset, age);
    vec_add_ab(particle + 0x10, moby + 0x10, &offset);
}
/* localdecomp:end func_L03_003B9130 */

/* localdecomp:start func_L03_003B92E8 */
#include "vu0.h"

extern void moby_point_position(u8 *, s32, u8 *);

typedef struct {
    vu0_q v0;
    void *p10;
    s32 i14;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 i20;
} __attribute__((aligned(16))) Coll_3B92E8;

typedef struct {
    u8 pad0[0x18];
    u8 *f18;
} RingGrabberCollResult;

extern s32 moby_play_sound(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern s32 class_sound_play(s32, s32, void *, s32);
extern void sound_stop(s32);
extern void moby_remove(void *);
extern void draw_callback2_add(void *, void *);
extern void ring_grabber_draw_003B92E8(u8 *a0);
extern u8 sound_slots_base[];
extern RingGrabberCollResult container_coll_line_result;
extern s32 game_mode_current;
__asm__(".extern D_L03_001D6694_003B92E8, 16");

static __inline__ void stop_3B92E8(u8 *m, u8 *s) {
    s32 id = *(s32 *)(s + 0x38);
    if (id != -1) {
        u8 *c = sound_slots_base + id * 0x80;
        if (*(u8 **)(c + 0xDC) == *(u8 **)(m + 0xB8) && c[0xD0] != 0) {
            sound_stop(id);
        }
    }
    *(s32 *)(s + 0x38) = -1;
    moby_remove(m);
}

/* Update of the grabber (class 0x1C19): extends down its lane until it hits a projectile or
   reaches the end, latching onto a pickup, then pulls back; on return the pickup counts as
   collected. */
void ring_grabber_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *c;
    u8 *owner;
    u8 *target;
    s32 slot;
    vu0_v4 path;
    vu0_v4 previous_pos;
    Coll_3B92E8 coll;

    if (moby[0x20] == 0) {
        slot = *(s32 *)(vars + 0x38);
        if (slot == -1 || *(u8 **)((c = sound_slots_base + slot * 0x80) + 0xDC) != *(u8 **)(moby + 0xB8) || c[0xD0] == 0) {
            *(s32 *)(vars + 0x38) = moby_play_sound(6, 4, *(u8 **)(moby + 0xB8));
        }
        moby_point_position(*(u8 **)(vars + 0x30), *(s32 *)(vars + 0x34), vars + 0x10);
        moby_point_position(*(u8 **)(vars + 0x30), *(s32 *)(vars + 0x34) - 0x20, vars);
        if (*(s32 *)(vars + 0x28) == 0) {
            *(f32 *)(vars + 0x2C) += *(f32 *)(vars + 0x20);
        } else {
            *(f32 *)(vars + 0x2C) -= *(f32 *)(vars + 0x20);
        }
        *(vu0_q *)&previous_pos = *(vu0_q *)(moby + 0x10);
        vec_sub_ba(&path, vars, vars + 0x10);
        vec_set_length(&path, &path, *(f32 *)(vars + 0x2C));
        vec_add_ab(moby + 0x10, vars + 0x10, &path);
        damage_info_fill_unpushed(&coll, moby, 1, 1.0f);
        coll.h1A = *(u16 *)(moby + 0xAA);
        if (*(s32 *)(vars + 0x28) == 0) {
            if (coll_line(&previous_pos, moby + 0x10, 0, moby, &coll) != 0 ||
                coll_sphere_push(moby + 0x10, 0, moby, 0.3f) != 0) {
                if (container_coll_line_result.f18 != 0 && (*(s16 *)(container_coll_line_result.f18 + 0xAA) == 0x1C04 ||
                                                 *(s16 *)(container_coll_line_result.f18 + 0xAA) == 0x1C06)) {
                    *(s32 *)(vars + 0x28) = 1;
                    target = container_coll_line_result.f18;
                    if (*(s16 *)(target + 0xAA) == 0x1C04 && *(s32 *)(*(u8 **)(target + 0x68) + 0x24) == 1) {
                        *(u8 **)(vars + 0x24) = target;
                        target[0x20] = 1;
                        *(s32 *)(*(u8 **)(vars + 0x24) + 0x98) = 0;
                    }
                    return;
                }
            }
        }
        if ((*(s32 *)(vars + 0x28) == 0 && vec_distance_xy(moby + 0x10, vars) <= *(f32 *)(vars + 0x20) * 0.88f) ||
            (*(s32 *)(vars + 0x28) == 1 && vec_distance_xy(moby + 0x10, vars + 0x10) <= *(f32 *)(vars + 0x20) * 0.88f)) {
            target = *(u8 **)(vars + 0x24);
            if (target != 0) {
                target[0x20] = 2;
                owner = *(u8 **)(moby + 0xB8);
                if (owner != 0 && *(s16 *)(owner + 0xAA) == 0x1AE0) {
                    class_sound_play(7, 0, owner, 0x1AE0);
                }
            }
            stop_3B92E8(moby, vars);
            return;
        }
        draw_callback2_add(ring_grabber_draw_003B92E8, moby);
        if (*(u8 **)(vars + 0x24) != 0) {
            *(vu0_q *)(*(u8 **)(vars + 0x24) + 0x10) = *(vu0_q *)(moby + 0x10);
        }
    } else if (moby[0x20] == 1) {
        if (game_mode_current != 7) {
            stop_3B92E8(moby, vars);
        }
    }
}
/* localdecomp:end func_L03_003B92E8 */

/* localdecomp:start func_L03_003B9688 */
typedef int u128_3B9760 __attribute__((mode(TI)));
extern u8 *moby_spawn(s32, s32);
extern void moby_point_position(u8 *, s32, u8 *);

/* Fires the grabber (class 0x1C19) down the lane at the given joint and speed. */
u8 *ring_grabber_spawn(u8 *owner, s32 joint, f32 speed) {
    u8 *grabber = moby_spawn(0x1C19, 0x80);
    if (grabber != 0) {
        u8 *vars = *(u8 **)(grabber + 0x68);
        u8 *owner_vars;
        grabber[0x30] = 0xFF;
        *(s16 *)(grabber + 0x32) = 0x40;
        grabber[0x31] = 1;
        *(u8 **)(grabber + 0xB8) = owner;
        *(f32 *)(vars + 0x20) = speed * 0.020000001f;
        *(s32 *)(vars + 0x28) = 0;
        *(s32 *)(vars + 0x2C) = 0;
        *(s32 *)(vars + 0x34) = joint;
        owner_vars = *(u8 **)(owner + 0x68);
        moby_point_position(*(u8 **)owner_vars, joint, vars + 0x10);
        moby_point_position(*(u8 **)owner_vars, joint - 0x20, vars);
        *(s32 *)(vars + 0x30) = *(s32 *)owner_vars;
        *(u128_3B9760 *)(grabber + 0x10) = *(u128_3B9760 *)(vars + 0x10);
    }
    return grabber;
}
/* localdecomp:end func_L03_003B9688 */

/* localdecomp:start func_L03_003B9760 */
extern void fx_billboard(u8 *, s32, u32, s32, f32, f32, f32);
__asm__(".extern D_L03_001DEAA0, 4");
__asm__(".extern D_L03_001DEAA4, 4");
extern s32 ring_grabber_node_texture;
extern s32 ring_grabber_core_texture;

/* Draws two billboards at a point: a larger one in the given color and a smaller green one. */
void ring_grabber_draw_node(u8 *position, u32 color) {
    u128_3B9760 v = *(u128_3B9760 *)position;
    fx_billboard((u8 *)&v, ring_grabber_node_texture, color, 1, 0.75f, 0.0f, 0.0f);
    fx_billboard((u8 *)&v, ring_grabber_core_texture, 0x8020F020, 1, 0.5f, 0.08f, 0.0f);
}
/* localdecomp:end func_L03_003B9760 */

/* localdecomp:start func_L03_003B97E0 */
extern void ring_grabber_draw_node(u8 *a0, u32 a1);
extern void fx_beam(u128_3B9760 *a, u128_3B9760 *b, s32 c, s32 d, u32 c0, u32 c1, u32 c2, u32 c3, f32 f0, f32 f1, f32 f2);
__asm__(".extern D_L03_001DEAA8, 4");
extern u32 ring_grabber_beam_colour;

/* Draw callback of the grabber: draws its two ends (the tip only while extending) and the beam
   between them. */
void ring_grabber_draw(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u128_3B9760 start;
    u128_3B9760 end;
    if (*(s32 *)(vars + 0x28) == 0) {
        start = *(u128_3B9760 *)(moby + 0x10);
        ring_grabber_draw_node((u8 *)&start, 0x80288020);
    }
    start = *(u128_3B9760 *)(vars + 0x10);
    ring_grabber_draw_node((u8 *)&start, 0x80288020);
    start = *(u128_3B9760 *)(vars + 0x10);
    end = *(u128_3B9760 *)(moby + 0x10);
    fx_beam(&start, &end, 0x1C, 1, ring_grabber_beam_colour, ring_grabber_beam_colour, ring_grabber_beam_colour, ring_grabber_beam_colour, 0.4f, 1.0f, 0.0f);
}
/* localdecomp:end func_L03_003B97E0 */

/* localdecomp:start func_L03_003B9898 */
extern s32 level_frame_count;
extern s32 PulseColor(s32, s32, f32);

/* Update of a cover segment (class 0x1C3E): copies the parent's +0x38 value and pulses its glow
   color. */
void ring_cover_segment_update(u8 *moby) {
    u8 *parent = *(u8 **)(moby + 0xB8);
    s32 n;
    f32 phase;
    if (parent != 0) {
        *(long *)(moby + 0x38) = *(long *)(parent + 0x38);
    }
    n = 100;
    phase = (f32)(level_frame_count % n) * 6.2831855f / (f32)n - 3.1415927f;
    *(u16 *)(moby + 0x34) &= 0xFF7F;
    *(s32 *)(moby + 0x78) = PulseColor(0x55200000, 0x55100000, phase);
}
/* localdecomp:end func_L03_003B9898 */

/* localdecomp:start func_L03_003B9938 */
typedef int u128_t __attribute__((mode(TI)));

extern u8 *moby_spawn(s32 a, s32 b);

/* Spawns a cover segment (class 0x1C3E) with the parent's position and rotation and returns it. */
u8 *ring_cover_segment_spawn(u8 *parent) {
    u8 *segment = moby_spawn(7230, 128);
    if (segment != 0) {
        *(u8 *)(segment + 48) = 255;
        *(u16 *)(segment + 52) &= ~0x80;
        *(s16 *)(segment + 50) = 64;
        *(u8 *)(segment + 49) = 1;
        *(u8 **)(segment + 184) = parent;
        *(u128_t *)(segment + 16) = *(u128_t *)(parent + 16);
        *(u128_t *)(segment + 240) = *(u128_t *)(parent + 240);
    }
    return segment;
}
/* localdecomp:end func_L03_003B9938 */
