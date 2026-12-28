#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/qualified.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/force_field_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"
#include "structs/cuboid.h"
#include "structs/globals_vehicles.h"

/* localdecomp:start func_L03_003A4900 */
typedef struct ForceFieldVarsLocal {
    s32 cuboid;
    f32 strength;
    s32 charge_frames;
    s32 triggered;
    f32 phase;
    s32 sound_slot;
    s32 charge_time;
    u8 pad1C[3];
    u8 silent;
} ForceFieldVars;
extern struct CameraView camera_view;

extern u8 hero_position[];
extern u8 sound_slots_base[];
extern u8 *cuboids_starship_phoenix;
extern void force_field_init(struct Moby *);
extern void cuboid_random_edge_point(vu0_v4 *, s32);
extern void force_field_draw(void *);
extern f32 vec_distance_squared(void *, void *);
extern s32 moby_state_entered(void *);
extern void sound_stop(s32);
extern void moby_set_triggered(void *, s32);
extern s32 moby_is_triggered(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void vec_scale(void *, void *, f32);
extern u8 *particle_spawn_sparkle(void *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern void draw_callback3_add(void *, void *);

/* Updates a force field filling a cuboid: it charges up (state 3), stays on with sparks, sound
   and collision (state 2), and fades out while it is triggered (state 1). */
void force_field_update(struct Moby *moby) {
    struct ForceFieldVars *pvars;
    vu0_v4 point;
    vu0_v4 target;
    vu0_v4 velocity;
    vu0_v4 t;
    f32 particle_scale;
    f32 hero_dist_sq;
    f32 f;
    f32 r;
    s32 spark_count;
    s32 k;
    s32 i;
    struct SoundSlot *sound;
    s32 h;

    pvars = moby->pvar;
    if (moby->state == 0) {
        force_field_init(moby);
    }
    if (moby->behavior == 0) {
        return;
    }
    particle_scale = 0.0f;
    if (moby->state != 1) {
        vec_sub_ab(&point, &moby->position, &*(vu0_v4 *)&camera_view.x);
        hero_dist_sq = vec_distance_squared(&moby->position, hero_position);
        /* Sparks thin out between 24 and 48 units from the hero and stop when the field is
           behind the camera. */
        if (hero_dist_sq < 2304.0f) {
            if (0.0f < camera_view.mtx * point.x + camera_view.y_164 * point.y) {
                particle_scale = 1.0f - (hero_dist_sq - 576.0f) / 1728.0f;
                particle_scale = (particle_scale > 1.0f ? 1.0f : particle_scale) < 0.0f ? 0.0f : (particle_scale > 1.0f ? 1.0f : particle_scale);
            }
        }
    }
    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby)) {
            if (pvars->sound_slot >= 0) {
                struct SoundSlot *r = (struct SoundSlot *)(sound_slots_base + (pvars->sound_slot << 7));
                if (r->owner == moby) {
                    sound_stop(pvars->sound_slot);
                }
            }
            pvars->sound_slot = -1;
            moby_set_triggered(moby, 1);
        }
        pvars->strength = pvars->strength - 0.1f < 0.0f ? 0.0f : pvars->strength - 0.1f;
        pvars->charge_frames = 0;
        if (moby_is_triggered(moby) == 0) {
            pvars->triggered = 0;
        }
        if (pvars->triggered == 0) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            moby_set_triggered(moby, 0);
        }
        if (pvars->silent == 0) {
            struct SoundSlot *r;
            if (pvars->sound_slot == -1 || (r = (struct SoundSlot *)(sound_slots_base + (pvars->sound_slot << 7)), r->owner != moby)) {
                pvars->sound_slot = moby_play_sound(1, 4, moby);
            }
        }
        pvars->strength = 1.0f < pvars->strength + 0.05f ? 1.0f : pvars->strength + 0.05f;
        pvars->charge_frames = pvars->charge_time;
        if (moby_is_triggered(moby)) {
            pvars->triggered = 1;
        }
        if (pvars->triggered > 0) {
            moby_set_state(moby, 1, -1);
        }
        if (pvars->silent == 0) {
            spark_count = particle_scale * 10.0f;
            for (i = 0; i < spark_count; i++) {
                cuboid_random_edge_point(&point, pvars->cuboid);
                *(vu0_q *)&target = *(vu0_q *)&((Cuboid *)cuboids_starship_phoenix)[pvars->cuboid].position;
                vec_sub_ab(&t, &target, &point);
                velocity = t;
                r = rand_range(0.0f, 0.2f);
                vec_scale(&velocity, &velocity, r * rand_range(0.0f, 0.1f));
                r = rand_range(0.5f, 1.0f);
                k = rand_int(-10, 10);
                particle_spawn_sparkle(&point, 0x28, 0.1f, r, 0x80802020, 0, k, &velocity, 0.0f, 0);
            }
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            if (pvars->sound_slot >= 0) {
                if (pvars->sound_slot != -1) {
                    sound = (struct SoundSlot *)(sound_slots_base + (pvars->sound_slot << 7));
                    if (sound->owner == moby && sound->state != 0) {
                        sound_stop(pvars->sound_slot);
                    }
                }
                pvars->sound_slot = -1;
            }
            if (pvars->silent == 0) {
                pvars->sound_slot = moby_play_sound(0, 0, moby);
            }
        }
        pvars->charge_frames++;
        pvars->strength = 0.0f;
        if (pvars->charge_frames >= pvars->charge_time) {
            pvars->sound_slot = -1;
            moby_set_state(moby, 2, -1);
        }
        if (pvars->triggered > 0) {
            if (pvars->sound_slot >= 0) {
                if (pvars->sound_slot != -1) {
                    sound = (struct SoundSlot *)(sound_slots_base + (pvars->sound_slot << 7));
                    if (sound->owner == moby && sound->state != 0) {
                        sound_stop(pvars->sound_slot);
                    }
                }
                pvars->sound_slot = -1;
            }
            moby_set_state(moby, 1, -1);
        }
        if (pvars->silent == 0) {
            spark_count = particle_scale * ((f32)(pvars->charge_frames * 10) * 0.5f / (pvars->charge_time != 0 ? (f32)pvars->charge_time : 3.0f));
            for (i = 0; i < spark_count; i++) {
                cuboid_random_edge_point(&point, pvars->cuboid);
                qzero(&target);
                k = rand_int(20, 30);
                r = rand_range(0.3f, 0.8f);
                particle_spawn_sparkle(&point, k, 0.08f, r, 0x60804040, 0, rand_int(-6, 6), &target, 0.0f, 0);
            }
        }
        break;
    }
    pvars->phase = pvars->phase + DEG_TO_RAD(3.0f);
    if (DEG_TO_RAD(180.0f) <= pvars->phase) {
        pvars->phase = pvars->phase - DEG_TO_RAD(360.0f);
    }
    if (0.0f < pvars->strength) {
        if (pvars->silent == 0) {
            draw_callback3_add(force_field_draw, moby);
        }
        moby->collision = moby->pclass->collision;
    } else {
        moby->collision = 0;
    }
}
/* localdecomp:end func_L03_003A4900 */

