#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/ring_shot_emit_sparkle.h"
#include "pvars/shared_ui.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_ui_records.h"
#include "structs/sound.h"
#include "vu0.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/weapons_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L03_003B8F10 */
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern struct Particle *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, s32 delay, f32 unk);
extern u8 zero_vector[8];

/* Spawns one sparkle particle at the moby, of random size and spin direction. */
void ring_shot_emit_sparkle(struct Moby *moby) {
    f32 size = rand_range(1.0f, 2.0f);
    s32 spin = rand_below(2);
    if (spin == 0) {
        spin--;
    }
    particle_spawn_sparkle(&moby->position, 0x11, size * 0.3f, size, 0x88202080, 0, spin, zero_vector, 0, 0.0f);
}
/* localdecomp:end func_L03_003B8F10 */

/* localdecomp:start func_L03_003B8FA0 */
extern void vec_random_direction_length(f32 *, f32, f32);

/* Spawns a burst of n pairs of sparkle particles in two colors, flying out from a point in
   random directions and spinning opposite ways. */
void ring_shot_burst(vu0_v4 *center, s32 count, s32 color_a, s32 color_b) {
    vu0_v4 pos;
    vu0_v4 vel;
    f32 size;
    s32 spin;
    struct Particle *p;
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
            p->draw_range = 0x74;
        }
        p = particle_spawn_sparkle(origin_ptr, 0x11, size * 0.07f, size * 0.7f, color_b, 1, -spin, &vel, 0, 0.0028800003f);
        if (p != 0) {
            p->draw_range = 0x74;
        }
    }
}
/* localdecomp:end func_L03_003B8FA0 */

/* localdecomp:start func_L03_003B9130 */
extern void vec_scale(void *, void *, f32);
__asm__(".extern D_L03_001DEA8C, 4");
__asm__(".extern D_L03_001DEA90, 4");
__asm__(".extern D_L03_001DEA94, 4");
__asm__(".extern D_L03_001DEA98, 4");
extern f32 ring_shot_trail_speed_min;
extern f32 ring_shot_trail_speed_max;
extern u8 D_L03_001DEA94;
extern f32 ring_shot_trail_particle_size;


/* Particle update for a shot's trail: gives a new particle a random velocity, then places it
   that velocity times its age from the shot and fades it. */
void ring_shot_particle_update(struct RingShotParticleRecord *particle, RingShotParticleSourceUs *source) {
    struct Moby *moby;
    vu0_v4 offset;
    s32 i;
    f32 age;
    f32 c;
    s32 w;
    if (source == 0) {
        return;
    }
    moby = source->moby;
    w = source->unk_04;
    if (moby == 0 || w == 0) {
        return;
    }
    if ((u8)(moby->state + 2) < 2) {
        particle->unk_0A = 0;
        return;
    }
    if (source->unk_0A & 1) {
        particle->unk_02 = D_L03_001DEA94;
        *(vu0_q *)&particle->unk_10 = *(vu0_q *)&moby->position;
        vec_random_direction_length(&offset.x, ring_shot_trail_speed_min * 0.020000001f, ring_shot_trail_speed_max * 0.020000001f);
        c = ring_shot_trail_particle_size * 210000.0f;
        source->unk_10[0] = offset.x;
        source->unk_10[1] = offset.y;
        source->unk_10[2] = offset.z;
        particle->unk_04 = 0x88202080;
        particle->unk_0C = c;
    }
    particle->unk_04 = (particle->unk_04 & 0xFFFFFF) | ((s32)((f32)particle->unk_0A * 128.0f / (f32)source->unk_08) << 24);
    for (i = 0; i < 3; i++) {
        (&offset.x)[i] = source->unk_10[i];
    }
    age = (f32)(source->unk_08 - particle->unk_0A);
    if (age < 1.0f) {
        age = 1.0f;
    }
    vec_scale(&offset, &offset, age);
    vec_add_ab(&particle->unk_10, &moby->position, &offset);
}
/* localdecomp:end func_L03_003B9130 */

/* localdecomp:start func_L03_003B92E8 */
#include "vu0.h"

extern void moby_point_position(u8 *, s32, void *);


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
extern struct ContainerCollLineResult container_coll_line_result;
extern s32 game_mode_current;

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ s32 unk_24;
} RingGrabberUpdateVars;

