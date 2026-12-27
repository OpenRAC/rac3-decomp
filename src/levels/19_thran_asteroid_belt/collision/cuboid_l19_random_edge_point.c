#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l19_001df800.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/cuboid.h"

/* localdecomp:start func_L19_003C9F00 */
typedef struct {
    /* 0x00 */ vu0_v4 v[4];
} CuboidFaceCorners;
extern CuboidFaceCorners cuboid_face_corners[];
extern CuboidFaceCorners cuboid_face_corners_from_third[];
extern CuboidFaceCorners cuboid_face_corners_from_second[];
extern Cuboid *cuboids;
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void mat4_from_mat3(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 pad_30[0x10];
} CuboidFaceCornerEntry;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 pad_20[0x20];
} CuboidFaceCornersFromThirdEntry;

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 pad_30[0x10];
} CuboidFaceCornersFromSecondEntry;


/* Returns the VU0 difference of the vectors at a and b. */
static __inline__ vu0_v4 vsub_3C9F00(void *a, void *b) {
    vu0_v4 r;
    vec_sub_ba(&r, a, b);
    return r;
}

/* Returns the VU0 sum of the vectors at a and b. */
static __inline__ vu0_v4 vadd_3C9F00(void *a, void *b) {
    vu0_v4 r;
    vec_add_ab(&r, a, b);
    return r;
}

/* Writes to out a random point on a random edge of one of the faces of cuboid number
   cuboid_index. */
void cuboid_l19_random_edge_point(vu0_v4 *out, s32 cuboid_index) {
    vu0_v4 edge_start;
    vu0_v4 edge_end;
    CuboidFaceCorners matrix;
    vu0_v4 edge;
    s32 face;

    face = rand_int(0, 5);
    switch (rand_int(0, 3)) {
    case 0:
        edge_start = cuboid_face_corners[face].v[0];
        edge_end = *(vu0_v4 *)&((CuboidFaceCornerEntry *)cuboid_face_corners)[face].unk_10;
        break;
    case 1:
        edge_start = cuboid_face_corners[face].v[0];
        edge_end = *(vu0_v4 *)&((CuboidFaceCornerEntry *)cuboid_face_corners)[face].unk_20;
        break;
    case 2:
        edge_start = cuboid_face_corners_from_third[face].v[0];
        edge_end = *(vu0_v4 *)&((CuboidFaceCornersFromThirdEntry *)cuboid_face_corners_from_third)[face].unk_10;
        break;
    case 3:
        edge_start = cuboid_face_corners_from_second[face].v[0];
        edge_end = *(vu0_v4 *)&((CuboidFaceCornersFromSecondEntry *)cuboid_face_corners_from_second)[face].unk_20;
        break;
    }
    mat4_from_mat3(&matrix, &cuboids[cuboid_index]);
    matrix.v[3] = cuboids[cuboid_index].position;
    matrix.v[3].w = 1.0f;
    edge = vsub_3C9F00(&edge_end, &edge_start);
    vec_scale(&edge, &edge, rand_range(0.0f, 1.0f));
    *out = vadd_3C9F00(&edge_start, &edge);
    vec4_transform(out, out, &matrix);
}
/* localdecomp:end func_L19_003C9F00 */

