#include "common.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L39_00665BC8 */

typedef struct {
    f32 pos[3];
    f32 dir[3];
    s32 unk_18;
    s32 id;
    u8 flags;
} VehicleStateMsg;


typedef struct {
    u8 pad0[0x1F0];
    vu0_v4 unk_1F0;
    vu0_v4 unk_200;
    u8 pad210[0x10];
    vu0_v4 unk_220;
    u8 pad230[0x80];
    vu0_v4 pos;
    vu0_v4 unk_2C0;
    VehicleStateMoby *unk_2D0;
    u8 pad2D4[0xC];
    s32 unk_2E0;
    s32 unk_2E4;
    u8 pad2E8[0x10];
    s32 unk_2F8;
    u8 pad2FC[5];
    u8 unk_301;
    u8 pad302[0x16];
    s32 unk_318;
} MpVehicle;

/* `vehicle_find` is defined later in this file, returning a pointer to a typedef of its own
 * block (E_665D00), so it cannot be prototyped here under its name: an alias of it. */
extern void *func_L39_00665D00_00665BC8(s32);

/* Copies three floats from s into the vector d and sets its w to 0. */
static __inline__ void Set_006684A0(vu0_v4 *d, f32 *s) {
    d->x = s[0];
    d->y = s[1];
    d->z = s[2];
    d->w = 0.0f;
}

/* Applies a received vehicle state message: an aim-only message stores the aim vector, otherwise
   it stores the target position and angles and marks them new, to snap (flag 1) or to blend the
   position over 30 frames (flag 2). */
void vehicle_receive_state_us(void *a0) {
    VehicleStateMsg *msg = a0;
    MpVehicle *e = func_L39_00665D00_00665BC8(msg->id);
    u8 f;
    s32 t;

    if (e == 0) {
        return;
    }
    f = msg->flags;
    if (f & 4) {
        Set_006684A0(&e->unk_220, msg->dir);
        e->unk_2E4 = msg->unk_18;
        return;
    }
    if (f & 8) {
        e->unk_301 = 1;
    } else {
        e->unk_301 = 0;
    }
    Set_006684A0(&e->unk_1F0, msg->pos);
    Set_006684A0(&e->unk_200, msg->dir);
    t = e->unk_2F8;
    e->unk_2E0 = msg->unk_18;
    e->unk_2F8 = t | 1;
    if (msg->flags & 1) {
        e->unk_2F8 = t | 0x11;
    } else if (msg->flags & 2) {
        e->unk_318 = 0x1E;
        e->pos = e->unk_2D0->pos;
        __asm__ __volatile__(
            "lqc2 $vf2, 0x10(%0)\n"
            "lqc2 $vf1, 0x1F0(%1)\n"
            "vsub.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, 0x2C0(%1)\n"
            : : "r"(e->unk_2D0), "r"(e) : "memory");
        e->unk_2F8 |= 2;
    } else {
        e->unk_2F8 = t | 1;
    }
}
/* localdecomp:end func_L39_00665BC8 */