/* localdecomp:start func_L03_003A4FC8 */
typedef struct Vars_3A4FC8 {
    s32 cuboid_index;
    f32 alpha;
    s32 charge_frames;
    s32 triggered;
    s32 unk_10;
    s32 sound_slot;
    s32 charge_time;
} Vars_3A4FC8;
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 progress_flags[];
extern void copy_memory_aligned(void *, void *, s32);
extern f32 vec_length(void *);
extern void moby_update_bounds(void *);
extern void moby_remove(void *);
extern void camera_pointer_list_add(void *);

/* First-frame set-up of the force field: converts its charge time to frames, fits the moby to
   its cuboid's position, rotation and size, removes it if its progress flag is set, and starts
   it on or off. */
void force_field_init(struct Moby *arg0) {
    struct Moby *moby = arg0;
    Vars_3A4FC8 *pvars = moby->pvar;
    f32 length_a;
    f32 length_b;
    u8 *rows;
    ForceFieldCuboid *cuboids;

    pvars->alpha = 1.0f;
    pvars->sound_slot = -1;
    pvars->charge_frames = 0;
    pvars->unk_10 = 0;
    if (pvars->charge_time < 10) {
        pvars->charge_time = (s32)((f32)pvars->charge_time * 50.0f);
    } else {
        pvars->charge_time = (pvars->charge_time * 5 + 2) / 6;
    }
    rows = moby->matrix;
    cuboids = (ForceFieldCuboid *)cuboids_starship_phoenix;
    moby->mode_flags = moby->mode_flags | 0x145;
    *(vu0_q *)&moby->position = cuboids[pvars->cuboid_index].pos;
    copy_memory_aligned(rows, &((ForceFieldCuboid *)cuboids_starship_phoenix)[pvars->cuboid_index], 0x30);
    length_a = vec_length(((ForceFieldCuboid *)cuboids_starship_phoenix)[pvars->cuboid_index].unk_10);
    length_b = vec_length(((ForceFieldCuboid *)cuboids_starship_phoenix)[pvars->cuboid_index].unk_20);
    if (length_b < length_a) {
        moby->scale = moby->pclass->scale * length_a;
        vec_scale(&moby->matrix[1], &moby->matrix[1], length_b / length_a);
    } else {
        moby->scale = moby->pclass->scale * length_b;
        vec_scale(&moby->matrix[1], &moby->matrix[1], length_a / length_b);
    }
    moby_update_bounds(moby);
    if (progress_flags[moby->mission + (level_current << 4)] & 0x80) {
        moby_remove(moby);
        return;
    }
    camera_pointer_list_add(moby);
    if (pvars->triggered != 0) {
        pvars->alpha = 0.0f;
        moby_set_state(moby, 1, 1);
    } else {
        pvars->alpha = 1.0f;
        moby_set_state(moby, 2, 1);
    }
}
/* localdecomp:end func_L03_003A4FC8 */

