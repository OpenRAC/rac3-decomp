#include "common.h"

/* localdecomp:start func_L39_0066E378 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_0066E378;

typedef struct {
    V_0066E378 r[4];
} M_0066E378;

typedef struct {
    u8 pad0[0x10];
    V_0066E378 pos;
    u8 pad20[0xC0 - 0x20];
    M_0066E378 mat;
} Mo_0066E378;

extern void func_0038D000(void *, void *, void *);
extern void func_003C2EC0(void *, s32, void *);
extern void func_003C2F58(void *, s32, void *);
extern u8 *func_00382348(void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern void func_00382760(void *, f32, f32, f32);
/* the spawn call: ABI-identical to the callee's (.., s32, u32, f32, f32); with the colour last the
   colour load is scheduled after the float arguments, as in retail */
extern u8 *func_L07_003CAE10(void *, void *, void *, s32, void *, s32, f32, f32, u32);
extern void func_L39_005FE6A0(void *, void *, void *, void *, void *, f32, f32, f32, f32);
extern u8 *func_L39_0054D4B0(s32, void *, void *, s32, s32, s32);
extern s32 func_L39_005F33E0(s32, s32, void *);
extern u8 *func_L39_0061D7B0(void *);
extern u8 *func_L39_00668620(void *);
extern void func_L39_00545740(void *, void *, s32);
extern void func_L39_005455C8(void *, void *, s32);
extern void func_L39_0052CE80(void *, void *, s32, s32, s32, s32);
extern V_0066E378 D_L39_0024ABF0[] __attribute__((section(".sdata")));
extern f32 D_L39_0024ABD4;
extern f32 D_L39_0024ABDC;
extern s32 D_L39_0024ABE0;
extern s32 D_L39_0024ABE4;
extern f32 D_L39_0024AB3C;
__asm__(".extern D_L39_0024AB3C, 4");

/* Replays a remote player's shot from its event record: launches the projectile or calls the
   firing routine that matches the event kind, aiming kinds 6 and 7 ahead of the target when
   there is one. */
