#include "common.h"

typedef int u128_452E70 __attribute__((mode(TI)));
typedef struct Obj_452E70 {
    u8 pad0[16];
    u128_452E70 q10;
    u8 pad20[16];
    u8 b30;
    u8 b31;
    u16 h32;
    u8 pad34[4];
    unsigned long d38;
    u8 pad40[120];
    struct Obj_452E70 *pB8;
    u8 padBC[52];
    u128_452E70 qF0;
} Obj_452E70;
typedef struct { u8 pad[190]; u8 flags; } S452;
typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    u8 pad18[0xAA - 0x18];
    s16 h170;
    u8 padAC[0xF8 - 0xAC];
    f32 f248;
} M_453408;
typedef struct {
    u8 pad0[0x2F];
    u8 b47;
} V_453408;

typedef struct {
    u8 pad0[0x10];
    s16 n10;
    s16 n12;
    s16 n14;
    s16 n16;
    u8 pad18[4];
    s32 *list1C;
    s32 *list20;
    s32 *list24;
    s32 *list28;
} Rec_00456500;

/* localdecomp:start func_L01_00454728 */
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

extern f32 func_0038CED8(void *);
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_0038CFB8(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern s32 func_003D5630(void);
extern u8 *func_L01_003016B0(void *, s32, f32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_0046A938(void *, void *, s32, f32, f32);
extern f32 func_00382538(void);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern void func_L01_00468A68(void *, void *, s32, s32);
extern f32 func_L01_004463D0(void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_L01_004395E0(void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_L01_004461B8(f32, f32, f32, f32 *, f32 *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);
extern f32 func_0038D160(f32, f32);
extern void func_L01_00446780(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern f32 func_0038CEA8(void *);
extern s32 func_L01_003FB640(void *, s32, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern s32 func_L01_00476F10(s32, f32, void *, void *);
extern void func_0038D308(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_L01_0044C1B8(void *, void *);
extern s32 func_L01_0044E1B8(void *, f32);

extern Contact_00454728 D_L01_001EAA00_00454728;

/* Moves a knocked-back moby one frame on an ordinary level: gravity, ground and wall collision,
   bouncing, turning and animation speed, with a splash by some classes on a surface of material
   0 (probably water). Returns flags: 1 left the world or died, 2 the motion has finished, 4 it
   hit something. */
s32 func_L01_00454728(u8 *moby, MoveState_00454728 *state) {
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
    speed = func_0038CED8((&state->velocity));
    {
        f32 target = 0.0200000014f;
        if (state->mode >= 2) target = 0.0f;
        func_003C4138(&speed, target, state->damping);
    }
    func_0038CFB8((&state->velocity), (&state->velocity), speed);
    contact = 0;

    qzero(&offset);
    offset.z = state->probeOffset;
    func_0038D000(&offset, &offset, (moby + 0xC0));
    vec_add_ab(&origin, &offset, ((vu0_v4 *)(moby + 0x10)));
    floor = func_003C3D30(&origin, 0, 0, 0.5f);
    if (!func_003D5630()) {
        contact = 1;
        if (state->contactAge == 0 && floor <= origin.z && origin.z + (&state->velocity)->z < floor) {
            state->contactAge = 1;
            if (*(s16 *)(moby + 0xAA) == 0x16AD || *(s16 *)(moby + 0xAA) == 0x160E) {
                s32 i, j;
                *(vu0_q *)&end = *(vu0_q *)((vu0_v4 *)(moby + 0x10));
                end.z = floor;
                func_L01_003016B0(&end, 3, 3.25f, 1.025f);
                for (i = 0; i < 3; i++) {
                    movement.physics.direction.x = ((vu0_v4 *)(moby + 0x10))->x + func_003824E0(-0.3f, 0.3f);
                    movement.physics.direction.y = ((vu0_v4 *)(moby + 0x10))->y + func_003824E0(-0.3f, 0.3f);
                    movement.physics.direction.z = floor;
                    func_L01_0046A938(&movement.physics.direction, &floor, -1, func_003824E0(0.5f, 0.75f), 5250.0f);
                }
                for (j = 0; j < 16; j++) {
                    f32 angle = func_00382538();
                    f32 scale = func_003824E0(0.0f, 0.0600000024f);
                    s32 type, life;
                    movement.physics.direction.x = func_0038D098(angle) * scale;
                    movement.physics.direction.y = func_0038D0B0(angle) * scale;
                    movement.physics.direction.z = func_003824E0(0.0600000024f, 0.1600000113f);
                    movement.physics.adjustment.x = ((vu0_v4 *)(moby + 0x10))->x + movement.physics.direction.x * 8.0f;
                    movement.physics.adjustment.y = ((vu0_v4 *)(moby + 0x10))->y + movement.physics.direction.x * 8.0f;
                    movement.physics.adjustment.z = floor - func_003824E0(0.0f, 0.2f);
                    type = func_00382468(2);
                    life = func_00382498(90, 120);
                    func_L01_00468A68(&movement.physics.adjustment, &movement.physics.direction, type, life);
                }
            }
        }
        floor = func_L01_004463D0(((vu0_v4 *)(moby + 0x10)));
    }

    if (state->contactAge != 0) {
        if (state->contactAge < 4) func_0038CE20((&state->velocity), (&state->velocity), 0.9f);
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
                f32 rate = 2.0f * (state->stopFrame - func_L01_004395E0(moby)) / distance;
                if (rate > 0.0f) func_003C4138((f32 *)(moby + 0x48), rate, 0.4200000167f);
            }
            break;
        case 1:
            if (state->endFrame <= func_L01_004395E0(moby)) {
                *(f32 *)(moby + 0x48) = 0.0f;
            } else if (state->endAnimation != 255 && (floor == 0.0f ||
                       floor < state->minimumHeight || ((vu0_v4 *)(moby + 0x10))->z - floor > 10.0f)) {
                if (moby[0x43] != state->endAnimation) {
                    func_003C3A10(moby, state->endAnimation, 0, 4);
                }
                if (state->fallAcceleration > 0.006f) state->fallAcceleration = 0.006f;
            } else {
                f32 acceleration = state->fallAcceleration * -0.5f;
                f32 time = 60.0f;
                f32 rate;
                if (func_L01_004461B8(acceleration, (&state->velocity)->z - acceleration, ((vu0_v4 *)(moby + 0x10))->z - floor,
                                       &root0, &root1) > 0 && root0 > 0.0f && root0 < time) {
                    time = root0;
                }
                if (time < 0.0001f) time = 0.0001f;
                rate = 2.0f * (state->endFrame - func_L01_004395E0(moby)) / time;
                if (rate > 2.0f) rate = 2.0f;
                else if (rate < 0.0f) rate = 0.0f;
                func_003C4138((f32 *)(moby + 0x48), rate, 0.4200000167f);
            }
            break;
        case 2:
            *(vu0_q *)&end = *(vu0_q *)((vu0_v4 *)(moby + 0x10));
            *(vu0_q *)&movement.physics.direction = *(vu0_q *)((vu0_v4 *)(moby + 0x10));
            *(f32 *)(moby + 0x48) = 1.0f;
            movement.physics.direction.z -= 1.0f;
            end.z += 0.2f;
            if (!func_003D3CB0(&end, &movement.physics.direction, 2, moby, 0)) state->mode = 1;
            break;
        }
    }
    useHit = 0;
    snapped = 0;
    func_L01_00448890(((f32 *)(moby + 0xF8)), &state->turnRate, 0, state->turnTarget, 0.02010619454f, 0.005026548635f, 3.14f);
    vec_add_ba(((vu0_v4 *)(moby + 0x10)), ((vu0_v4 *)(moby + 0x10)), (&state->velocity));
    vec_add_ab(&candidate, &origin, (&state->velocity));
    {
        f32 ground = func_003C3D30(((vu0_v4 *)(moby + 0x10)), 0, 0, 0.5f);
        if (!(state->flags & 3)) {
            if (ground > 0.0f && (*(u16 *)(moby + 0x34) & 0x20)) {
                u8 *data = *(u8 **)(*(u8 **)(moby + 0x68) + 0x1C);
                if (data != 0 && *(f32 *)(data + 0x10) <
                    func_0038D160(D_L01_001EAA00_00454728.normal.z, func_0038CED8(&D_L01_001EAA00_00454728.normal))) {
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
    func_0038CE20(&end, (&state->velocity), 3.0f);
    vec_add_ab(&end, &end, &candidate);
    func_L01_00446780(moby, &end, 0x8000000, state->probeRange, 1.0f, 1.0f, 0, 1, 0);
    if (state->probeRange < func_0038CEA8((&state->velocity)) && func_003D3CB0(&origin, &candidate, 0x24, moby, 0)) {
        *(vu0_q *)&candidate = *(vu0_q *)&D_L01_001EAA00_00454728.hit;
    }
    if (!func_L01_003FB640(&candidate, 0x24, moby, state->probeRange)) {
        s32 hit = func_003D3CB0(&candidate, ((vu0_v4 *)(moby + 0x10)), 0x24, moby, 0);
        useHit = 1;
        if (!hit) goto afterCollision;
    }
    result |= 4;
    if (useHit) {
        *(vu0_q *)((vu0_v4 *)(moby + 0x10)) = *(vu0_q *)&D_L01_001EAA00_00454728.hit;
    } else {
        vec_sub_ba(((vu0_v4 *)(moby + 0x10)), &D_L01_001EAA00_00454728.corrected, &offset);
    }

    response = 1.0f;
    func_0038CF68(&movement.physics.direction, &D_L01_001EAA00_00454728.normal, response);
    if (movement.physics.direction.z >= 0.707f) {
        f32 dot = func_0038CE68((&state->velocity), &movement.physics.direction);
        if (dot < 0.0f) {
            if (D_L01_001EAA00_00454728.obstacle == 0 || D_L01_001EAA00_00454728.kind > 0) {
                *(vu0_q *)&movement.physics.rayStart = *(vu0_q *)((vu0_v4 *)(moby + 0x10));
                *(vu0_q *)&rayEnd = *(vu0_q *)((vu0_v4 *)(moby + 0x10));
                movement.physics.rayStart.z += 0.2f;
                rayEnd.z -= 2.0f;
                if (func_003D3CB0(&movement.physics.rayStart, &rayEnd, 2, moby, 0)) state->mode = 2;
            }
            func_0038CF68(&movement.physics.adjustment, &movement.physics.direction, dot);
            vec_sub_ab((&state->velocity), (&state->velocity), &movement.physics.adjustment);
            if (state->mode == 2) {
                if (D_L01_001EAA00_00454728.obstacle != 0 && D_L01_001EAA00_00454728.kind < 0) result |= state->flags & 1;
                finalSpeed = func_0038CEA8((&state->velocity));
                func_003C4138(&finalSpeed, 0.0f, state->fallAcceleration);
                func_0038CF68((&state->velocity), (&state->velocity), finalSpeed);
            }
        }
    } else {
        f32 dot = func_0038CE68((&state->velocity), &movement.physics.direction);
        if (dot < 0.0f) {
            dot = dot * -(state->repel + response);
            func_0038CF68(&movement.physics.adjustment, &movement.physics.direction, dot);
            vec_add_ab((&state->velocity), (&state->velocity), &movement.physics.adjustment);
        }
    }

afterCollision:
    if (state->collisionId != -1) {
        func_L01_00476F10(state->collisionId, state->probeRange, ((vu0_v4 *)(moby + 0x10)), ((vu0_v4 *)(moby + 0x10)));
    }
    if (state->mode == 0 && (&state->velocity)->z < 0.0f) {
        state->mode = 1;
    } else if (state->flags & 2) {
        if ((result & 4) && (&state->velocity)->z <= 0.0f) result |= 1;
        if (*(u16 *)(moby + 0x34) & 0x100) {
            func_0038D308(movement.rotated, &state->rotation);
            func_0038D5F0((moby + 0xC0), (moby + 0xC0), movement.rotated);
        } else {
            func_L01_0044C1B8(moby + 0xF0, &state->rotation);
            func_0038D308((moby + 0xC0), moby + 0xF0);
        }
        qzero(&movement.physics.direction);
        movement.physics.direction.z = state->probeOffset;
        func_0038D000(&movement.physics.direction, &movement.physics.direction, (moby + 0xC0));
        vec_sub_ba(&movement.physics.adjustment, &offset, &movement.physics.direction);
        vec_add_ba(((vu0_v4 *)(moby + 0x10)), ((vu0_v4 *)(moby + 0x10)), &movement.physics.adjustment);
    } else if ((!contact && state->finishFrame != 255 && moby[0x43] == state->startAnimation &&
                func_L01_0044E1B8(moby, (f32)state->finishFrame))) {
        result |= (state->flags & 1) ? 3 : 2;
    } else if (((moby[0x60] & 2) && moby[0x43] != state->endAnimation)) {
        result |= (state->flags & 1) ? 3 : 2;
    } else if ((state->mode == 2 && moby[0x43] == state->endAnimation)) {
        result |= (state->flags & 1) ? 3 : 2;
    }
    if (speed < 0.02200000174f && state->stopFrame != -1.0f) {
        if (++state->idleTicks >= 50) {
            state->idleTicks = 50;
            result |= (state->flags & 1) ? 3 : 2;
        }
    } else {
        state->idleTicks = 0;
    }
    
    return result;
}
/* localdecomp:end func_L01_00454728 */

/* localdecomp:start func_L01_00455550 */
/* declared by func_L01_00454728's C before it went back to INCLUDE_ASM */
extern f32 func_003C4138(f32 *, f32, f32);
extern f32 func_L01_004395E0(void *);
extern s32 func_L01_004461B8(f32, f32, f32, f32 *, f32 *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);
extern void func_L01_00446780(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern f32 func_0038CEA8(void *);
extern s32 func_L01_003FB640(void *, s32, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_0038D308(void *, void *);
extern void func_0038D5F0(void *, void *, void *);

typedef struct {
    u8 pad0[0x1A];
    u8 mode;
    u8 pad1B[0x11];
    f32 boundarySpeed;
    f32 probeRange;
    f32 probeOffset;
    u16 flags;
    u8 pad3A[2];
    f32 slideSpeed;
    f32 minimumHeight;
    u8 pad44[8];
    f32 speed;
    f32 slopeSpeed;
    f32 maxAnimation;
    u8 pad58[8];
    f32 animationThreshold;
    f32 turnTarget;
    f32 turnRate;
    u8 pad6C[0x14];
    vu0_v4 velocity;
} MoveState_00455550;

extern void func_003C5180(void *, void *, s32);
extern void func_L01_004515D8(void *, void *, s32);
extern f32 func_L01_004513A8(void *, s32, s32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00451388(void *, void *, void *, f32);
extern f32 func_003C4138(f32 *, f32, f32);
extern f32 func_L01_00451580(void *);
extern f32 func_L01_004395E0(void *);
extern s32 func_L01_004461B8(f32, f32, f32, f32 *, f32 *);
extern void func_L01_0044E130(void *, s32 *);
extern f32 func_L01_00451700(void *, void *, s32);
extern f32 func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);
extern void func_0038D308(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_L01_00446780(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_L01_003FB640(void *, s32, void *, f32);
typedef struct {
    u8 pad0[0x18];
    s32 obstacle;
    s32 kind;
    vu0_v4 hit;
    vu0_v4 corrected;
    vu0_v4 normal;
} Contact_00455550;
extern Contact_00455550 D_L01_001EAA00;

/* The same knockback frame for levels with their own gravity, working along the local down
   direction. Returns the same kind of flags. */
s32 func_L01_00455550(u8 *moby, MoveState_00455550 *state) {
    vu0_v4 probeEnd, start, normal, tangent, direction, slide;
    union {
        vu0_v4 rotation[3];
        struct { vu0_v4 turn, slopeAdjustment, rayStart; } vector;
    } transform;
    vu0_v4 rayEnd;
    f32 speed, root0, root1, zero, finalSpeed;
    f32 length, impact, projected;
    s32 result = 0;
    s32 useHit;

    func_003C5180(((vu0_v4 *)(moby + 0x10)), &normal, 0);
    func_L01_004515D8(moby + 0xC0, &normal, 0);
    impact = func_L01_004513A8(((vu0_v4 *)(moby + 0x10)), 0, 0);
    projected = -func_0038CE68((&state->velocity), &normal);

    if (state->mode == 0) {
        func_L01_00451388(moby, (&state->velocity), (&state->velocity), state->speed);
        length = state->speed * func_0038CEA8(&normal);
    } else {
        func_L01_00451388(moby, (&state->velocity), (&state->velocity), state->slopeSpeed);
        length = state->slopeSpeed * func_0038CEA8(&normal);
    }

    *(vu0_q *)&start = *(vu0_q *)(moby + 0x10);
    func_L01_00451388(moby, &start, &start, -state->probeOffset);
    func_0038CF68(&tangent, &normal, -projected);
    vec_sub_ab((&state->velocity), (&state->velocity), &tangent);
    speed = func_0038CEA8((&state->velocity));
    {
        f32 target = 0.04000000283f;
        if (state->mode >= 2) target = 0.0f;
        func_003C4138(&speed, target, state->boundarySpeed);
    }
    func_0038CF68((&state->velocity), (&state->velocity), speed);
    vec_add_ab((&state->velocity), (&state->velocity), &tangent);

    if (*(f32 *)(moby + 0x10) < 2.0f || *(f32 *)(moby + 0x10) > 1021.0f || *(f32 *)(moby + 0x14) < 2.0f || *(f32 *)(moby + 0x14) > 1021.0f ||
        *(f32 *)(moby + 0x18) < 2.0f || *(f32 *)(moby + 0x18) > 1021.0f) {
        result = 1;
    }
    if (state->mode != 0 && func_L01_00451580(((vu0_v4 *)(moby + 0x10))) < state->minimumHeight) {
        result |= 1;
    }

    if (state->animationThreshold > 0.0f && state->maxAnimation > 0.0f) {
        switch (state->mode) {
        case 0:
            {
            f32 distance = fabs_asm(projected / length);
            if (distance > 2.0f) {
                f32 speed = 2.0f * (state->maxAnimation - func_L01_004395E0(moby)) / distance;
                if (speed > 0.0f) func_003C4138((f32 *)(moby + 0x48), speed, 0.1200000048f);
            }
            }
            break;
        case 1:
            if (state->animationThreshold <= func_L01_004395E0(moby)) {
                *(f32 *)(moby + 0x48) = 0.0f;
            } else {
                f32 acceleration = length * -0.5f;
                f32 speed;
                length = 60.0f;
                if (func_L01_004461B8(acceleration, projected - acceleration, impact, &root0, &root1) > 0 &&
                    root0 > 0.0f && root0 < length) {
                    length = root0;
                }
                if (length < 0.0001f) length = 0.0001f;
                speed = 2.0f * (state->animationThreshold - func_L01_004395E0(moby)) / length;
                if (speed > 2.0f) speed = 2.0f;
                else if (speed < 0.0f) speed = 0.0f;
                func_003C4138((f32 *)(moby + 0x48), speed, 0.1200000048f);
            }
            break;
        case 2:
            *(f32 *)(moby + 0x48) = 1.0f;
            func_0038CF68(&direction, &normal, -0.2f);
            vec_add_ba(&direction, &direction, ((vu0_v4 *)(moby + 0x10)));
            func_0038CF68(&slide, &normal, 1.0f);
            vec_add_ab(&slide, &slide, ((vu0_v4 *)(moby + 0x10)));
            if (!func_003D3CB0(&direction, &slide, 2, moby, 0)) state->mode = 1;
            break;
        }
    }

    func_L01_0044E130(&direction, (s32 *)&state->turnTarget);
    {
        f32 yaw = func_L01_00451700(moby, &direction, 0);
        zero = 0.0f;
        func_L01_00448890(&zero, &state->turnRate, 0, yaw, 0.02010619454f, 0.005026548635f, 3.14159274f);
    }
    qzero(&slide);
    slide.z = state->turnRate;
    func_0038D308(transform.rotation, &slide);
    func_0038D5F0(moby + 0xC0, moby + 0xC0, transform.rotation);

    vec_add_ab(((vu0_v4 *)(moby + 0x10)), ((vu0_v4 *)(moby + 0x10)), (&state->velocity));
    vec_add_ab(&probeEnd, &start, (&state->velocity));
    vec_add_ab(&direction, &probeEnd, (&state->velocity));
    func_L01_00446780(moby, &direction, 0x8000000, state->probeRange, 1.0f, 1.0f, 0, 1, 0);

    if (state->probeRange < func_0038CEA8((&state->velocity)) && func_003D3CB0(&start, &probeEnd, 0x24, moby, 0)) {
        *(vu0_q *)&probeEnd = *(vu0_q *)&D_L01_001EAA00.hit;
    }

    {
        s32 missed = func_L01_003FB640(&probeEnd, 0x24, moby, state->probeRange);
        useHit = 0;
        if (!missed) {
            if (!func_003D3CB0(&probeEnd, ((vu0_v4 *)(moby + 0x10)), 0x24, moby, 0)) goto finish;
            useHit = 1;
        }
    }
    result |= 4;
    if (useHit) {
        *(vu0_q *)(moby + 0x10) = *(vu0_q *)&D_L01_001EAA00.hit;
    } else {
        *(vu0_q *)(moby + 0x10) = *(vu0_q *)&D_L01_001EAA00.corrected;
        func_0038CF68(&transform.vector.turn, &normal, state->probeOffset);
        vec_add_ab(((vu0_v4 *)(moby + 0x10)), ((vu0_v4 *)(moby + 0x10)), &transform.vector.turn);
    }

    length = 1.0f;
    func_0038CF68(&slide, &D_L01_001EAA00.normal, length);
    if (func_0038CE68(&slide, &normal) <= -0.707f) {
        f32 dot = func_0038CE68((&state->velocity), &slide);
        if (dot < 0.0f) {
            if (D_L01_001EAA00.obstacle == 0 || D_L01_001EAA00.kind > 0) {
                func_0038CF68(&transform.vector.rayStart, moby + 0xE0, 0.2f);
                func_0038CF68(&rayEnd, moby + 0xE0, -2.0f);
                vec_add_ba(&transform.vector.rayStart, &transform.vector.rayStart, ((vu0_v4 *)(moby + 0x10)));
                vec_add_ba(&rayEnd, &rayEnd, ((vu0_v4 *)(moby + 0x10)));
                if (func_003D3CB0(&transform.vector.rayStart, &rayEnd, 2, moby, 0)) state->mode = 2;
            }
            func_0038CF68(&transform.vector.slopeAdjustment, &slide, dot);
            vec_sub_ab((&state->velocity), (&state->velocity), &transform.vector.slopeAdjustment);
            if (state->mode == 2) {
                finalSpeed = func_0038CEA8((&state->velocity));
                func_003C4138(&finalSpeed, 0.0f, state->slopeSpeed);
                func_0038CF68((&state->velocity), (&state->velocity), finalSpeed);
            }
        }
    } else {
        f32 dot = func_0038CE68((&state->velocity), &slide);
        if (dot < 0.0f) {
            dot = dot * -(state->slideSpeed + length);
            func_0038CF68(&transform.vector.slopeAdjustment, &slide, dot);
            vec_add_ab((&state->velocity), (&state->velocity), &transform.vector.slopeAdjustment);
        }
    }

finish:
    if (state->mode == 0 && projected < 0.0f) {
        state->mode = 1;
    } else if (state->flags & 2) {
        if ((result & 4) && projected <= 0.0f) result |= 1;
    } else if (moby[0x60] & 2) {
        result |= (state->flags & 1) ? 1 : 2;
    }
    return result;
}
/* localdecomp:end func_L01_00455550 */

/* localdecomp:start func_L01_00455E18 */
/* declared by func_L01_00454728's C before it went back to INCLUDE_ASM */
extern f32 func_003824E0(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
typedef struct { u8 thresholds[16]; f32 previous; } Breaks_00455E18;
typedef struct { f32 value; s16 maximum; } Health_00455E18;
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) Vec_00455E18;
typedef struct { u8 pad[0x158]; f32 yaw; } Camera_00455E18;
extern Camera_00455E18 D_L01_001E2880;
extern u8 D_L01_002FFF00[];
extern f32 D_L01_001D7CB0;
__asm__(".extern D_L01_001D7CB0, 4");
/* Breaks bangles off a moby as its health falls, throwing each as a piece. On first use it marks
   which bangles can break from the health thresholds. Returns 1 if any broke. */
s32 func_L01_00455E18(u8 *moby, Breaks_00455E18 *state, Health_00455E18 *health) {
    extern void func_L01_00439880(u8 *, s32 *, s32 *);
    extern f32 func_L01_00443A18(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern u8 *func_L01_003F79D8(u8 *, s32, s32, s32, void *, void *, Vec_00455E18 *, s32, f32, f32, s32, s32, s32);
    extern void func_003A5348(s32, s32, s32);
    Vec_00455E18 velocity;
    s32 mask, unused;
    s32 result = 0;
    if (state->previous == 0.0f && health->value != 0.0f) {
        s32 i;
        f32 v;
        u8 threshold;
        func_L01_00439880(moby, &mask, &unused);
        v = health->value;
        if (v < 0.0f) v = 0.0f;
        threshold = (s32)(v / health->maximum * 255.0f);
        for (i = 0; i < 15; i++) {
            s32 bit = 1 << i;
            if ((bit & mask) && state->thresholds[i] && state->thresholds[i] < threshold) {
                *(u16 *)(moby + 0x7C) |= bit;
            }
        }
    }
    if (health->value < state->previous) {
        s32 i, bit;
        f32 v;
        u8 threshold;
        v = health->value;
        if (v < 0.0f) v = 0.0f;
        threshold = (s32)(v / health->maximum * 255.0f);
        for (bit = 1, i = 0; i < 15; i++, bit <<= 1) {
            if ((*(u16 *)(moby + 0x7C) & bit) && threshold < state->thresholds[i]) {
                f32 angle, speed;
                u8 *piece;
                angle = func_0038DAB8(func_L01_00443A18(90.0f, 120.0f) * 0.0174532924f, D_L01_001E2880.yaw);
                speed = func_003824E0(2.0f, 4.0f) * 0.0200000014f;
                velocity.x = func_0038D098(angle) * speed;
                velocity.y = func_0038D0B0(angle) * speed;
                velocity.z = 0.0f;
                velocity.z = func_003824E0(5.0f, 8.0f) * 0.0200000014f;
                piece = func_L01_003F79D8(moby, 1, *(s16 *)(moby + 0xAA), i, moby + 0x10, moby + 0xF0, &velocity, 255, D_L01_001D7CB0, 15.0f, 180, 0, 128);
                if (piece) *(u8 **)(piece + 0x64) = D_L01_002FFF00;
                *(u16 *)(moby + 0x7C) &= ~bit;
                if (!result) func_003A5348(7, 0, 0);
                result = 1;
            }
        }
    }
    state->previous = health->value;
    return result;
}
/* localdecomp:end func_L01_00455E18 */

LINKER_REMNANT("asm/levels", func_L01_00456130);

/* localdecomp:start func_L01_00456160 */
extern void func_003C7C38(Obj_452E70 *);
/* Sets the child's +0x30 and +0x32 to 255 and +0x31 to 1 and, with a parent, links it and copies
   the parent's position, angles and lights. */
void func_L01_00456160(Obj_452E70 *child, Obj_452E70 *parent) {
    child->b30 = 255;
    child->h32 = 255;
    child->b31 = 1;
    if (parent != 0) {
        child->pB8 = parent;
        child->q10 = parent->q10;
        child->qF0 = parent->qF0;
        child->d38 = parent->d38;
        func_003C7C38(child);
    }
}
/* localdecomp:end func_L01_00456160 */

/* localdecomp:start func_L01_004561B8 */
/* from rac2-decomp's func_002B3868, renamed */
s32 func_L01_004561B8(u8 *moby) {
 u8 flags=moby[0xbe];
 if(((flags^1)&1)!=0) {moby[0xbe]=flags|1;return 1;}
 return 0;
}
/* localdecomp:end func_L01_004561B8 */

/* localdecomp:start func_L01_004561E0 */
/* Returns 1 only the first time it is called after the moby's sub-state was set (bit 1 of
   +0xBE). */
int func_L01_004561E0(unsigned char *moby)
{
    if (!(moby[190] & 2)) {
        moby[190] |= 2;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_004561E0 */

/* localdecomp:start func_L01_00456208 */
/* Returns 1 only the first time it is called after the moby's phase was set (bit 5 of +0xBE). */
int func_L01_00456208(unsigned char *moby)
{
    if (!(moby[190] & 0x20)) {
        moby[190] |= 0x20;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00456208 */

/* localdecomp:start func_L01_00456230 */
/* Sets or clears the moby's triggered bit (4 of +0xBE), which other mobys use to signal it. */
void func_L01_00456230(S452 *moby, s32 on) {
    if (on) moby->flags |= 4;
    else moby->flags &= ~4;
}
/* localdecomp:end func_L01_00456230 */

/* localdecomp:start func_L01_00456250 */
/* Returns non-zero while the moby's triggered bit (4 of +0xBE) is set. */
s32 func_L01_00456250(u8 *moby) {
    return moby[190] & 4;
}
/* localdecomp:end func_L01_00456250 */

LINKER_REMNANT("asm/levels", func_L01_00456268);

/* localdecomp:start func_L01_00456270 */
typedef struct { u8 pad0[0x1A]; s16 stamp; } Rec_00456270;
typedef struct { void *first; u8 count; u8 pad5[3]; s32 last; } Cache_00456270;
typedef struct { u8 pad0[0x10]; f32 pos[4]; u8 state; u8 pad21[0xAA - 0x21]; s16 oclass; } Moby_00456270;
extern char *D_L01_001DFC4C;
extern u8 *D_L01_001DFC48;
extern s32 D_L01_001DFB40;                     /* the frame counter */
extern u16 D_L01_001DFB40_00456270;            /* its low half, read for the compare */
extern s16 D_L01_001E0180_00456270[32] __attribute__((section(".sdata")));   /* [0] = count, then moby indices */
extern s16 D_L01_001E01C0[32] __attribute__((section(".sdata")));
extern u8 *D_L01_001E001C;
extern s32 D_L01_001D6774;
extern void *D_L01_001EFFE8[];
extern int D_L01_001F01E8[];
extern u8 D_001A4C60[];
extern s32 func_L01_00456500(void *, s32);
extern void func_L01_004566A8(void *, s32, s32);

/* Rebuilds, at most once a frame, the list of possible targets inside a zone: the hero, class
   0xCB mobys in state 3, the enemy roster and class 0x1BC3 mobys, each with its team. */
void func_L01_00456270(s32 zone)
{
    Rec_00456270 *rec = (Rec_00456270 *)(D_L01_001DFC4C + (zone * 0x30 + 0x20));
    Cache_00456270 *cache;
    Moby_00456270 *moby;
    s32 i;

    if (rec->stamp == D_L01_001DFB40_00456270) return;
    rec->stamp = D_L01_001DFB40;
    cache = (Cache_00456270 *)(D_L01_001DFC48 + zone * 0xE0);
    cache->first = 0;
    cache->count = 0;
    cache->last = 0;
    if (func_L01_00456500(D_001A4C60, zone)) {
        func_L01_004566A8(*(void **)(D_001A4C60 + 0x2540), zone, 1);
    }
    for (i = 1; i <= D_L01_001E0180_00456270[0]; i++) {
        moby = (Moby_00456270 *)(D_L01_001E001C + (D_L01_001E0180_00456270[i] << 8));
        if (moby != 0 && moby->oclass == 0xCB && moby->state != 0xFE && moby->state != 0xFD && moby->state == 3) {
            if (func_L01_00456500(moby->pos, zone)) {
                func_L01_004566A8(moby, zone, 2);
            }
        }
    }
    for (i = 0; i < D_L01_001D6774; i++) {
        if (func_L01_00456500((u8 *)D_L01_001EFFE8[i] + 0x10, zone)) {
            func_L01_004566A8(D_L01_001EFFE8[i], zone, D_L01_001F01E8[i]);
        }
    }
    for (i = 1; i <= D_L01_001E01C0[0]; i++) {
        moby = (Moby_00456270 *)(D_L01_001E001C + (D_L01_001E01C0[i] << 8));
        if (moby != 0 && moby->oclass == 0x1BC3 && moby->state != 0xFE && moby->state != 0xFD) {
            if (func_L01_00456500(moby->pos, zone)) {
                func_L01_004566A8(moby, zone, 4);
            }
        }
    }
}
/* localdecomp:end func_L01_00456270 */

/* localdecomp:start func_L01_00456500 */
extern char *D_L01_001DFC4C;
extern s32 *D_L01_0021F6C0[];
extern s32 func_L01_0040E590(void *, void *);
extern s32 func_00382380(void *, s32, s32);
extern s32 func_L01_0044C078(void *, s32);
extern s32 func_L01_0044BFC8(void *, s32);
extern s32 func_L01_004463F8(void *, s32 *, s32);

/* Returns 1 when the point is inside zone index: after a test on the zone's bounds, inside any
   of its cuboids, spheres, cylinders or polygons. */
s32 func_L01_00456500(void *point, s32 zone) {
    char *base;
    Rec_00456500 *group;
    s32 off;
    s32 i;
    s32 *p;

    if (zone < 0)
        return 0;
    base = D_L01_001DFC4C;
    if (zone >= *(s32 *)base)
        return 0;
    off = zone * 0x30 + 0x20;
    if (func_L01_0040E590(point, base + off) == 0)
        return 0;
    group = (Rec_00456500 *)(D_L01_001DFC4C + off);
    for (i = 0; i < group->n12; i++) {
        if (func_00382380(point, group->list20[i], 0) != 0)
            return 1;
    }
    for (i = 0; i < group->n14; i++) {
        if (func_L01_0044C078(point, group->list24[i]) != 0)
            return 1;
    }
    for (i = 0; i < group->n16; i++) {
        if (func_L01_0044BFC8(point, group->list28[i]) != 0)
            return 1;
    }
    for (i = 0; i < group->n10; i++) {
        p = D_L01_0021F6C0[group->list1C[i]];
        if (func_L01_004463F8(point, p + 4, *p) != 0)
            return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00456500 */

/* localdecomp:start func_L01_004566A8 */
extern u8 *D_L01_001DFC48;

/* Appends a moby and its team to the zone's target list. */
void func_L01_004566A8(void *moby, s32 zone, s32 team) {
    u8 *list;
    u8 *entry;

    if (moby != 0) {
        list = D_L01_001DFC48 + zone * 0xE0;
        list[4]++;
        entry = list + (list[4] * 8 - 8);
        *(void **)entry = moby;
        entry[5] = team;
        *(u16 *)(entry + 6) = 0;
    }
}
/* localdecomp:end func_L01_004566A8 */

/* localdecomp:start func_L01_004566F8 */


extern s32 D_L01_001D673C_004566F8;
extern M_453408 *D_001A71A0[];
extern f32 func_0038CF38(void *a, void *b);
extern f32 func_0038CF00(void *a, void *b);
extern f32 func_0038D160(f32 x, f32 y);
extern f32 func_0038DBA0(f32 a, f32 b);
extern V_453408 *func_00382348(M_453408 *m);
extern s32 func_003D3CB0(void *a, void *b, s32 c, void *m, s32 e);

/* Scores a target for a seeking enemy, lower being better: distance, plus on ordinary levels its
   angle off the seeker's facing times distance and facing_weight. The hero is normally favored
   by 20; the flags can push the hero or a blocked target far down the list. */
f32 func_L01_004566F8(M_453408 *seeker, M_453408 *target, s32 exclude_hero, s32 avoid_hero, s32 check_line, s32 no_hero_bonus, f32 facing_weight) {
    f32 dist;
    f32 r;
    V_453408 *v;

    r = func_0038CF38(&seeker->x, &target->x);
    if (D_L01_001D673C_004566F8 != 0) {
        r = func_0038CF00(&seeker->x, &target->x);
    }
    dist = r;
    if (D_L01_001D673C_004566F8 == 0) {
        dist += func_0038DBA0(func_0038D160(target->x - seeker->x, target->y - seeker->y), seeker->f248) * dist * facing_weight;
    }
    if (target == D_001A71A0[0]) {
        v = func_00382348(seeker);
        if (exclude_hero != 0) {
            dist = 9999999.0f;
        } else if ((v != 0 && v->b47 != 0) || avoid_hero != 0) {
            dist = 999999.0f;
        } else {
            if (!(seeker->h170 >= 6503 && seeker->h170 <= 6505) && no_hero_bonus == 0) {
                dist -= 20.0f;
                if (dist < 0.0f) {
                    dist = 0.0f;
                }
            }
        }
        if (seeker->h170 == 6598) {
            dist += 900.0f;
        }
    }
    if (check_line != 0 && func_003D3CB0(&seeker->x, &target->x, 2, seeker, 0) != 0) {
        dist = 999999.0f;
    }
    if (target->h170 == 6598 && seeker->h170 == target->h170) {
        dist += 10000.0f;
    }
    return dist;
}
/* localdecomp:end func_L01_004566F8 */

/* localdecomp:start func_L01_00456910 */
extern s32 D_L01_001DFB40;
extern void func_L01_00456270(s32);
extern f32 func_L01_004566F8(M_453408 *a, M_453408 *b, s32 c, s32 d, s32 e, s32 g, f32 scale);
typedef struct { u8 pad[0x25C0]; M_453408 *hero; } State_00456910;
extern State_00456910 D_001A4BE0;

/* Returns the best target in a zone for the seeker, with its team in out: the only entry, or the
   lowest scoring one, optionally limited to one team (the hero always counts) and to a clear
   line of sight. Returns 0 when there is none. */
M_453408 *func_L01_00456910(M_453408 *seeker, s32 zone, s32 *out_team, s32 team, s32 exclude_hero, s32 avoid_hero, s32 check_line, s32 no_hero_bonus, f32 facing_weight)
{
    u8 *rec;
    s32 count;
    s32 i;
    M_453408 *item;
    M_453408 *best;
    void *pos;
    f32 dist;
    if (zone < 0 || zone >= *(s32 *)D_L01_001DFC4C) return 0;
    if (D_L01_001DFB40 < 2) return 0;
    pos = 0;
    if (check_line) pos = &seeker->x;
    func_L01_00456270(zone);
    rec = D_L01_001DFC48 + zone * 0xE0;
    count = rec[4];
    if (count == 0) return 0;
    if (count == 1) {
        void *other;
        M_453408 *single = *(M_453408 **)rec;
        if (single == 0) return 0;
        other = &single->x;
        if (!check_line) other = 0;
        *out_team = rec[5];
        if (team != 0) {
            if (!check_line || func_003D3CB0(pos, other, 2, seeker, 0)) {
                M_453408 *m = *(M_453408 **)rec;
                if (*out_team == team || m == D_001A71A0[0]) return m;
            }
        } else {
            if (!check_line || func_003D3CB0(pos, other, 2, seeker, 0)) return *(M_453408 **)rec;
        }
        return 0;
    }
    dist = 9999999.0f;
    best = 0;
    for (i = 0; i < count; i++) {
        item = *(M_453408 **)rec;
        if (item != 0) {
            f32 v = ((f32 (*)(M_453408 *, M_453408 *, s32, s32, f32, s32, s32))func_L01_004566F8)(seeker, item, exclude_hero, avoid_hero, facing_weight, check_line, no_hero_bonus);
            if (v < dist && item != seeker) {
                if (team != 0) {
                    s32 t = rec[5];
                    if (t == team || item == D_001A4BE0.hero) {
                        best = *(M_453408 **)rec;
                        dist = v;
                        *out_team = t;
                    }
                } else {
                    s32 t = rec[5];
                    dist = v;
                    best = *(M_453408 **)rec;
                    *out_team = t;
                }
            }
        }
        rec += 8;
    }
    return best;
}
/* localdecomp:end func_L01_00456910 */

/* localdecomp:start func_L01_00456B40 */
/* Returns 1 when the point is within range of the moby horizontally and within height of it
   vertically. */
int func_L01_00456B40(u8 *moby, u8 *point, f32 range, f32 height) {
    f32 v = func_0038CF38(point, moby + 0x10);
    s32 in_range = 1;

    if (!(v < range)) {
        in_range = 0;
    } else if (!(__builtin_fabsf(*(f32 *)(point + 8) - *(f32 *)(moby + 0x18)) < height)) {
        in_range = 0;
    }
    return in_range;
}
/* localdecomp:end func_L01_00456B40 */

LINKER_REMNANT("asm/levels", func_L01_00456BC8);

/* localdecomp:start func_L01_00456BD0 */
typedef void (*fn_t)(int);
extern int D_L01_001D6778[] __attribute__((section(".sdata")));
extern fn_t D_L01_001F00E8[];
extern int D_L01_001F01E8[];

/* from rac2-decomp's func_0027CDC8, renamed */
void func_L01_00456BD0(fn_t moby, int team) {
    int index = D_L01_001D6778[0];
    if (index < 64) {
        D_L01_001F00E8[index] = moby;
        D_L01_001F01E8[index] = team;
        D_L01_001D6778[0] = index + 1;
    }
}
/* localdecomp:end func_L01_00456BD0 */

/* localdecomp:start func_L01_00456C20 */
/* the roster: up to 64 {moby, team}, signed up each frame by enemy_roster_add */
extern s32 D_L01_001DFB40;                     /* the frame counter */
extern s32 D_L01_001D677C;                     /* the frame of the last swap */
extern s32 D_L01_001D6778_00456C20;            /* mobys signed up this frame */
extern s32 D_L01_001D6774;                     /* mobys in the roster */
extern void *D_L01_001EFFE8[];                 /* the roster's mobys */
extern void *D_L01_001F00E8_00456C20[];        /* the mobys signed up this frame */

/* enemy_roster_swap: once a frame (from the hero's update), the mobys signed up become the
 * roster the target finder reads, and signing up starts again. */
void func_L01_00456C20(void) {
    s32 signed_up;
    s32 i;

    if (D_L01_001DFB40 == D_L01_001D677C) return;
    signed_up = D_L01_001D6778_00456C20;
    D_L01_001D677C = D_L01_001DFB40;
    D_L01_001D6774 = 0;
    for (i = 0; i < signed_up; i++) {
        D_L01_001EFFE8[D_L01_001D6774] = D_L01_001F00E8_00456C20[D_L01_001D6774];
        D_L01_001D6774++;
    }
    D_L01_001D6778_00456C20 = 0;
}
/* localdecomp:end func_L01_00456C20 */