__asm__(".extern D_L03_001D6694_003B92E8, 16");

static __inline__ void stop_3B92E8(struct Moby *m, struct RingGrabberVars *s) {
    s32 id = s->unk_38;
    if (id != -1) {
        struct SoundSlot *c = sound_slots_base + id * 0x80;
        if (c->owner == (u8 *)m->parent && c->state != 0) {
            sound_stop(id);
        }
    }
    s->unk_38 = -1;
    moby_remove(m);
}

/* Update of the grabber (class 0x1C19): extends down its lane until it hits a projectile or
   reaches the end, latching onto a pickup, then pulls back; on return the pickup counts as
   collected. */
void ring_grabber_update(struct Moby *moby) {
    struct RingGrabberVars *vars = moby->pvar;
    u8 *c;
    struct Moby *owner;
    struct Moby *target;
    s32 slot;
    vu0_v4 path;
    vu0_v4 previous_pos;
    Coll coll;

    if (moby->state == 0) {
        slot = vars->unk_38;
        if (slot == -1 || ((struct SoundSlot *)(c = sound_slots_base + slot * 0x80))->owner != (u8 *)moby->parent || c[0xD0] == 0) {
            vars->unk_38 = moby_play_sound(6, 4, (u8 *)moby->parent);
        }
        moby_point_position(vars->moby, vars->joint, &vars->unk_10);
        moby_point_position(vars->moby, vars->joint - 0x20, vars);
        if (vars->unk_28 == 0) {
            vars->unk_2C += vars->unk_20;
        } else {
            vars->unk_2C -= vars->unk_20;
        }
        *(vu0_q *)&previous_pos = *(vu0_q *)&moby->position;
        vec_sub_ba(&path, vars, &vars->unk_10);
        vec_set_length(&path, &path, vars->unk_2C);
        vec_add_ab(&moby->position, &vars->unk_10, &path);
        damage_info_fill_unpushed(&coll, moby, 1, 1.0f);
        coll.oclass = (u16)moby->oclass;
        if (vars->unk_28 == 0) {
            if (coll_line(&previous_pos, &moby->position, 0, moby, &coll) != 0 ||
                coll_sphere_push(&moby->position, 0, moby, 0.3f) != 0) {
                if (container_coll_line_result.hit != 0 && (((struct Moby *)container_coll_line_result.hit)->oclass == 0x1C04 ||
                                                 ((struct Moby *)container_coll_line_result.hit)->oclass == 0x1C06)) {
                    vars->unk_28 = 1;
                    target = container_coll_line_result.hit;
                    if (target->oclass == 0x1C04 && ((RingGrabberUpdateVars *)target->pvar)->unk_24 == 1) {
                        vars->target = target;
                        target->state = 1;
                        vars->target->collision = 0;
                    }
                    return;
                }
            }
        }
        if ((vars->unk_28 == 0 && vec_distance_xy(&moby->position, vars) <= vars->unk_20 * 0.88f) ||
            (vars->unk_28 == 1 && vec_distance_xy(&moby->position, &vars->unk_10) <= vars->unk_20 * 0.88f)) {
            target = (u8 *)&vars->target->bsphere;
            if (target != 0) {
                target->state = 2;
                owner = (struct Moby *)moby->parent;
                if (owner != 0 && owner->oclass == 0x1AE0) {
                    class_sound_play(7, 0, owner, 0x1AE0);
                }
            }
            stop_3B92E8(moby, vars);
            return;
        }
        draw_callback2_add(ring_grabber_draw_003B92E8, moby);
        if ((u8 *)&vars->target->bsphere != 0) {
            *(vu0_q *)&vars->target->position = *(vu0_q *)&moby->position;
        }
    } else if (moby->state == 1) {
        if (game_mode_current != 7) {
            stop_3B92E8(moby, vars);
        }
    }
}
/* localdecomp:end func_L03_003B92E8 */

/* localdecomp:start func_L03_003B9688 */
extern struct Moby *moby_spawn(s32, s32);