void func_L39_0066E378(void *unused, u8 *shot, u8 *target) {
    V_0066E378 launch_pos;
    V_0066E378 forward;
    V_0066E378 launch_velocity;
    V_0066E378 muzzle;
    V_0066E378 velocity;
    M_0066E378 joint_matrix;
    Mo_0066E378 aim_point;
    V_0066E378 aim_at;
    V_0066E378 target_velocity;
    s32 flags;
    u8 *shooter;
    void *sound_source;
    s32 target_index;
    f32 distance;

    target_index = -1;
    shooter = *(u8 **)(shot + 0x4C);
    sound_source = *(void **)(shooter + 0x450);
    qzero(&forward);
    forward.x = 1.0f;
    flags = 0x80000000;
    func_0038D000(&forward, &forward, shooter + 0x20);
    if (sound_source == 0) {
        return;
    }
    switch ((s16)*(u16 *)(shot + 0x34)) {
    case 5: {
        u8 *g = *(u8 **)(shooter + 0x2528);

        if (g == 0) {
            break;
        }
        func_003C2EC0(*(void **)(g + 0x2D0), 2, &joint_matrix);
        aim_point.pos = *(V_0066E378 *)(shot + 0x10);
        launch_pos = joint_matrix.r[3];
        aim_point.mat = joint_matrix;
        func_L39_005FE6A0(0, &launch_velocity, &launch_pos, &aim_point, &aim_point, 0.0f, 0.0f, 0.94000006f, 0.008f);
        *(u8 **)(shot + 0x28) = func_L39_0054D4B0(*(s32 *)(*(u8 **)(shooter + 0x2528) + 0x2D0), &launch_pos, &launch_velocity,
                                                  *(s32 *)(shot + 0x58), *(s32 *)(shooter + 0x2524), (s32)shooter);
        func_L39_005F33E0(0, 0, sound_source);
        break;
    }
    case 6: {
        u8 *g = *(u8 **)(shooter + 0x2528);
        u8 *q;
        u8 *r;

        if (g == 0) {
            break;
        }
        q = *(u8 **)(g + 0x2D8);
        if (q != 0) {
            target_index = *(s32 *)(q + 0x2544);
        }
        func_0038D000(&muzzle, &D_L39_0024ABF0[*(u8 *)(g + 0x2FE)], *(u8 **)(g + 0x2D0) + 0xC0);
        vec_add_ab(&muzzle, &muzzle, *(u8 **)(*(u8 **)(shooter + 0x2528) + 0x2D0) + 0x10);
        if (target != 0) {
            u8 *sz;
            u8 *t;
            u8 *x;

            distance = 0.1f;
            sz = func_00382348(target);
            if (sz != 0) {
                distance = *(f32 *)(sz + 0x10);
            }
            func_0038CE20(&aim_at, target + 0xE0, distance);
            vec_add_ba(&aim_at, target + 0x10, &aim_at);
            vec_sub_ab(&velocity, &aim_at, &muzzle);
            distance = func_0038CEA8(&velocity);
            qzero(&target_velocity);
            t = func_L39_0061D7B0(target);
            x = 0;
            if (t != 0 && !(t[3] & 0xF)) {
                x = t;
            }
            if (x != 0) {
                target_velocity = *(V_0066E378 *)(x + 0x140);
            } else if (*(s16 *)(target + 0xAA) == 0x107C) {
                target_velocity = *(V_0066E378 *)(func_L39_00668620(target) + 0x270);
            }
            if (0.0f < distance) {
                func_0038CE20(&target_velocity, &target_velocity, D_L39_0024AB3C / distance);
                func_0038CE20(&velocity, &velocity, (*(f32 *)(*(u8 **)(shooter + 0x2528) + 0x310) + 1.8000001f) / distance);
            } else {
                func_0038CE20(&target_velocity, &target_velocity, D_L39_0024AB3C);
                func_0038CE20(&velocity, &velocity, *(f32 *)(*(u8 **)(shooter + 0x2528) + 0x310) + 1.8000001f);
            }
            vec_add_ab(&velocity, &velocity, &target_velocity);
        } else {
            u8 *h = *(u8 **)(shooter + 0x2528);
            u8 *m = *(u8 **)(h + 0x2D0);

            func_00382760(&velocity, *(f32 *)(h + 0x310) + 1.8000001f, *(f32 *)(m + 0xF8), -(*(f32 *)(m + 0xF4) + 0.03f));
        }
        func_L39_005F33E0(3, 0, *(void **)(*(u8 **)(shooter + 0x2528) + 0x2D0));
        r = func_L07_003CAE10(&muzzle, &velocity, *(void **)(*(u8 **)(shooter + 0x2528) + 0x2D0), 1, &flags, target_index,
                              4.0f, D_L39_0024ABD4, *(u32 *)(shot + 0x58));
        *(u8 **)(shot + 0x28) = r;
        if (r != 0) {
            s32 n = D_L39_0024ABE0;

            *(s32 *)(r + 0x90) = *(s32 *)shooter;
            *(s32 *)(*(u8 **)(*(u8 **)(shot + 0x28) + 0x68) + 0x24) = (n * 5 + 2) / 6;
            *(f32 *)(*(u8 **)(*(u8 **)(shot + 0x28) + 0x68) + 0x28) = 1.0f / (f32)n;
        }
        *(u8 *)(*(u8 **)(shooter + 0x2528) + 0x2FE) ^= 1;
        break;
    }
    case 7: {
        u8 *g = *(u8 **)(shooter + 0x2528);
        u8 *q;
        u8 *r;

        if (g == 0) {
            break;
        }
        q = *(u8 **)(g + 0x2DC);
        if (q != 0) {
            target_index = *(s32 *)(q + 0x2544);
        }
        func_003C2F58(*(void **)(g + 0x2D0), *(u8 *)(g + 0x2FF) ? 0x12 : 0x11, &muzzle);
        if (target != 0) {
            u8 *sz;
            u8 *t;
            u8 *x;

            distance = 0.1f;
            sz = func_00382348(target);
            if (sz != 0) {
                distance = *(f32 *)(sz + 0x10);
            }
            func_0038CE20(&aim_at, target + 0xE0, distance);
            vec_add_ba(&aim_at, target + 0x10, &aim_at);
            vec_sub_ab(&velocity, &aim_at, &muzzle);
            distance = func_0038CEA8(&velocity);
            qzero(&target_velocity);
            t = func_L39_0061D7B0(target);
            x = 0;
            if (t != 0 && !(t[3] & 0xF)) {
                x = t;
            }
            if (x != 0) {
                target_velocity = *(V_0066E378 *)(x + 0x140);
            } else if (*(s16 *)(target + 0xAA) == 0x107C) {
                target_velocity = *(V_0066E378 *)(func_L39_00668620(target) + 0x270);
            }
            if (0.0f < distance) {
                func_0038CE20(&target_velocity, &target_velocity, D_L39_0024AB3C / distance);
                func_0038CE20(&velocity, &velocity, (*(f32 *)(*(u8 **)(shooter + 0x2528) + 0x310) + 1.8000001f) / distance);
            } else {
                func_0038CE20(&target_velocity, &target_velocity, D_L39_0024AB3C);
                func_0038CE20(&velocity, &velocity, *(f32 *)(*(u8 **)(shooter + 0x2528) + 0x310) + 1.8000001f);
            }
            vec_add_ab(&velocity, &velocity, &target_velocity);
        } else {
            velocity = *(V_0066E378 *)(shot + 0x10);
        }
        func_L39_005F33E0(3, 0, *(void **)(*(u8 **)(shooter + 0x2528) + 0x2D0));
        r = func_L07_003CAE10(&muzzle, &velocity, *(void **)(*(u8 **)(shooter + 0x2528) + 0x2D0), 1, &flags, target_index,
                              4.0f, D_L39_0024ABDC, *(u32 *)(shot + 0x58));
        *(u8 **)(shot + 0x28) = r;
        if (r != 0) {
            s32 n = D_L39_0024ABE4;

            *(s32 *)(r + 0x90) = *(s32 *)shooter;
            *(s32 *)(*(u8 **)(*(u8 **)(shot + 0x28) + 0x68) + 0x24) = (n * 5 + 2) / 6;
            *(f32 *)(*(u8 **)(*(u8 **)(shot + 0x28) + 0x68) + 0x28) = 1.0f / (f32)n;
        }
        *(u8 *)(*(u8 **)(shooter + 0x2528) + 0x2FF) ^= 1;
        break;
    }
    /* Kinds 8 and above hand the shot to the vehicle weapon routines. */
    case 8:
        if (*(u8 **)(shooter + 0x2528) != 0) {
            func_L39_00545740(*(void **)(*(u8 **)(shooter + 0x2528) + 0x2D0), shot + 0x10, *(s32 *)(shot + 0x58));
        }
        break;
    case 9:
        if (*(u8 **)(shooter + 0x2528) != 0) {
            func_L39_005455C8(*(void **)(*(u8 **)(shooter + 0x2528) + 0x2D0), shot + 0x10, *(s32 *)(shot + 0x58));
        }
        break;
    case 10:
    case 11:
        if (*(u8 **)(shooter + 0x2528) != 0) {
            func_L39_0052CE80(*(void **)(*(u8 **)(shooter + 0x2528) + 0x2D0), shot + 0x10, *(s32 *)(shot + 0x58),
                              (s16)*(u16 *)(shot + 0x34), *(s32 *)(shooter + 0x2548), *(s32 *)shooter);
        }
        break;
    }
}
/* localdecomp:end func_L39_0066E378 */

