#include "common.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "structs/globals_enemies.h"
#include "structs/gameplay_types.h"
#include "structs/cuboid.h"


/* declared by functions of L02_00352C80.c, which this file was cut from */
extern void splash_emitter_init(struct Moby *, SplashEmitterVars *);

/* localdecomp:start func_L02_00352DF0 */
#include "vu0.h"
extern void mat3_from_euler_vu0(void *, void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern f32 vec_length(void *);
extern void moby_set_state(void *, s32, s32);
extern u8 *cuboids;
extern f32 splash_emitter_draw_margin;
__asm__(".extern D_L02_001DCF80, 4");

/* Initializes the effect emitter: orients it, caps the splash pool at 32 and empties it,
   optionally snaps it to the ground, takes its position from a cuboid if one is set, sets its
   draw distance and converts the drift speeds to per frame. */
void splash_emitter_init(struct Moby *moby, SplashEmitterVars *pvars) {
    struct SplashEmitterRecord2 *o = (struct SplashEmitterRecord2 *)moby;
    struct SplashEmitterRecord *s = (struct SplashEmitterRecord *)pvars;
    vu0_v4 vec;
    f32 draw_dist;
    s32 i;
    Cuboid *cuboid;

    mat3_from_euler_vu0((u8 *)o + 0xC0, (u8 *)o + 0xF0);
    if (pvars->cnt20 > 32) {
        pvars->cnt20 = 32;
    }
    pvars->unk_2C = 0;
    pvars->unk_4C = 0;
    pvars->unk_58 = 0;
    if (s->unk_09) {
        o->ground_z = raycast_down_height_front(&o->pos_x, 0, 0, 0.5f);
    }
    if (s->unk_10 != -1) {
        cuboid = cuboids + (s->unk_10 << 7);
        o->pos_x = cuboid->position.x;
        o->position_y = cuboid->position.y;
        vec_add_ab(&vec, cuboid, &cuboid->axes[1]);
        draw_dist = vec_length(&vec) + s->unk_04 + splash_emitter_draw_margin;
    } else {
        draw_dist = s->unk_04 + s->unk_14 + splash_emitter_draw_margin;
    }
    o->draw_dist_32 = (s32)draw_dist;
    if (draw_dist > 255.0f) {
        draw_dist = 255.0f;
    }
    o->draw_dist_30 = (s32)draw_dist;
    for (i = 0; i < pvars->cnt20; i++) {
        *(s32 *)((u8 *)s + 0x74 + i * 0x20) = -1;
    }
    s->unk_30 *= 0.020000001f;
    s->unk_34 *= 0.020000001f;
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L02_00352DF0 */

/* localdecomp:start func_L02_00352F60 */
#include "vu0.h"
typedef struct {
    u8 pad00[4];
    f32 range;
    u16 flags;
    u8 pad0A[6];
    s32 cuboid_index;
    f32 radius;
} SplashSpawnParams;
typedef struct {
    u8 unk_00[0x10];
    u8 unk_10[0x20];
    u8 unk_30[8];
    f32 unk_38;
} SplashCuboid;
__asm__(".extern D_L02_001DCF8C, 4");
extern f32 splash_emitter_view_cos_min;
extern struct CameraPosition camera_position;
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 lensq_cc2e8(void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern s32 collision_hit_material(void);
extern s32 float_within(f32, f32, f32);

/* Picks a random spawn point for the emitter, inside its cuboid or around its own position.
   Returns 1 with the point, -1 if the point is too far from or outside the view, and 0 if the
   camera height is out of range or the ground there does not qualify. */
s32 splash_emitter_random_point(struct Moby *moby, SplashEmitterVars *pvars, struct SplashEmitterRandomRecord *point, f32 range_scale) {
    SplashSpawnParams *params = (SplashSpawnParams *)pvars;
    SplashCuboid *cuboid;
    vu0_v4 to_point;
    vu0_v4 tmp;
    f32 range;
    f32 height_diff;
    f32 ground_height;
    s32 material;

    cuboid = 0;
    ground_height = 0.0f;
    range = range_scale * params->range;
    if (params->cuboid_index != -1) {
        cuboid = (SplashCuboid *)(cuboids + (params->cuboid_index << 7));
        height_diff = fabs_asm(((f32 *)&camera_position.pos)[2] - cuboid->unk_38);
    } else {
        height_diff = fabs_asm(((f32 *)&camera_position.pos)[2] - moby->position.z);
    }
    if (range < height_diff) {
        return 0;
    }
    if (params->cuboid_index != -1) {
        vec_scale(point, cuboid->unk_00, rand_range(-1.0f, 1.0f));
        vec_scale(&tmp, cuboid->unk_10, rand_range(-1.0f, 1.0f));
        vec_add_ba(point, &tmp, point);
        vec_add_ab(point, point, cuboid->unk_30);
    } else {
        point->unk_00.x = fast_cos(rand_angle()) * params->radius;
        point->unk_00.y = fast_sin(rand_angle()) * params->radius;
        *(s32 *)&point->unk_00.z = 0;
        vec_add_ab(point, point, &moby->position);
    }
    vec_sub_ab(&to_point, point, &camera_position.pos);
    if (lensq_cc2e8(&to_point) > range * range) {
        return -1;
    }
    vec_set_length(&to_point, &to_point, 1.0f);
    if (vec3_dot(&to_point, &camera_position.right) < splash_emitter_view_cos_min) {
        return -1;
    }
    if (params->flags != 0) {
        ground_height = raycast_down_height_front(point, 0, 0, 0.5f);
    }
    if (((u8 *)&params->flags)[0] != 0) {
        material = collision_hit_material();
        switch (material) {
        case 0:
        case 1:
        case 3:
        case 11:
            break;
        default:
            return 0;
        }
    }
    if (((u8 *)&params->flags)[1] != 0 && float_within(ground_height, moby->position.z, 0.01f) == 0) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L02_00352F60 */