/* localdecomp:start func_L03_003A51E0 */
extern void mat4_from_mat3(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern vu0_v4 cuboid_face_corners[][4];

/* Picks a random point on an edge of a random face of the cuboid and returns it in world space
   through out. */
void cuboid_random_edge_point(vu0_v4 *out, s32 cuboid) {
    vu0_v4 corners[2];
    vu0_v4 matrix[4];
    vu0_v4 e;
    vu0_v4 r;
    vu0_v4 t;
    s32 face;
    s32 edge;

    face = rand_int(0, 5);
    edge = rand_int(0, 3);
    switch (edge) {
    case 0:
        corners[0] = cuboid_face_corners[face][0];
        *(vu0_q *)&corners[1] = *(vu0_q *)&cuboid_face_corners[face][1];
        break;
    case 1:
        corners[0] = cuboid_face_corners[face][0];
        *(vu0_q *)&corners[1] = *(vu0_q *)&cuboid_face_corners[face][2];
        break;
    case 2:
        *(vu0_q *)&corners[0] = *(vu0_q *)&cuboid_face_corners[face][2];
        corners[1] = cuboid_face_corners[face][3];
        break;
    case 3:
        *(vu0_q *)&corners[0] = *(vu0_q *)&cuboid_face_corners[face][1];
        corners[1] = cuboid_face_corners[face][3];
        break;
    }
    mat4_from_mat3(matrix, cuboids_starship_phoenix + cuboid * 0x80);
    *(vu0_q *)&matrix[3] = *(vu0_q *)&((Cuboid *)cuboids_starship_phoenix)[cuboid].position;
    matrix[3].w = 1.0f;
    vec_sub_ba(&r, &corners[1], &corners[0]);
    e = r;
    vec_scale(&e, &e, rand_range(0.0f, 1.0f));
    vec_add_ab(&t, &corners[0], &e);
    r = t;
    *out = r;
    vec4_transform(out, out, matrix);
}
/* localdecomp:end func_L03_003A51E0 */

/* localdecomp:start func_L03_003A5388 */
typedef struct {
    vu0_v4 v[4];
} ForceFieldQuadCorners;

typedef struct {
    ForceFieldQuadCorners v;
    u32 color[4];
    f32 uv[4][2];
    long unk_70, tex0, unk_80, unk_88;
} ForceFieldQuad;

typedef struct {
    s32 cuboid_index;
    f32 strength;
    u8 pad8[0x8];
    f32 angle;
    u8 pad14[0x8];
    u8 unk_1C;
    u8 unk_1D;
    u8 unk_1E;
} S_003A5388;


extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern long fx_tex0(s32);
extern void fx_quad_draw(void *, void *, s32);


/* Draw callback for the force field: draws the six faces of its cuboid with a texture that sways
   with the phase, its opacity following the strength. */
void force_field_draw(void *arg) {
    struct Moby *moby = arg;
    S_003A5388 *pvars = *(S_003A5388 **)&moby->pvar;
    Cuboid *cuboid = cuboids_starship_phoenix + (pvars->cuboid_index << 7);
    ForceFieldQuad quad;
    vu0_v4 matrix[4];
    f32 strength;
    f32 spread;
    f32 sn;
    f32 cs;
    f32 lo;
    f32 hi;
    u32 color;
    s32 i;

    mat4_from_mat3(matrix, cuboid);
    *(vu0_q *)&matrix[3] = *(vu0_q *)&cuboid->position;
    matrix[3].w = 1.0f;
    strength = pvars->strength;
    color = ((s32)(strength * 20.0f) << 24) | (pvars->unk_1E << 16) | (pvars->unk_1D << 8) | pvars->unk_1C;
    spread = strength * strength * 0.2f;
    sn = fast_cos(pvars->angle) * 0.08f;
    cs = fast_sin(pvars->angle) * 0.08f;
    quad.tex0 = fx_tex0(0x1E);
    quad.unk_80 = 0xFF9000000260L;
    quad.unk_70 = 4;
    quad.unk_88 = 0x8000000048L;
    lo = 0.5f - spread;
    hi = spread + 0.5f;
    quad.uv[0][0] = lo + sn;
    quad.uv[0][1] = hi + cs;
    quad.uv[1][0] = hi - cs;
    quad.uv[1][1] = hi + sn;
    quad.uv[2][0] = lo - sn;
    quad.uv[2][1] = lo - cs;
    quad.uv[3][0] = hi + cs;
    quad.uv[3][1] = lo - sn;
    quad.color[3] = color;
    quad.color[2] = color;
    quad.color[1] = color;
    quad.color[0] = color;
    for (i = 0; i < 6; i++) {
        quad.v = *(ForceFieldQuadCorners *)cuboid_face_corners[i];
        fx_quad_draw(&quad, matrix, 0);
    }
}
/* localdecomp:end func_L03_003A5388 */
