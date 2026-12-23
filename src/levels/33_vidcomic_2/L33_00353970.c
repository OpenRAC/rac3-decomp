#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L33_00353970 */
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D890(void *, void *, void *, f32);
extern s32 func_L30_0034DBA0(s32, s32);
extern s32 func_L30_0034D8D8(void *, f32);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D160(f32, f32);
extern void func_L33_00344F88(void *, s32);
extern void func_L33_003453C8(void *, void *);
extern f32 func_L30_0034CE78(u8 *);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern u8 D_L33_001E2720[];
extern u8 D_L33_001E9600[];
extern s32 D_L33_001DF6C0;
extern u8 *D_L33_0021F76C __attribute__((section(".data")));
extern f32 D_L33_001DDAE0[2];
__asm__(".extern D_L33_001DDAE0, 8");
extern f32 D_L33_001DD964;
__asm__(".extern D_L33_001DD964, 4");
extern f32 D_L33_001DDC14;
__asm__(".extern D_L33_001DDC14, 4");
extern f32 D_L33_001DDC18;
__asm__(".extern D_L33_001DDC18, 4");
extern s32 D_L33_001DDC1C;
__asm__(".extern D_L33_001DDC1C, 4");
extern s32 D_L33_001DDC20;
__asm__(".extern D_L33_001DDC20, 4");
extern f32 D_L33_001DDC28;
__asm__(".extern D_L33_001DDC28, 4");
extern f32 D_L33_001DDC2C;
__asm__(".extern D_L33_001DDC2C, 4");
extern f32 D_L33_001DDC38;
__asm__(".extern D_L33_001DDC38, 4");
extern s32 D_L33_001DDC44;
__asm__(".extern D_L33_001DDC44, 4");
extern f32 D_L33_001DDC50;
__asm__(".extern D_L33_001DDC50, 4");
extern s32 D_L33_001DDC54;
__asm__(".extern D_L33_001DDC54, 4");
extern f32 D_L33_001DDC58;
__asm__(".extern D_L33_001DDC58, 4");
extern f32 D_L33_001DDC5C;
__asm__(".extern D_L33_001DDC5C, 4");
extern f32 D_L33_001DDC60;
__asm__(".extern D_L33_001DDC60, 4");

/* Particle update for goo thrown off a splitting blob: flies with gravity until it hits
   something, then sticks, shrinks and fades, follows the moby it stuck to and creeps towards a
   point above its origin. */