/* localdecomp:start func_L19_003CA0A8 */
typedef struct {
    vu0_q m[4];
    s32 unk_40, unk_44, unk_48, unk_4C;
    f32 uv[8];
    long unk_70, tex0, unk_80, unk_88;
    f32 r[4][4];
} CuboidFaceQuadPacket;
extern long fx_tex0(s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void fx_quad_draw(CuboidFaceQuadPacket *, f32 *, s32);


/* Draws the six faces of the cuboid named in pvars+0 as textured quads. pvars+4 sets the alpha
   and how far the texture coordinates spread, pvars+0x10 is their rotation angle and pvars+0x1C
   their color. */
void cuboid_faces_draw(struct Moby *moby) {
    struct CuboidFacesVars *pvars = moby->pvar;
    Cuboid *cuboid;
    CuboidFaceQuadPacket quad;
    f32 strength;
    f32 cos_offset;
    f32 sin_offset;
    f32 a;
    f32 b;
    s32 color;
    s32 i;

    cuboid = (u8 *)cuboids + pvars->cuboid_index * 0x80;
    mat4_from_mat3(quad.r[0], cuboid);
    *(vu0_q *)quad.r[3] = *(vu0_q *)&cuboid->position;
    quad.r[3][3] = 1.0f;
    strength = pvars->strength;
    color = ((s32)(strength * 20.0f) << 24) | (pvars->unk_1E << 16) | (pvars->unk_1D << 8) | pvars->unk_1C;
    strength = strength * strength;
    strength = strength * 0.2f;
    cos_offset = fast_cos(pvars->angle) * 0.08f;
    sin_offset = fast_sin(pvars->angle) * 0.08f;
    quad.tex0 = fx_tex0(0x1E);
    quad.unk_80 = 0xFF9000000260L;
    quad.unk_70 = 4;
    quad.unk_88 = 0x8000000048L;
    quad.uv[0] = (0.5f - strength) + cos_offset;
    quad.uv[1] = (strength + 0.5f) + sin_offset;
    quad.uv[2] = (strength + 0.5f) - sin_offset;
    quad.uv[5] = (0.5f - strength) - sin_offset;
    quad.uv[4] = (0.5f - strength) - cos_offset;
    quad.uv[7] = (0.5f - strength) - cos_offset;
    quad.unk_4C = color;
    quad.unk_48 = color;
    quad.unk_44 = color;
    quad.uv[6] = (strength + 0.5f) + sin_offset;
    quad.unk_40 = color;
    quad.uv[3] = (strength + 0.5f) + cos_offset;
    for (i = 0; i < 6; i++) {
        *(CuboidFaceCorners *)quad.m = cuboid_face_corners[i];
        fx_quad_draw(&quad, quad.r[0], 0);
    }
}
/* localdecomp:end func_L19_003CA0A8 */

/* localdecomp:start func_L19_003CA288 */
extern s32 hero_health[];
extern u8 sound_slots_base[];
extern s32 moby_state_entered(struct Moby *);
extern s32 moby_play_sound(s32, s32, struct Moby *);
extern void sound_stop(s32);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick_seconds(void *);
extern void moby_record_motion(u8 *, void *, void *, void *);

/* Update of a moby that shuttles between its starting point and the cuboid in pvars+0x130,
   pausing at each end and looping a sound while it moves. Its movement is passed to
   `moby_record_motion` (probably to carry riders). Does nothing once the hero has no health. */
void shuttle_platform_update(struct Moby *moby) {
    struct ShuttlePlatformVars *pvars = moby->pvar;
    vu0_v4 old_pos;
    vu0_v4 old_angles;
    vu0_v4 t;

    if (pvars == 0 || hero_health[0] <= 0)
        return;
    old_pos = *(vu0_v4 *)&moby->position;
    old_angles = *(vu0_v4 *)&moby->rotation;
    switch (moby->state) {
    case 0: {
        s32 id;
        *(vu0_v4 *)&pvars->old_pos = old_pos;
        pvars->sound = -1;
        id = pvars->unk_130;
        if (id != -1) {
            *(vu0_v4 *)&pvars->unk_160 = cuboids[id].position;
            moby_set_state(moby, 1, -1);
        } else {
            moby_set_state(moby, 3, -1);
        }
        break;
    }
    case 1:
        if (moby_state_entered(moby) != 0) {
            s32 id;
            struct SoundSlot *e;
            id = pvars->sound;
            if (id == -1 || (e = (struct SoundSlot *)(sound_slots_base + (id << 7)), e->owner != moby) || e->state == 0)
                pvars->sound = moby_play_sound(0, 4, moby);
        }
        if (vec_distance_xy(&moby->position, &pvars->unk_160) <= 0.88f) {
            t = *(vu0_v4 *)&pvars->old_pos;
            *(vu0_v4 *)&pvars->old_pos = *(vu0_v4 *)&pvars->unk_160;
            *(vu0_v4 *)&pvars->unk_160 = t;
            pvars->timer = (pvars->timer2 * 5.0f + 2.0f) / 6.0f;
            moby_set_state(moby, 2, -1);
        } else {
            vec_sub_ba(&t, &pvars->unk_160, &moby->position);
            vec_set_length(&t, &t, pvars->unk_134 * 0.0200000014f);
            vec_add_ba(&moby->position, &t, &moby->position);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            s32 id;
            struct SoundSlot *e;
            id = pvars->sound;
            if (id != -1 && (e = (struct SoundSlot *)(sound_slots_base + (id << 7)), e->owner == moby) && e->state != 0)
                sound_stop(id);
            pvars->sound = -1;
        }
        if (timer_tick_seconds(&pvars->timer) != 0)
            moby_set_state(moby, 1, -1);
        break;
    }
    vec_sub_ba(&t, &moby->position, &old_pos);
    moby_record_motion(pvars->unk_30, &t, &old_angles, &moby->rotation);
}
/* localdecomp:end func_L19_003CA288 */
