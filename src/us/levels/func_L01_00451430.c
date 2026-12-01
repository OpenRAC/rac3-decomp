/* NTSC-U counterpart of func_L01_00454728 (src/levels/shared/L01_00454728.c). */
#include "common.h"
/* localdecomp:start func_L01_00451430 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x11];
    u8 startAnimation;
    u8 pad12[2];
    u8 idleTicks;
    u8 endAnimation;
    u8 pad16[4];
    u8 mode;
    u8 contactAge;
    u8 pad1C[0x10];
    f32 damping;
    f32 probeRange;
    f32 probeOffset;
    u16 flags;
    u8 pad3A[2];
    f32 repel;
    f32 minimumHeight;
    u8 pad44[8];
    f32 acceleration;
    f32 fallAcceleration;
    f32 stopFrame;
    u8 pad58[8];
    f32 endFrame;
    f32 turnTarget;
    f32 turnRate;
    u8 pad6C[0xF];
    u8 finishFrame;
    s32 collisionId;
    vu0_v4 velocity;
    vu0_v4 rotation;
    u8 padA0[0x10];
    f32 groundSnap;
} MoveState_00454728;

typedef struct {
    u8 pad0[0x18];
    s32 obstacle;
    s32 kind;
    vu0_v4 hit;
    vu0_v4 corrected;
    vu0_v4 normal;
} Contact_00454728;

extern f32 func_003887A0(void *);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern void func_00388880(void *, void *, f32);
extern void func_003888C8(void *, void *, void *);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern s32 func_003D00C0(void);
extern u8 *func_L01_00301508(void *, s32, f32, f32);
extern f32 func_L01_004408C0_00451430(f32, f32);
extern void func_L01_00467288_00451430(void *, void *, s32, f32, f32);
extern f32 func_L01_00440978_00451430(void);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern s32 func_L01_00440848_00451430(s32);
extern s32 func_L01_00440878_00451430(s32, s32);
extern void func_L01_00465410(void *, void *, s32, s32);
extern f32 func_L01_00443298(void *);
extern void func_003886E8(void *, void *, f32);
extern f32 func_L01_00436500(void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 func_L01_00443080(f32, f32, f32, f32 *, f32 *);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern f32 func_L01_00445758(void *, void *, s32, f32, f32, f32, f32);
extern f32 func_00388A28(f32, f32);
extern void func_L01_00443648(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern f32 func_00388770(void *);
extern s32 func_L01_003F9498(void *, s32, void *, f32);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388730(void *, void *);
extern s32 func_L01_004736B8(s32, f32, void *, void *);
extern void func_00388BD0(void *, void *);
extern void func_00388EB8(void *, void *, void *);
extern void func_L01_00448F40(void *, void *);
extern s32 func_L01_0044AF40(void *, f32);

extern Contact_00454728 D_L01_001EAA80;

s32 func_L01_00451430(u8 *moby, MoveState_00454728 *state) {
    vu0_v4 candidate, origin, offset, end;
    union {
        vu0_v4 rotated[3];
        struct { vu0_v4 direction, adjustment, rayStart; } physics;
    } movement;
    vu0_v4 rayEnd;
    f32 speed, floor, root0, root1, finalSpeed;
    f32 distance;
    s32 result = 0;
    s32 contact;
    s32 snapped;
    s32 useHit;
    f32 response;

    if (state->mode == 0) state->velocity.z -= state->acceleration;
    else state->velocity.z -= state->fallAcceleration;
    speed = func_003887A0((&state->velocity));
    {
        f32 target = 0.0166666675f;
        if (state->mode >= 2) target = 0.0f;
        func_003BEBF8(&speed, target, state->damping);
    }
    func_00388880((&state->velocity), (&state->velocity), speed);
    contact = 0;

    qzero(&offset);
    offset.z = state->probeOffset;
    func_003888C8(&offset, &offset, (moby + 0xC0));
    vec_add_ab(&origin, &offset, ((vu0_v4 *)(moby + 0x10)));
    floor = func_003BE7F0(&origin, 0, 0, 0.5f);
    if (!func_003D00C0()) {
        contact = 1;
        if (state->contactAge == 0 && floor <= origin.z && origin.z + (&state->velocity)->z < floor) {
            state->contactAge = 1;
            if (*(s16 *)(moby + 0xAA) == 0x16AD || *(s16 *)(moby + 0xAA) == 0x160E) {
                s32 i, j;
                *(vu0_q *)&end = *(vu0_q *)((vu0_v4 *)(moby + 0x10));
                end.z = floor;
                func_L01_00301508(&end, 3, 3.25f, 1.025f);
                for (i = 0; i < 3; i++) {
                    movement.physics.direction.x = ((vu0_v4 *)(moby + 0x10))->x + func_L01_004408C0_00451430(-0.3f, 0.3f);
                    movement.physics.direction.y = ((vu0_v4 *)(moby + 0x10))->y + func_L01_004408C0_00451430(-0.3f, 0.3f);
                    movement.physics.direction.z = floor;
                    func_L01_00467288_00451430(&movement.physics.direction, &floor, -1, func_L01_004408C0_00451430(0.5f, 0.75f), 5250.0f);
                }
                for (j = 0; j < 16; j++) {
                    f32 angle = func_L01_00440978_00451430();
                    f32 scale = func_L01_004408C0_00451430(0.0f, 0.0500000045f);
                    s32 type, life;
                    movement.physics.direction.x = func_00388960(angle) * scale;
                    movement.physics.direction.y = func_00388978(angle) * scale;
                    movement.physics.direction.z = func_L01_004408C0_00451430(0.0500000045f, 0.13333334f);
                    movement.physics.adjustment.x = ((vu0_v4 *)(moby + 0x10))->x + movement.physics.direction.x * 8.0f;
                    movement.physics.adjustment.y = ((vu0_v4 *)(moby + 0x10))->y + movement.physics.direction.x * 8.0f;
                    movement.physics.adjustment.z = floor - func_L01_004408C0_00451430(0.0f, 0.2f);
                    type = func_L01_00440848_00451430(2);
                    life = func_L01_00440878_00451430(90, 120);
                    func_L01_00465410(&movement.physics.adjustment, &movement.physics.direction, type, life);
                }
            }
        }
        floor = func_L01_00443298(((vu0_v4 *)(moby + 0x10)));
    }

    if (state->contactAge != 0) {
        if (state->contactAge < 4) func_003886E8((&state->velocity), (&state->velocity), 0.9f);
        if (state->contactAge < 7) {
            state->contactAge++;
            state->fallAcceleration *= 0.95f;
        }
    }

    if (((vu0_v4 *)(moby + 0x10))->x < 2.0f || ((vu0_v4 *)(moby + 0x10))->x > 1021.0f || ((vu0_v4 *)(moby + 0x10))->y < 2.0f ||
        ((vu0_v4 *)(moby + 0x10))->y > 1021.0f || ((vu0_v4 *)(moby + 0x10))->z < 2.0f || ((vu0_v4 *)(moby + 0x10))->z > 1021.0f) {
        result = 1;
    }
    if (state->mode != 0 && ((vu0_v4 *)(moby + 0x10))->z < state->minimumHeight) {
        result |= 1;
    } else if (moby[0x43] != state->endAnimation && state->endFrame > 0.0f && state->stopFrame > 0.0f) {
        switch (state->mode) {
        case 0:
            distance = fabs_asm((&state->velocity)->z / state->acceleration);
            if (distance > 2.0f) {
                f32 rate = 2.0f * (state->stopFrame - func_L01_00436500(moby)) / distance;
                if (rate > 0.0f) func_003BEBF8((f32 *)(moby + 0x48), rate, 0.349999994f);
            }
            break;
        case 1:
            if (state->endFrame <= func_L01_00436500(moby)) {
                *(f32 *)(moby + 0x48) = 0.0f;
            } else if (state->endAnimation != 255 && (floor == 0.0f ||
                       floor < state->minimumHeight || ((vu0_v4 *)(moby + 0x10))->z - floor > 10.0f)) {
                if (moby[0x43] != state->endAnimation) {
                    func_003BE4F0(moby, state->endAnimation, 0, 5);
                }
                if (state->fallAcceleration > 0.00416666688f) state->fallAcceleration = 0.00416666688f;
            } else {
                f32 acceleration = state->fallAcceleration * -0.5f;
                f32 time = 60.0f;
                f32 rate;
                if (func_L01_00443080(acceleration, (&state->velocity)->z - acceleration, ((vu0_v4 *)(moby + 0x10))->z - floor,
                                       &root0, &root1) > 0 && root0 > 0.0f && root0 < time) {
                    time = root0;
                }
                if (time < 0.0001f) time = 0.0001f;
                rate = 2.0f * (state->endFrame - func_L01_00436500(moby)) / time;
                if (rate > 2.0f) rate = 2.0f;
                else if (rate < 0.0f) rate = 0.0f;
                func_003BEBF8((f32 *)(moby + 0x48), rate, 0.349999994f);
            }
            break;
        case 2:
            *(vu0_q *)&end = *(vu0_q *)((vu0_v4 *)(moby + 0x10));
            *(vu0_q *)&movement.physics.direction = *(vu0_q *)((vu0_v4 *)(moby + 0x10));
            *(f32 *)(moby + 0x48) = 1.0f;
            movement.physics.direction.z -= 1.0f;
            end.z += 0.2f;
            if (!func_003CE740(&end, &movement.physics.direction, 2, moby, 0)) state->mode = 1;
            break;
        }
    }
    useHit = 0;
    snapped = 0;
    func_L01_00445758(((f32 *)(moby + 0xF8)), &state->turnRate, 0, state->turnTarget, 0.0139626348f, 0.00349065871f, 3.14f);
    vec_add_ba(((vu0_v4 *)(moby + 0x10)), ((vu0_v4 *)(moby + 0x10)), (&state->velocity));
    vec_add_ab(&candidate, &origin, (&state->velocity));
    {
        f32 ground = func_003BE7F0(((vu0_v4 *)(moby + 0x10)), 0, 0, 0.5f);
        if (!(state->flags & 3)) {
            if (ground > 0.0f && (*(u16 *)(moby + 0x34) & 0x20)) {
                u8 *data = *(u8 **)(*(u8 **)(moby + 0x68) + 0x1C);
                if (data != 0 && *(f32 *)(data + 0x10) <
                    func_00388A28(D_L01_001EAA80.normal.z, func_003887A0(&D_L01_001EAA80.normal))) {
                    ((vu0_v4 *)(moby + 0x10))->x = origin.x;
                    ((vu0_v4 *)(moby + 0x10))->y = origin.y;
                    if (((vu0_v4 *)(moby + 0x10))->z < floor) ((vu0_v4 *)(moby + 0x10))->z = floor;
                    *(vu0_q *)&candidate = *(vu0_q *)((vu0_v4 *)(moby + 0x10));
                    (&state->velocity)->x = 0.0f;
                    (&state->velocity)->y = 0.0f;
                    snapped = 1;
                }
            }
            if (state->groundSnap > 0.0f && !contact && !snapped && state->groundSnap < floor - ground) {
                ((vu0_v4 *)(moby + 0x10))->x = origin.x;
                ((vu0_v4 *)(moby + 0x10))->y = origin.y;
                if (((vu0_v4 *)(moby + 0x10))->z < floor) ((vu0_v4 *)(moby + 0x10))->z = floor;
                *(vu0_q *)&candidate = *(vu0_q *)((vu0_v4 *)(moby + 0x10));
                (&state->velocity)->x = 0.0f;
                (&state->velocity)->y = 0.0f;
            }
        }
    }
    func_003886E8(&end, (&state->velocity), 3.0f);
    vec_add_ab(&end, &end, &candidate);
    func_L01_00443648(moby, &end, 0x8000000, state->probeRange, 1.0f, 1.0f, 0, 1, 0);
    if (state->probeRange < func_00388770((&state->velocity)) && func_003CE740(&origin, &candidate, 0x24, moby, 0)) {
        *(vu0_q *)&candidate = *(vu0_q *)&D_L01_001EAA80.hit;
    }
    if (!func_L01_003F9498(&candidate, 0x24, moby, state->probeRange)) {
        s32 hit = func_003CE740(&candidate, ((vu0_v4 *)(moby + 0x10)), 0x24, moby, 0);
        useHit = 1;
        if (!hit) goto afterCollision;
    }
    result |= 4;
    if (useHit) {
        *(vu0_q *)((vu0_v4 *)(moby + 0x10)) = *(vu0_q *)&D_L01_001EAA80.hit;
    } else {
        vec_sub_ba(((vu0_v4 *)(moby + 0x10)), &D_L01_001EAA80.corrected, &offset);
    }

    response = 1.0f;
    func_00388830(&movement.physics.direction, &D_L01_001EAA80.normal, response);
    if (movement.physics.direction.z >= 0.707f) {
        f32 dot = func_00388730((&state->velocity), &movement.physics.direction);
        if (dot < 0.0f) {
            if (D_L01_001EAA80.obstacle == 0 || D_L01_001EAA80.kind > 0) {
                *(vu0_q *)&movement.physics.rayStart = *(vu0_q *)((vu0_v4 *)(moby + 0x10));
                *(vu0_q *)&rayEnd = *(vu0_q *)((vu0_v4 *)(moby + 0x10));
                movement.physics.rayStart.z += 0.2f;
                rayEnd.z -= 2.0f;
                if (func_003CE740(&movement.physics.rayStart, &rayEnd, 2, moby, 0)) state->mode = 2;
            }
            func_00388830(&movement.physics.adjustment, &movement.physics.direction, dot);
            vec_sub_ab((&state->velocity), (&state->velocity), &movement.physics.adjustment);
            if (state->mode == 2) {
                if (D_L01_001EAA80.obstacle != 0 && D_L01_001EAA80.kind < 0) result |= state->flags & 1;
                finalSpeed = func_00388770((&state->velocity));
                func_003BEBF8(&finalSpeed, 0.0f, state->fallAcceleration);
                func_00388830((&state->velocity), (&state->velocity), finalSpeed);
            }
        }
    } else {
        f32 dot = func_00388730((&state->velocity), &movement.physics.direction);
        if (dot < 0.0f) {
            dot = dot * -(state->repel + response);
            func_00388830(&movement.physics.adjustment, &movement.physics.direction, dot);
            vec_add_ab((&state->velocity), (&state->velocity), &movement.physics.adjustment);
        }
    }

afterCollision:
    if (state->collisionId != -1) {
        func_L01_004736B8(state->collisionId, state->probeRange, ((vu0_v4 *)(moby + 0x10)), ((vu0_v4 *)(moby + 0x10)));
    }
    if (state->mode == 0 && (&state->velocity)->z < 0.0f) {
        state->mode = 1;
    } else if (state->flags & 2) {
        if ((result & 4) && (&state->velocity)->z <= 0.0f) result |= 1;
        if (*(u16 *)(moby + 0x34) & 0x100) {
            func_00388BD0(movement.rotated, &state->rotation);
            func_00388EB8((moby + 0xC0), (moby + 0xC0), movement.rotated);
        } else {
            func_L01_00448F40(moby + 0xF0, &state->rotation);
            func_00388BD0((moby + 0xC0), moby + 0xF0);
        }
        qzero(&movement.physics.direction);
        movement.physics.direction.z = state->probeOffset;
        func_003888C8(&movement.physics.direction, &movement.physics.direction, (moby + 0xC0));
        vec_sub_ba(&movement.physics.adjustment, &offset, &movement.physics.direction);
        vec_add_ba(((vu0_v4 *)(moby + 0x10)), ((vu0_v4 *)(moby + 0x10)), &movement.physics.adjustment);
    } else if ((!contact && state->finishFrame != 255 && moby[0x43] == state->startAnimation &&
                func_L01_0044AF40(moby, (f32)state->finishFrame))) {
        result |= (state->flags & 1) ? 3 : 2;
    } else if (((moby[0x60] & 2) && moby[0x43] != state->endAnimation)) {
        result |= (state->flags & 1) ? 3 : 2;
    } else if ((state->mode == 2 && moby[0x43] == state->endAnimation)) {
        result |= (state->flags & 1) ? 3 : 2;
    }
    if (speed < 0.0183333345f && state->stopFrame != -1.0f) {
        if (++state->idleTicks >= 60) {
            state->idleTicks = 60;
            result |= (state->flags & 1) ? 3 : 2;
        }
    } else {
        state->idleTicks = 0;
    }

    return result;
}
/* localdecomp:end func_L01_00451430 */