void func_L33_00353970(u8 *particle, u8 *data) {
    vu0_v4 color;
    vu0_v4 target;
    vu0_v4 step;
    u8 *owner;
    u8 *pvars;
    u8 *stuck_to;
    s32 frames_left;
    s32 active;

    if (data == 0) return;
    owner = *(u8 **)(data + 0);
    pvars = *(u8 **)(owner + 0x68);
    active = *(s32 *)(data + 4);
    if (owner == 0) return;
    if (active == 0) return;

    if (*(u16 *)(data + 0xA) & 1) {
        f32 angle;
        f32 radius;
        u8 state;

        angle = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
        radius = D_L33_001DDC14 * *(f32 *)(owner + 0xC) * func_003824E0(0.0f, 1.0f) * 0.0009765625f;
        func_003C2F58(owner, 2, particle + 0x10);
        color.x = func_0038D098(angle) * radius;
        color.z = func_0038D0B0(angle) * radius;
        color.y = 0.0f;
        vec_add_ab(particle + 0x10, particle + 0x10, &color);
        state = owner[0x20];
        if (state == 2 || state == 4) {
            qzero(&target);
            target.x = *(f32 *)(pvars + 0x60) * D_L33_001DDC18;
            target.z = *(f32 *)(pvars + 0x68) * D_L33_001DDC18;
            func_0038CE20(&target, &target, func_003824E0(1.0f - D_L33_001DDC60, D_L33_001DDC60 + 1.0f));
            func_0038D890(&target, &target, D_L33_001E2720, func_003824E0(-D_L33_001DDC5C, D_L33_001DDC5C));
            *(f32 *)(data + 0x10) = target.x;
            *(f32 *)(data + 0x14) = target.z;
        } else if (state == 0x42) {
            f32 k;
            func_0038CF68(&step, &color, D_L33_001DDAE0[0x1761 - *(s16 *)(owner + 0xAA)]
                * func_003824E0(1.0f - D_L33_001DDC60, D_L33_001DDC60 + 1.0f));
            k = D_L33_001DD964;
            *(f32 *)(data + 0x10) = step.x + k * *(f32 *)(pvars + 0x60);
            *(f32 *)(data + 0x14) = step.z + k * *(f32 *)(pvars + 0x68);
        }
        if (*(s32 *)(pvars + 0xA8) != 0) {
            *(s32 *)(particle + 4) = 0x80000000;
        } else {
            *(s32 *)(particle + 4) = func_L30_0034DBA0(D_L33_001DDC1C, D_L33_001DDC20);
        }
        *(f32 *)(particle + 0xC) = func_003824E0(D_L33_001DDC2C, D_L33_001DDC28);
        *(s16 *)(data + 0xC) = 0;
    }

    /* The screen and collision tests are spread over frames by the particle's address. */
    if ((D_L33_001DF6C0 & D_L33_001DDC54) == (((s32)particle >> 8) & D_L33_001DDC54)) {
        if (func_L30_0034D8D8(particle + 0x10, 1.1f) == 0) {
            *(s16 *)(particle + 0xA) = 0;
        }
        color = *(vu0_v4 *)(particle + 0x10);
        color.x += *(f32 *)(data + 0x10);
        color.z += *(f32 *)(data + 0x14);
        if (*(s16 *)(data + 0xC) == 0 && func_L01_003FB640(particle + 0x10, 0, owner, D_L33_001DDC58) != 0) {
            qzero(&step);
            step.x = *(f32 *)(data + 0x10);
            step.z = *(f32 *)(data + 0x14);
            vec_sub_ab(&target, D_L33_001E9600 + 0x20, particle + 0x10);
            if (0.0f < func_0038CE68(&target, &step)) {
                u8 *hit_moby;
                *(s16 *)(data + 0xC) = 1;
                particle[8] = data[0xE];
                particle[2] = D_L33_0021F76C[D_L33_001DDC44];
                hit_moby = *(u8 **)(D_L33_001E9600 + 0x18);
                *(u8 **)(data + 0x1C) = hit_moby;
                if (hit_moby != 0) {
                    *(f32 *)(data + 0x10) = *(f32 *)(hit_moby + 0x10);
                    *(f32 *)(data + 0x14) = *(f32 *)(hit_moby + 0x18);
                }
            }
        }
    }

    if (*(s16 *)(data + 0xC) == 0) {
        *(f32 *)(data + 0x14) += D_L33_001DDC50;
        *(f32 *)(particle + 0x10) += *(f32 *)(data + 0x10);
        *(f32 *)(particle + 0x18) += *(f32 *)(data + 0x14);
        {
            f32 angle = func_0038D160(*(f32 *)(data + 0x10), *(f32 *)(data + 0x14));
            *(u16 *)(particle + 0xA) += 1;
            particle[8] = (1.0f - angle / 6.2831855f) * 256.0f;
        }
        return;
    }

    stuck_to = *(u8 **)(data + 0x1C);
    if ((*(s32 *)(particle + 4) & 0xFFFFFF) == 0) {
        *(s16 *)(particle + 0xA) = 0;
    }
    frames_left = *(s16 *)(particle + 0xA);
    *(f32 *)(particle + 0xC) *= (f32)frames_left / (f32)(frames_left + 1);
    func_L33_00344F88(&color, *(s32 *)(particle + 4));
    frames_left = *(s16 *)(particle + 0xA);
    func_0038CE20(&color, &color, (f32)frames_left / (f32)(frames_left + 1));
    func_L33_003453C8(particle + 4, &color);
    if (stuck_to == 0) return;
    *(f32 *)(particle + 0x10) += *(f32 *)(stuck_to + 0x10) - *(f32 *)(data + 0x10);
    *(f32 *)(data + 0x10) = *(f32 *)(stuck_to + 0x10);
    *(f32 *)(particle + 0x18) += *(f32 *)(stuck_to + 0x18) - *(f32 *)(data + 0x14);
    *(f32 *)(data + 0x14) = *(f32 *)(stuck_to + 0x18);
    if (stuck_to[0x20] >= 0xFD) {
        *(s16 *)(particle + 0xA) = 0;
    }
    target = *(vu0_v4 *)(stuck_to + 0x10);
    target.z += func_L30_0034CE78(stuck_to);
    vec_sub_ba(&step, &target, particle + 0x10);
    if (func_0038CEA8(&step) < D_L33_001DDC38) {
        *(vu0_v4 *)(particle + 0x10) = target;
        return;
    }
    func_0038CF68(&step, &step, D_L33_001DDC38);
    vec_add_ab(particle + 0x10, particle + 0x10, &step);
}
/* localdecomp:end func_L33_00353970 */

