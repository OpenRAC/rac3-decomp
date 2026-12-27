#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "vu0.h"
#include "structs/weapons_types.h"

typedef struct MobyLocal {
    char pad0[0x10];
    vu0_q pos;
    unsigned char state;
    char pad21[0x30 - 0x21];
    unsigned char b48;
    unsigned char b49;
    unsigned short h50;
    char pad34[0x38 - 0x34];
    unsigned long d56;
    char pad40[0xB8 - 0x40];
    struct MobyLocal *parent;
} Moby;

/* localdecomp:start func_L04_003BB208 */
extern void copy_memory_aligned(void *, void *, s32);
extern s32 moby_is_triggered(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void refractor_spinner_update(struct LaserReceiver2Vars *, u8 *, u8 *, s32, s32);

/* Update for the plain receiver body: follows its parent's transform, plays a sound once when
   the parent is triggered and spins its moving part. */
void laser_receiver_body_update(struct Moby *moby) {
    struct LaserReceiver2Vars *pvars = moby->pvar;
    struct Moby *parent;
    if ((moby->mode_flags & 0x80) == 0) {
        if (moby->state == 0) {
            pvars->unk_08 = 0;
        }
        if (moby_is_triggered(moby->parent) != 0) {
            if (pvars->unk_08 == 0) {
                moby_play_sound(0, 0, moby);
                pvars->unk_08 = 1;
            }
        } else {
            pvars->unk_08 = 0;
        }
        parent = moby->parent;
        moby->position = parent->position;
        moby->rotation = parent->rotation;
        copy_memory_aligned(moby->matrix, &parent->matrix[0], 0x30);
        refractor_spinner_update(pvars, &pvars->mount_a, pvars->joint_mod, 0, moby_is_triggered(moby->parent));
    }
}
/* localdecomp:end func_L04_003BB208 */

/* localdecomp:start func_L04_003BB2E0 */

extern struct Moby *moby_spawn(s32, s32);
extern void refractor_spinner_init(struct Moby *, struct LaserReceiver2Vars *, void *, void *, s32);
extern void moby_update_bounds(struct Moby *);

/* Spawns the plain body (class 6449) of a receiver at the parent's placement and returns it. */
struct Moby *laser_receiver_body_spawn(struct LaserReceiverBodyParent *parent)
{
    struct Moby *body = moby_spawn(6449, 128);

    if (body != 0) {
        struct LaserReceiver2Vars *pvars = body->pvar;

        pvars->unk_08 = 0;
        body->parent = parent;
        body->update_dist = parent->update_dist;
        body->draw_dist = parent->draw_dist;
        body->in_view = parent->in_view;
        body->state = 1;
        body->light = parent->light;
        body->position = parent->position;
        refractor_spinner_init(body, pvars, &pvars->mount_a, pvars->joint_mod, 0);
        moby_update_bounds(body);
    }
    return body;
}
/* localdecomp:end func_L04_003BB2E0 */

/* localdecomp:start func_L04_003BB378 */
extern void moby_anim_blend(Moby *, int, int, int);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern u8 camera_transform_marcadia[];


/* Update for a laser emitter's model: follows its parent's transform, plays animation 1 while
   the parent is switched on and 0 otherwise, and probes the ground when near the camera. */
void laser_emitter_model_update(struct Moby *moby) {
    struct Moby *parent;
    if ((moby->mode_flags & 0x80) == 0) {
        parent = moby->parent;
        moby->position = parent->position;
        moby->rotation = parent->rotation;
        copy_memory_aligned(moby->matrix, &parent->matrix[0], 0x30);
        if (((LaserEmitterModelUpdateVars *)moby->parent->pvar)->unk_18 != 0) {
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
        } else {
            if (moby->cur_seq != 0) {
                moby_anim_blend((Moby *)moby, 0, 0, 8);
            }
        }
        if (moby->in_view != 0) {
            if (vec_distance_squared(camera_transform_marcadia, &moby->position) < 576.0f) {
                moby_ground_probe(moby);
                moby->shadow_range = 0x16;
            }
        }
    }
}
/* localdecomp:end func_L04_003BB378 */

/* localdecomp:start func_L04_003BB468 */


/* Spawns the class 6450 emitter model at the source's placement and returns it. */
Moby *laser_emitter_model_spawn(Moby *emitter) {
    Moby *model = ((Moby * (*)(int, int))moby_spawn)(6450, 128);

    if (model != 0) {
        model->parent = emitter;
        model->b48 = emitter->b48;
        model->h50 = emitter->h50;
        model->b49 = emitter->b49;
        model->state = 1;
        model->d56 = emitter->d56;
        model->pos = emitter->pos;
        moby_anim_blend(model, 0, 0, 0);
        ((void (*)(Moby *))moby_update_bounds)(model);
    }
    return model;
}
/* localdecomp:end func_L04_003BB468 */

/* localdecomp:start func_L04_003BB4F8 */


/* Update for the other emitter model: follows its parent's transform and plays animation 1 while
   the parent is switched on, 0 otherwise. */
void laser_emitter_second_model_update(struct Moby *moby) {
    struct Moby *parent;
    if ((moby->mode_flags & 0x80) == 0) {
        parent = moby->parent;
        moby->position = parent->position;
        moby->rotation = parent->rotation;
        copy_memory_aligned(moby->matrix, &parent->matrix[0], 0x30);
        if (((LaserEmitterModelUpdateVars *)moby->parent->pvar)->unk_18 != 0) {
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
        } else {
            if (moby->cur_seq != 0) {
                moby_anim_blend((Moby *)moby, 0, 0, 8);
            }
        }
    }
}
/* localdecomp:end func_L04_003BB4F8 */

/* localdecomp:start func_L04_003BB5A0 */


/* Spawns the class 6455 emitter model at the source's placement and returns it. */
Moby *laser_emitter_second_model_spawn(Moby *emitter) {
    Moby *model = ((Moby * (*)(int, int))moby_spawn)(6455, 128);

    if (model != 0) {
        model->parent = emitter;
        model->b48 = emitter->b48;
        model->h50 = emitter->h50;
        model->b49 = emitter->b49;
        model->state = 1;
        model->d56 = emitter->d56;
        model->pos = emitter->pos;
        moby_anim_blend(model, 0, 0, 0);
        ((void (*)(Moby *))moby_update_bounds)(model);
    }
    return model;
}
/* localdecomp:end func_L04_003BB5A0 */
