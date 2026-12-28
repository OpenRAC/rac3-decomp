#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"

typedef struct {
    /* 0x00 */ f32 x, y, z, w;
} __attribute__((aligned(16))) V4;
typedef struct {
    /* 0x00 */ s32 path;
    /* 0x04 */ s32 rev;
    /* 0x08 */ f32 target;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 pos_x;
    /* 0x14 */ f32 vel_x;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 pad1C[4];
    /* 0x20 */ V4 vel;
    /* 0x30 */ f32 angle;
    /* 0x34 */ f32 angle2;
    /* 0x38 */ f32 angle3;
} PathSliderVars;
#include "vu0.h"
extern f32 fast_sin_us(f32);
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L23_003B5F38 */
#include "vu0.h"
extern f32 D_L23_001DE540_003B5F38;
__asm__(".extern D_L23_001DE540_003B5F38, 4");
extern f32 path_slider_acceleration_holostar_us;
__asm__(".extern D_L23_001DE544, 4");
extern f32 path_slider_scale_holostar_us;
__asm__(".extern D_L23_001DE548, 4");
extern f32 path_slider_half_length_holostar_us;
__asm__(".extern D_L23_001DE54C, 4");
extern f32 path_total_length_holostar_us;
extern u8 *coll_hit_moby_holostar[];
void path_measure_lengths(s32);
void path_point_at_distance(void *out, s32 idx, f32 dist);
extern void moby_set_state(void *, s32, s32);
extern void approach_eased_us(f32 *, void *, f32, f32, f32, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_state_entered(u8 *);
extern f32 fast_cos_us(f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 coll_sphere_push(void *a0, s32 a1, u8 *a2, f32 f12);
extern void moby_play_sound_us(s32, s32, void *);
extern s32 explosion_spawn_us(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove_us(void *);

/* Steps a moby that rides along a path back and forth (states 0-3): follows the path point by
 * point, sets its facing from the path direction, then on a trigger tumbles away with random spin
 * and finally plays a sound, spawns an effect and removes itself. */
void path_slider_update_holostar_us(struct Moby *self)
{
    PathSliderVars *v = self->pvar;
    V4 a;
    V4 b;
    V4 d1;
    V4 c1;
    V4 d2;
    V4 c2;
    f32 z;

    if (self->state == 0) {
        path_measure_lengths(v->path);
        self->scale *= path_slider_scale_holostar_us;
        v->unk_18 = 0;
        v->pos_x = v->target;
        v->target = v->target + (path_slider_half_length_holostar_us + 0.001f);
        v->unk_0C = v->unk_0C + (path_total_length_holostar_us - 0.001f - path_slider_half_length_holostar_us);
        self->update_dist = 0xFE;
        moby_set_state(self, 1, -1);
    } else if (self->state == 1) {
        if (v->unk_18 == 0)
            approach_eased_us(&v->pos_x, &v->vel_x, v->unk_0C, path_slider_acceleration_holostar_us, path_slider_acceleration_holostar_us, D_L23_001DE540_003B5F38);
        else
            approach_eased_us(&v->pos_x, &v->vel_x, v->target, path_slider_acceleration_holostar_us, path_slider_acceleration_holostar_us, D_L23_001DE540_003B5F38);
        path_point_at_distance(&a, v->path, v->pos_x - path_slider_half_length_holostar_us);
        path_point_at_distance(&b, v->path, v->pos_x + path_slider_half_length_holostar_us);
        self->rotation.z = angle_add_us(fast_atan2_us(b.x - a.x, b.y - a.y), v->rev != 0 ? DEG_TO_RAD(180.0f) : 0.0f);
        vec_add_ab(&self->position, &a, &b);
        vec_scale_us(&self->position, &self->position, 0.5f);
        if (v->unk_18 == 0 && fabs_asm(v->pos_x - v->unk_0C) < 0.01f)
            v->unk_18 = 1;
        else if (v->unk_18 == 1 && fabs_asm(v->pos_x - v->target) < 0.01f)
            v->unk_18 = 0;
        c1 = b;
        d1 = b;
        d1.z = 0.01f;
        c1.z += 1.0f;
        if (coll_line_us(&c1, &d1, 0, self, 0) == 0 || coll_hit_moby_holostar[0] == 0 ||
            (u16)(((struct Moby *)coll_hit_moby_holostar[0])->oclass - 0x1C26) >= 2) {
            c2 = a;
            d2 = a;
            d2.z = 0.01f;
            c2.z += 1.0f;
            if (coll_line_us(&c2, &d2, 0, self, 0) == 0 || coll_hit_moby_holostar[0] == 0 ||
                (u16)(((struct Moby *)coll_hit_moby_holostar[0])->oclass - 0x1C26) >= 2)
                moby_set_state(self, 2, -1);
        }
        if (damage_queue_get(self, -1, 0) != 0)
            moby_set_state(self, 3, -1);
    } else if (self->state == 2) {
        if (moby_state_entered((u8 *)self) != 0) {
            v->vel.x = fast_cos_us(self->rotation.z) * v->vel_x;
            v->vel.y = fast_sin_us(self->rotation.z) * v->vel_x;
            v->vel.z = 0.0f;
            z = v->vel.z;
            v->angle = rand_range_signed_us(z, DEG_TO_RAD(30.0f) * NTSC_FRAME_TIME);
            v->angle2 = rand_range_us(DEG_TO_RAD(30.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(60.0f) * NTSC_FRAME_TIME);
            v->angle3 = rand_range_signed_us(z, DEG_TO_RAD(30.0f) * NTSC_FRAME_TIME);
            if (v->unk_18 == 1)
                v->angle2 = -v->angle2;
        }
        v->vel.z += -0.0027777778f;
        vec_add_ba(&self->position, &self->position, &v->vel);
        self->rotation.x = angle_add_us(self->rotation.x, v->angle);
        self->rotation.y = angle_add_us(self->rotation.y, v->angle2);
        self->rotation.z = angle_add_us(self->rotation.z, v->angle3);
        if (coll_sphere_push(&self->position, 0, (u8 *)self, path_slider_half_length_holostar_us) != 0)
            moby_set_state(self, 3, -1);
    } else if (self->state == 3) {
        moby_play_sound_us(0, 0, self);
        explosion_spawn_us((u8 *)&self->position, 1, 4, 10, 2, 10, 0x14, 4, path_slider_scale_holostar_us * 1.5f, 0.0f, 0.0f, 0.0f,
                          0, 1, 1, 0, 1, 0, 0, 0, 0x388EF7, 0x63F7, 0x70000000, 0x700020FF, 0x8FAF, 0x70303280, 0x7F004020, 0x280000FF, 0x3064FF, 0);
        moby_remove_us(self);
    }
}
/* localdecomp:end func_L23_003B5F38 */
