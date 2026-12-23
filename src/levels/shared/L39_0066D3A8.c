#include "common.h"

/* localdecomp:start func_L39_0066D3A8 */
typedef struct {
    u8 pad0[0x2558];
    s32 *f2558;
} P_0066D3A8;
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x2C - 8];
    u8 elect;
    u8 pad2D[3];
    s32 w30;
    s32 held_by;
    u8 pad38[0x44 - 0x38];
    s32 decider;
    s32 controller;
    s32 previous_controller;
    u8 b50;
    u8 sequence;
    u8 pad52[2];
} E_0066D3A8;
typedef struct {
    u8 pad0[8];
    s32 w8;
    u8 pad0C[0x128 - 0xC];
    s32 w128;
} G_0066D3A8;

extern G_0066D3A8 D_001A5CD0;
extern s32 D_L39_00246334;
extern P_0066D3A8 *D_L39_0024CE20[] __attribute__((section(".sdata")));
extern E_0066D3A8 D_L39_00343328[];
extern void func_L39_0061E278(void *);
extern void func_L39_0066DA90(s32 *, s32, u8, u8);

/* Repairs type-7 control after client id leaves: its deciding role passes to another player's
   client, and on the deciding console a grant to or from the leaver is redone or cleared. */
void func_L39_0066D3A8(s32 player_index, s32 client)
{
    s32 heir;
    s32 i;
    E_0066D3A8 *guber;

    D_L39_00246334 = D_001A5CD0.w128;
    heir = -1;
    for (i = player_index + 1; i < 8; i++) {
        if (D_L39_0024CE20[i] != 0) {
            s32 other = *D_L39_0024CE20[i]->f2558;
            if (other != client) {
                heir = other;
            }
        }
    }
    if (heir == -1) {
        for (i = 0; i < player_index; i++) {
            if (D_L39_0024CE20[i] != 0) {
                s32 other = *D_L39_0024CE20[i]->f2558;
                if (other != client) {
                    heir = other;
                }
            }
        }
    }
    for (i = 0; i < 512; i++) {
        guber = &D_L39_00343328[i];
        if (guber->elect == 0) {
            continue;
        }
        if (guber->decider == client) {
            if (guber->held_by == D_001A5CD0.w8) {
                func_L39_0061E278(guber);
            }
            guber->w4 = -1;
            guber->held_by = -1;
            guber->controller = -1;
            guber->previous_controller = -1;
            guber->b50 = 0;
            guber->sequence = 1;
            guber->decider = heir;
        } else if (guber->decider == D_001A5CD0.w8) {
            if (guber->previous_controller == client) {
                func_L39_0066DA90((s32 *)guber, guber->controller, guber->sequence, *(u8 *)&D_001A5CD0.w8);
                guber->previous_controller = -1;
                guber->sequence++;
            } else if (guber->controller == client) {
                guber->w4 = -1;
                guber->held_by = -1;
                guber->controller = -1;
                guber->previous_controller = -1;
            }
        }
    }
}
/* localdecomp:end func_L39_0066D3A8 */

/* localdecomp:start func_L39_0066D580 */
typedef struct { u8 p0[0x14]; void **vt; u8 p18[0x2C]; s32 w44; } Obj_0066D580;
typedef struct { u8 p0[3]; u8 b3; u8 p4[4]; s32 w8; } Tgt_0066D580;
extern void func_L39_00662B18(void *, void *, s32);
extern Obj_0066D580 *func_L39_0066C9F8(s32, s32, s32, s32);
extern Obj_0066D580 *func_L39_0061D1D8(s32);
extern void func_L39_0066D938(Tgt_0066D580 *, s32, s32);
extern void func_L39_0066D9A8(Tgt_0066D580 *, s32, s32);
extern void func_L39_0066DA10(Tgt_0066D580 *, s32, s32, s32);

/* Reads the next 4 bytes of a guber event's data into dst. */
static __inline__ void read32_0066D580(u32 *event, s32 *dst) {
    func_L39_00662B18(event, dst, 4);
}

/* Reads the next byte of a guber event's data into dst. */
static __inline__ void read8_0066D580(u32 *event, u8 *dst) {
    func_L39_00662B18(event, dst, 1);
}

/* Handles a type-7 control event by type: 0 spawns a guber, 1 grants control, 2 releases it, 3
   hands it over, and 4 replaces a departed client with another in every record. */
void func_L39_0066D580(s32 unused, u32 *event) {
    u8 b0, b1, b2, b3, b4, b5, b6, b7, b8;
    s32 w0, w1, w2, w3, w4, w5;
    u32 type;
    Obj_0066D580 *guber;
    Obj_0066D580 *parent;
    Tgt_0066D580 *target;
    E_0066D3A8 *e;
    s32 i;

    type = event[0] & 0xF;
    switch (type) {
    case 0:
        read32_0066D580(event, &w0);
        read32_0066D580(event, &w1);
        read32_0066D580(event, &w2);
        guber = func_L39_0066C9F8(w1, w0, 0, 1);
        guber->w44 = (event[0] >> 10) & 7;
        ((void (*)(Obj_0066D580 *, u32 *))((void **)guber->vt)[5])(guber, event);
        parent = func_L39_0061D1D8(w2);
        if (parent != 0) {
            ((void (*)(Obj_0066D580 *, Obj_0066D580 *))((void **)parent->vt)[6])(parent, guber);
        }
        break;
    case 1:
        read32_0066D580(event, &w3);
        read8_0066D580(event, &b0);
        read8_0066D580(event, &b1);
        target = (Tgt_0066D580 *)func_L39_0061D1D8(w3);
        if (target != 0 && (target->b3 & 0xF) == 7 && target->w8 != 2) {
            func_L39_0066D938(target, b0, b1);
        }
        break;
    case 2:
        read32_0066D580(event, &w4);
        read8_0066D580(event, &b2);
        read8_0066D580(event, &b3);
        target = (Tgt_0066D580 *)func_L39_0061D1D8(w4);
        if (target != 0 && (target->b3 & 0xF) == 7 && target->w8 != 2) {
            func_L39_0066D9A8(target, b2, b3);
        }
        break;
    case 3:
        read32_0066D580(event, &w5);
        read8_0066D580(event, &b4);
        read8_0066D580(event, &b5);
        read8_0066D580(event, &b6);
        target = (Tgt_0066D580 *)func_L39_0061D1D8(w5);
        if (target != 0 && (target->b3 & 0xF) == 7 && target->w8 != 2) {
            func_L39_0066DA10(target, b4, b5, b6);
        }
        break;
    case 4:
        read8_0066D580(event, &b7);
        read8_0066D580(event, &b8);
        for (i = 0; i < 512; i++) {
            e = &D_L39_00343328[i];
            if (e->elect != 0) {
                if (e->decider == b7) {
                    e->w4 = -1;
                    e->held_by = -1;
                    e->controller = -1;
                    e->b50 = 0;
                    e->sequence = 1;
                    e->decider = b8;
                } else if (e->controller == b7) {
                    e->w4 = -1;
                    e->held_by = -1;
                    e->controller = -1;
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L39_0066D580 */