/* localdecomp:start func_L39_0066EAA8 */
#include "vu0.h"

typedef struct { u8 pad[0x20]; u8 b20; } Src_0066EAA8;
typedef struct { u8 pad[0x2524]; u8 *target; } OwnA_0066EAA8;
typedef struct { u8 pad[0x2D0]; u8 *target; } OwnB_0066EAA8;
typedef struct { u8 pad[0x1C]; u8 *target; } OwnC_0066EAA8;
typedef struct Node_0066EAA8 {
    u8 pad0[0x24];
    struct Node_0066EAA8 *next;
    Src_0066EAA8 *src;
    u8 pad2C[0x36 - 0x2C];
    s16 state;
    s32 timer;
    u8 pad3C[4];
    OwnA_0066EAA8 *ownA;
    OwnB_0066EAA8 *ownB;
    OwnC_0066EAA8 *ownC;
    u8 *moby;
    u8 pad50[0x64 - 0x50];
    s32 spawned;
} Node_0066EAA8;

extern Node_0066EAA8 *D_L39_0024CF7C;
extern Node_0066EAA8 *func_L39_0066DF98(Node_0066EAA8 *);

/* Updates every active shot event: counts down a local shot's lifetime, replays a remote one
   once, then waits for the projectile to disappear (or 251 frames) and frees the record. */
void func_L39_0066EAA8(void)
{
    Node_0066EAA8 *shot;
    vu0_v4 muzzle;
    vu0_v4 offset;
    u8 *target_moby;
    s32 value;
    long done = 3;

    shot = D_L39_0024CF7C;
    while (shot != 0) {
        switch (shot->state) {
        case 0:
            if (--shot->timer <= 0) {
                shot->state = 1;
            }
            shot = shot->next;
            break;
        case 1:
            if (shot->moby != 0) {
                value = shot->spawned;
                if (value == 0) {
                    muzzle = *(vu0_v4 *)(shot->moby + 0xA0);
                    func_0038CE20(&offset, shot->moby + 0x40, 0.5f);
                    vec_add_ab(&muzzle, &muzzle, &offset);
                    func_0038CE20(&offset, shot->moby + 0x20, 0.5f);
                    vec_add_ab(&muzzle, &muzzle, &offset);
                    target_moby = 0;
                    if (shot->ownA != 0) {
                        target_moby = shot->ownA->target;
                    }
                    if (shot->ownB != 0) {
                        target_moby = shot->ownB->target;
                    }
                    if (shot->ownC != 0) {
                        target_moby = shot->ownC->target;
                    }
                    func_L39_0066E378(&muzzle, (u8 *)shot, target_moby);
                }
                value = 2;
                shot->state = value;
            }
            shot = shot->next;
            break;
        case 2:
            if (++shot->timer >= 0xFB || shot->src == 0) {
                shot->state = done;
            } else if (shot->src->b20 == 0xFE) {
                shot->state = done;
            } else if (shot->src->b20 == 0xFD) {
                shot->state = done;
            }
            shot = shot->next;
            break;
        case 3:
            shot = func_L39_0066DF98(shot);
            break;
        }
    }
}
/* localdecomp:end func_L39_0066EAA8 */
