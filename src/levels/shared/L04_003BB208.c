#include "common.h"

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
extern void func_0038CC88(void *, void *, s32);
extern s32 func_L01_00456250(void *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00366EA8(u8 *, u8 *, u8 *, s32, s32);

/* Update for the plain receiver body: follows its parent's transform, plays a sound once when
   the parent is triggered and spins its moving part. */
void func_L04_003BB208(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *parent;
    if ((*(u16 *)(moby + 0x34) & 0x80) == 0) {
        if (moby[0x20] == 0) {
            *(s32 *)(pvars + 8) = 0;
        }
        if (func_L01_00456250(*(u8 **)(moby + 0xB8)) != 0) {
            if (*(s32 *)(pvars + 8) == 0) {
                func_003A52A0(0, 0, moby);
                *(s32 *)(pvars + 8) = 1;
            }
        } else {
            *(s32 *)(pvars + 8) = 0;
        }
        parent = *(u8 **)(moby + 0xB8);
        *(u128_t *)(moby + 0x10) = *(u128_t *)(parent + 0x10);
        *(u128_t *)(moby + 0xF0) = *(u128_t *)(parent + 0xF0);
        func_0038CC88(moby + 0xC0, parent + 0xC0, 0x30);
        func_L01_00366EA8(pvars, pvars + 4, pvars + 0x10, 0, func_L01_00456250(*(u8 **)(moby + 0xB8)));
    }
}
/* localdecomp:end func_L04_003BB208 */

/* localdecomp:start func_L04_003BB2E0 */

extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00366E48(u8 *, u8 *, void *, void *, s32);
extern void func_003C7C38(u8 *);

/* Spawns the plain body (class 6449) of a receiver at the parent's placement and returns it. */
u8 *func_L04_003BB2E0(u8 *parent)
{
    u8 *body = func_003C24B0(6449, 128);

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
        func_L01_00366E48(body, pvars, pvars + 4, pvars + 16, 0);
        func_003C7C38(body);
    }
    return body;
}
/* localdecomp:end func_L04_003BB2E0 */

/* localdecomp:start func_L04_003BB378 */
extern void func_0038CC88(void *, void *, s32);
extern void func_003C3A10(Moby *, int, int, int);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern u8 D_L04_001E2840[];

/* Update for a laser emitter's model: follows its parent's transform, plays animation 1 while
   the parent is switched on and 0 otherwise, and probes the ground when near the camera. */
void func_L04_003BB378(u8 *moby) {
    u8 *parent;
    if ((*(u16 *)(moby + 0x34) & 0x80) == 0) {
        parent = *(u8 **)(moby + 0xB8);
        *(u128_t *)(moby + 0x10) = *(u128_t *)(parent + 0x10);
        *(u128_t *)(moby + 0xF0) = *(u128_t *)(parent + 0xF0);
        func_0038CC88(moby + 0xC0, parent + 0xC0, 0x30);
        if (*(s32 *)(*(u8 **)(*(u8 **)(moby + 0xB8) + 0x68) + 0x18) != 0) {
            if (moby[0x43] != 1) {
                func_003C3A10((Moby *)moby, 1, 0, 8);
            }
        } else {
            if (moby[0x43] != 0) {
                func_003C3A10((Moby *)moby, 0, 0, 8);
            }
        }
        if (moby[0x31] != 0) {
            if (func_L01_0040E548(D_L04_001E2840, moby + 0x10) < 576.0f) {
                func_L01_004472C0(moby);
                moby[0x6F] = 0x16;
            }
        }
    }
}
/* localdecomp:end func_L04_003BB378 */

/* localdecomp:start func_L04_003BB468 */
extern void func_003C7C38(u8 *);
extern u8 *func_003C24B0(s32, s32);


extern void func_003C3A10(Moby *, int, int, int);

/* Spawns the class 6450 emitter model at the source's placement and returns it. */
Moby *func_L04_003BB468(Moby *emitter) {
    Moby *model = ((Moby * (*)(int, int))func_003C24B0)(6450, 128);

    if (model != 0) {
        model->parent = emitter;
        model->b48 = emitter->b48;
        model->h50 = emitter->h50;
        model->b49 = emitter->b49;
        model->state = 1;
        model->d56 = emitter->d56;
        model->pos = emitter->pos;
        func_003C3A10(model, 0, 0, 0);
        ((void (*)(Moby *))func_003C7C38)(model);
    }
    return model;
}
/* localdecomp:end func_L04_003BB468 */

/* localdecomp:start func_L04_003BB4F8 */
extern void func_0038CC88(void *, void *, s32);

/* Update for the other emitter model: follows its parent's transform and plays animation 1 while
   the parent is switched on, 0 otherwise. */
void func_L04_003BB4F8(u8 *moby) {
    u8 *parent;
    if ((*(u16 *)(moby + 0x34) & 0x80) == 0) {
        parent = *(u8 **)(moby + 0xB8);
        *(u128_t *)(moby + 0x10) = *(u128_t *)(parent + 0x10);
        *(u128_t *)(moby + 0xF0) = *(u128_t *)(parent + 0xF0);
        func_0038CC88(moby + 0xC0, parent + 0xC0, 0x30);
        if (*(s32 *)(*(u8 **)(*(u8 **)(moby + 0xB8) + 0x68) + 0x18) != 0) {
            if (moby[0x43] != 1) {
                func_003C3A10((Moby *)moby, 1, 0, 8);
            }
        } else {
            if (moby[0x43] != 0) {
                func_003C3A10((Moby *)moby, 0, 0, 8);
            }
        }
    }
}
/* localdecomp:end func_L04_003BB4F8 */

/* localdecomp:start func_L04_003BB5A0 */
extern void func_003C7C38(u8 *);
extern u8 *func_003C24B0(s32, s32);


extern void func_003C3A10(Moby *, int, int, int);

/* Spawns the class 6455 emitter model at the source's placement and returns it. */
Moby *func_L04_003BB5A0(Moby *emitter) {
    Moby *model = ((Moby * (*)(int, int))func_003C24B0)(6455, 128);

    if (model != 0) {
        model->parent = emitter;
        model->b48 = emitter->b48;
        model->h50 = emitter->h50;
        model->b49 = emitter->b49;
        model->state = 1;
        model->d56 = emitter->d56;
        model->pos = emitter->pos;
        func_003C3A10(model, 0, 0, 0);
        ((void (*)(Moby *))func_003C7C38)(model);
    }
    return model;
}
/* localdecomp:end func_L04_003BB5A0 */