/* Fires the grabber (class 0x1C19) down the lane at the given joint and speed. */
struct Moby *ring_grabber_spawn(struct Moby *owner, s32 joint, f32 speed) {
    struct Moby *grabber = moby_spawn(0x1C19, 0x80);
    if (grabber != 0) {
        struct RingGrabber2Vars *vars = grabber->pvar;
        struct RingVars *owner_vars;
        grabber->update_dist = 0xFF;
        grabber->draw_dist = 0x40;
        grabber->in_view = 1;
        grabber->parent = owner;
        vars->unk_20 = speed * 0.020000001f;
        vars->unk_28 = 0;
        vars->unk_2C = 0;
        vars->joint = joint;
        owner_vars = owner->pvar;
        moby_point_position((u8 *)owner_vars->owner, joint, &vars->position);
        moby_point_position((u8 *)owner_vars->owner, joint - 0x20, vars);
        vars->owner = owner_vars->owner;
        *(vu0_q *)&grabber->position = *(vu0_q *)&vars->position;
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
    vu0_q v = *(vu0_q *)position;
    fx_billboard((u8 *)&v, ring_grabber_node_texture, color, 1, 0.75f, 0.0f, 0.0f);
    fx_billboard((u8 *)&v, ring_grabber_core_texture, 0x8020F020, 1, 0.5f, 0.08f, 0.0f);
}
/* localdecomp:end func_L03_003B9760 */

/* localdecomp:start func_L03_003B97E0 */
extern void ring_grabber_draw_node(u8 *a0, u32 a1);
extern void fx_beam(vu0_q *a, vu0_q *b, s32 c, s32 d, u32 c0, u32 c1, u32 c2, u32 c3, f32 f0, f32 f1, f32 f2);
__asm__(".extern D_L03_001DEAA8, 4");
extern u32 ring_grabber_beam_colour;

/* Draw callback of the grabber: draws its two ends (the tip only while extending) and the beam
   between them. */
void ring_grabber_draw(struct Moby *moby) {
    struct RingGrabber2Vars *vars = moby->pvar;
    vu0_q start;
    vu0_q end;
    if (vars->unk_28 == 0) {
        start = *(vu0_q *)&moby->position;
        ring_grabber_draw_node((u8 *)&start, 0x80288020);
    }
    start = *(vu0_q *)&vars->position;
    ring_grabber_draw_node((u8 *)&start, 0x80288020);
    start = *(vu0_q *)&vars->position;
    end = *(vu0_q *)&moby->position;
    fx_beam(&start, &end, 0x1C, 1, ring_grabber_beam_colour, ring_grabber_beam_colour, ring_grabber_beam_colour, ring_grabber_beam_colour, 0.4f, 1.0f, 0.0f);
}
/* localdecomp:end func_L03_003B97E0 */

/* localdecomp:start func_L03_003B9898 */
extern s32 level_frame_count;
extern s32 PulseColor(s32, s32, f32);

/* Update of a cover segment (class 0x1C3E): copies the parent's +0x38 value and pulses its glow
   color. */
void ring_cover_segment_update(struct Moby *moby) {
    struct LaserRecord *parent = (struct LaserRecord *)moby->parent;
    s32 n;
    f32 phase;
    if (parent != 0) {
        moby->light = parent->light;
    }
    n = 100;
    phase = (f32)(level_frame_count % n) * 6.2831855f / (f32)n - 3.1415927f;
    moby->mode_flags &= 0xFF7F;
    moby->glow_color = PulseColor(0x55200000, 0x55100000, phase);
}
/* localdecomp:end func_L03_003B9898 */

/* localdecomp:start func_L03_003B9938 */

extern struct Moby *moby_spawn(s32 a, s32 b);

/* Spawns a cover segment (class 0x1C3E) with the parent's position and rotation and returns it. */
struct RingCoverSegmentRecord *ring_cover_segment_spawn(struct RingCoverSegmentSpawnParent *parent) {
    struct Moby *segment = moby_spawn(7230, 128);
    if (segment != 0) {
        segment->update_dist = 255;
        segment->mode_flags &= ~0x80;
        segment->draw_dist = 64;
        segment->in_view = 1;
        segment->parent = parent;
        *(vu0_q *)&segment->position = *(vu0_q *)&parent->unk_10;
        *(vu0_q *)&segment->rotation = *(vu0_q *)&parent->unk_F0;
    }
    return segment;
}
/* localdecomp:end func_L03_003B9938 */
