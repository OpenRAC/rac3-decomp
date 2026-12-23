#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef int q128 __attribute__((mode(TI)));
typedef struct Moby {
    char pad0[0x10];
    q128 pos;
    unsigned char state;
    char pad21[0x30 - 0x21];
    unsigned char b48;
    unsigned char b49;
    unsigned short h50;
    char pad34[0x38 - 0x34];
    unsigned long d56;
    char pad40[0xB8 - 0x40];
    struct Moby *parent;
} Moby;

/* localdecomp:start func_L04_003BB208 */
extern void copy_memory_aligned(void *, void *, s32);
extern s32 moby_is_triggered(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void refractor_spinner_update(u8 *, u8 *, u8 *, s32, s32);

/* Update for the plain receiver body: follows its parent's transform, plays a sound once when
   the parent is triggered and spins its moving part. */
void laser_receiver_body_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *parent;
    if ((*(u16 *)(moby + 0x34) & 0x80) == 0) {
        if (moby[0x20] == 0) {
            *(s32 *)(pvars + 8) = 0;
        }
        if (moby_is_triggered(*(u8 **)(moby + 0xB8)) != 0) {
            if (*(s32 *)(pvars + 8) == 0) {
                moby_play_sound(0, 0, moby);
                *(s32 *)(pvars + 8) = 1;
            }
        } else {
            *(s32 *)(pvars + 8) = 0;
        }
        parent = *(u8 **)(moby + 0xB8);
        *(u128_t *)(moby + 0x10) = *(u128_t *)(parent + 0x10);
        *(u128_t *)(moby + 0xF0) = *(u128_t *)(parent + 0xF0);
        copy_memory_aligned(moby + 0xC0, parent + 0xC0, 0x30);
        refractor_spinner_update(pvars, pvars + 4, pvars + 0x10, 0, moby_is_triggered(*(u8 **)(moby + 0xB8)));
    }
}
/* localdecomp:end func_L04_003BB208 */

/* localdecomp:start func_L04_003BB2E0 */

extern u8 *moby_spawn(s32, s32);
extern void refractor_spinner_init(u8 *, u8 *, void *, void *, s32);
extern void moby_update_bounds(u8 *);

/* Spawns the plain body (class 6449) of a receiver at the parent's placement and returns it. */
u8 *laser_receiver_body_spawn(u8 *parent)
{
    u8 *body = moby_spawn(6449, 128);

    if (body != 0) {
        u8 *pvars = *(u8 **)(body + 104);

        *(s32 *)(pvars + 8) = 0;
        *(u8 **)(body + 184) = parent;
        body[48] = parent[48];
        *(u16 *)(body + 50) = *(u16 *)(parent + 50);
        body[49] = parent[49];
        body[32] = 1;
        *(long *)(body + 56) = *(long *)(parent + 56);
        *(u128_t *)(body + 16) = *(u128_t *)(parent + 16);
        refractor_spinner_init(body, pvars, pvars + 4, pvars + 16, 0);
        moby_update_bounds(body);
    }
    return body;
}
/* localdecomp:end func_L04_003BB2E0 */

/* localdecomp:start func_L04_003BB378 */
extern void copy_memory_aligned(void *, void *, s32);
extern void moby_anim_blend(Moby *, int, int, int);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern u8 camera_transform_marcadia[];

/* Update for a laser emitter's model: follows its parent's transform, plays animation 1 while
   the parent is switched on and 0 otherwise, and probes the ground when near the camera. */
void laser_emitter_model_update(u8 *moby) {
    u8 *parent;
    if ((*(u16 *)(moby + 0x34) & 0x80) == 0) {
        parent = *(u8 **)(moby + 0xB8);
        *(u128_t *)(moby + 0x10) = *(u128_t *)(parent + 0x10);
        *(u128_t *)(moby + 0xF0) = *(u128_t *)(parent + 0xF0);
        copy_memory_aligned(moby + 0xC0, parent + 0xC0, 0x30);
        if (*(s32 *)(*(u8 **)(*(u8 **)(moby + 0xB8) + 0x68) + 0x18) != 0) {
            if (moby[0x43] != 1) {
                moby_anim_blend((Moby *)moby, 1, 0, 8);
            }
        } else {
            if (moby[0x43] != 0) {
                moby_anim_blend((Moby *)moby, 0, 0, 8);
            }
        }
        if (moby[0x31] != 0) {
            if (vec_distance_squared(camera_transform_marcadia, moby + 0x10) < 576.0f) {
                moby_ground_probe(moby);
                moby[0x6F] = 0x16;
            }
        }
    }
}
/* localdecomp:end func_L04_003BB378 */

/* localdecomp:start func_L04_003BB468 */
extern void moby_update_bounds(u8 *);
extern u8 *moby_spawn(s32, s32);


extern void moby_anim_blend(Moby *, int, int, int);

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
extern void copy_memory_aligned(void *, void *, s32);

/* Update for the other emitter model: follows its parent's transform and plays animation 1 while
   the parent is switched on, 0 otherwise. */
void laser_emitter_second_model_update(u8 *moby) {
    u8 *parent;
    if ((*(u16 *)(moby + 0x34) & 0x80) == 0) {
        parent = *(u8 **)(moby + 0xB8);
        *(u128_t *)(moby + 0x10) = *(u128_t *)(parent + 0x10);
        *(u128_t *)(moby + 0xF0) = *(u128_t *)(parent + 0xF0);
        copy_memory_aligned(moby + 0xC0, parent + 0xC0, 0x30);
        if (*(s32 *)(*(u8 **)(*(u8 **)(moby + 0xB8) + 0x68) + 0x18) != 0) {
            if (moby[0x43] != 1) {
                moby_anim_blend((Moby *)moby, 1, 0, 8);
            }
        } else {
            if (moby[0x43] != 0) {
                moby_anim_blend((Moby *)moby, 0, 0, 8);
            }
        }
    }
}
/* localdecomp:end func_L04_003BB4F8 */

/* localdecomp:start func_L04_003BB5A0 */
extern void moby_update_bounds(u8 *);
extern u8 *moby_spawn(s32, s32);


extern void moby_anim_blend(Moby *, int, int, int);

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