/* localdecomp:start func_L33_00353EF0 */
extern f32 func_0038CF00(void *, void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern f32 func_003C4088(f32, f32, f32);

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_00353EF0;

typedef struct {
    u8 pad0[3];
    u8 f3;
    s32 color;
    u8 pad8[2];
    s16 frames_left;
    s32 end_color;
    V_00353EF0 tail;
    V_00353EF0 head;
} B_00353EF0;

typedef struct {
    u8 *moby;
    u8 pad4[4];
    u8 lifetime;
    u8 flags;
    u8 padA[2];
    f32 last_x;
} C_00353EF0;

extern u8 D_L33_001E18B8[] __attribute__((section(".sdata")));
extern f32 D_L33_001DDC98[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DDC98, 8");
extern s32 D_L33_001DDC64;
__asm__(".extern D_L33_001DDC64, 4");
extern s32 D_L33_001DDC68;
__asm__(".extern D_L33_001DDC68, 4");
extern f32 D_L33_001DDC6C;
__asm__(".extern D_L33_001DDC6C, 4");
extern f32 D_L33_001DDC70;
__asm__(".extern D_L33_001DDC70, 4");
extern f32 D_L33_001DDC78;
__asm__(".extern D_L33_001DDC78, 4");
extern f32 D_L33_001DDC84;
__asm__(".extern D_L33_001DDC84, 4");
extern f32 D_L33_001DDC88;
__asm__(".extern D_L33_001DDC88, 4");
extern f32 D_L33_001DDCA8;
__asm__(".extern D_L33_001DDCA8, 4");
extern f32 D_L33_001DDCAC;
__asm__(".extern D_L33_001DDCAC, 4");
extern u8 D_L33_001DDCB0;
__asm__(".extern D_L33_001DDCB0, 1");

/* Particle update for the slime trail a moving splitting blob leaves (probably): a two-ended
   strip on the floor that stretches behind the blob until it is too long or the blob stops, then
   settles and narrows. */
void func_L33_00353EF0(B_00353EF0 *trail, C_00353EF0 *data) {
    u8 *owner;
    u8 *emitter;
    s32 color;
    u8 state;

    if (data == 0) {
        return;
    }
    owner = data->moby;
    emitter = D_L33_001E18B8;
    if (owner == 0) {
        return;
    }
    if (*(s16 *)(owner + 0xAA) < 0x175F) {
        return;
    }
    if (*(s16 *)(owner + 0xAA) >= 0x1762) {
        return;
    }
    if (emitter == 0) {
        return;
    }
    if (data->flags & 1) {
        f32 edge_x;
        f32 owner_scale;
        f32 start_x;
        f32 width;
        s32 lifetime;

        trail->tail = *(V_00353EF0 *)(owner + 0x10);
        owner_scale = *(f32 *)(owner + 0xC);
        edge_x = trail->tail.x;
        if (func_L33_003534E0(owner)) {
            start_x = edge_x + owner_scale * 0.00024414062f;
        } else {
            start_x = edge_x + -owner_scale * 0.00024414062f;
        }
        trail->tail.x = start_x;
        *(vu0_q *)&trail->head = *(vu0_q *)&trail->tail;
        data->last_x = *(f32 *)(owner + 0x10);
        width = D_L33_001DDC98[0x1761 - *(s16 *)(owner + 0xAA)];
        trail->tail.w = width;
        lifetime = width / D_L33_001DDCA8;
        trail->tail.z += width * 0.5f;
        trail->head.z += width * 0.5f;
        data->lifetime = D_L33_001DDCB0 + lifetime / 4;
        trail->frames_left = data->lifetime * 4;
        trail->f3 = emitter[0x10];
    }
    color = func_0038DBD8(D_L33_001DDC64, D_L33_001DDC68, 1.0f - (trail->frames_left * 0.25f) / data->lifetime);
    trail->end_color = color;
    trail->color = color;
    trail->tail.y += D_L33_001DDC84;
    trail->head.y += D_L33_001DDC84;
    if (!(data->flags & 2)) {
        f32 length;

        f32 edge_x = *(f32 *)(owner + 0x10);
        if (data->last_x < edge_x) {
            trail->head.x += edge_x - data->last_x;
        } else {
            trail->tail.x += edge_x - data->last_x;
        }
        data->last_x = *(f32 *)(owner + 0x10);
        length = func_0038CF00(&trail->tail, &trail->head);
        if (D_L33_001DDC78 * trail->tail.w < length) {
            data->last_x = 0.0f;
            data->flags |= 2;
        } else {
            state = owner[0x20];
            if (state != 1 && state != 5 && state != 6 && state != 12 && state != 13 && state != 14) {
                data->last_x = 0.0f;
                data->flags |= 2;
            }
        }
        trail->head.w = D_L33_001DDC6C;
    } else {
        f32 age;

        f32 settle;
        age = data->last_x + D_L33_001DDC88;
        if (1.0f < age) {
            settle = 1.0f;
        } else {
            settle = age;
        }
        data->last_x = settle;
        trail->head.w = func_003C4088(D_L33_001DDC6C, D_L33_001DDC70, settle);
    }
    {
        f32 width;
        f32 narrowed;
        f32 new_width;

        if (trail->tail.w > D_L33_001DDCAC || trail->frames_left * D_L33_001DDCA8 <= trail->tail.w) {
            narrowed = trail->tail.w - D_L33_001DDCA8;
            if (narrowed < 0.0f) {
                new_width = 0.0f;
            } else {
                new_width = narrowed;
            }
            width = (trail->tail.w - new_width) * 0.5f;
            trail->tail.w = new_width;
            trail->tail.z -= width;
            trail->head.z -= width;
        }
    }
}
/* localdecomp:end func_L33_00353EF0 */
