#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `rig_update_lean_and_jets`. Constants changed from PAL to NTSC-U: 0.0432 ->
 * 0.03; 0.432 -> 0.3.
 */
#include "vu0.h"

/* localdecomp:start func_L01_003AB138 */
typedef struct {
    /* 0x00 */ s32 key;
    /* 0x04 */ f32 length;
    /* 0x08 */ s32 config;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ vu0_v4 pos;
} RigJet;
typedef struct {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ s32 n;
    /* 0x4C */ RigJet *ents;
    /* 0x50 */ s32 point;
    /* 0x54 */ f32 lean_gain;
    /* 0x58 */ f32 lean_min;
    /* 0x5C */ f32 lean_max;
    /* 0x60 */ f32 angle;
} RigLeanJetSettings;
extern f32 rider_carrier_max_speed_us;
__asm__(".extern D_L01_001DE408, 4");
extern u8 camera_transform_us[];
extern void vec_scale_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_joint_matrix_us(void *, s32, void *);
extern void vec4_transform_us(void *, void *, void *);
extern s32 particle_spawn_jet(s32, void *, void *, s32, s32);

/* Leans the joint in the rig settings according to how far the moby moved forward since
   prev_position (scaled by 60), clamped to the settings' range. While the body is within its draw
   distance, it also spawns jet puffs at the listed joints. */
void rig_update_lean_and_jets_us(struct Moby *obj, struct RiderCarrierVars *other, void *pos) {
    RigLeanJetSettings *st;
    RigJet *p;
    f32 tmp[4] __attribute__((aligned(16)));
    f32 l10[4] __attribute__((aligned(16)));
    f32 l20[4] __attribute__((aligned(16)));
    f32 l30[4] __attribute__((aligned(16)));
    u8 pad[0x30];
    f32 f;
    s32 i;
    s32 key;
    s32 r;

    st = other->settings;
    if (st->point >= 0) {
        vec_sub_ba(tmp, &obj->position, pos);
        vec_scale_us(tmp, tmp, 60.0f);
        f = vec3_dot_us(tmp, obj->matrix) * (1.0f / rider_carrier_max_speed_us) * st->lean_gain;
        if (st->lean_max < f) {
            f = st->lean_max;
        } else if (f < st->lean_min) {
            f = st->lean_min;
        }
        f = angle_add_us(f, st->angle);
        f = angle_sub_us(f, obj->rotation.y * 1.25f);
        qzero(&other->layer.target);
        other->layer.target.y = f;
        joint_layer_drive(&other->owner->bsphere, &other->layer, st->point, 0.0299999993f, 0.300000012f);
    }
    f = vec_distance_squared(camera_transform_us, &other->owner->position);
    r = other->owner->draw_dist;
    if ((f32)(r * r) < f) {
        return;
    }
    if (st->ents != 0 && st->n != 0) {
        p = st->ents;
        key = -1;
        for (i = 0; i < st->n; i++) {
            if (p->key != key) {
                moby_joint_matrix_us(&other->owner->bsphere, p->key, l30);
                key = p->key;
            }
            vec4_transform_us(l10, &p->pos, l30);
            vec_scale_us(l20, l30, p->length);
            particle_spawn_jet(0, l10, l20, p->config, 1);
            p++;
        }
    }
}
/* localdecomp:end func_L01_003AB138 */
