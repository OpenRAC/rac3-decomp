#include "common.h"

/* declared by functions of L39_0066C808.c, which this file was cut from */
typedef struct {
    char pad0[0x44];
    union {
        u8 b;
        s32 w;
    } team;
    char pad48[0x50 - 0x48];
    u8 unk50;
} Obj;

/* localdecomp:start func_L39_0066D938 */
typedef struct {
    s32 pad0;
    s32 owner;
    u8 pad8[0x2C];
    s32 held_by;
    u8 pad38[0x18];
    u8 sequence;
} S_0066D938;
typedef struct {
    s32 pad[2];
    s32 f8;
} G_0066D938;
extern void func_L39_0061E1B8(S_0066D938 *, s32);
extern G_0066D938 D_001A5CD0;

/* Handles a control grant: if the event is current, records its sequence and, if not already
   holding it, makes this console the guber's owner. */
void func_L39_0066D938(S_0066D938 *guber, u8 sequence, u8 sender) {
    if (func_L39_0066D888((Obj *)guber, sequence, sender) != 0) {
        guber->sequence = sequence;
        if (guber->held_by != D_001A5CD0.f8) {
            guber->held_by = D_001A5CD0.f8;
            guber->owner = D_001A5CD0.f8;
            func_L39_0061E1B8(guber, 0);
        }
    }
}
/* localdecomp:end func_L39_0066D938 */

/* localdecomp:start func_L39_0066D9A8 */
extern void func_L39_0061E278(s32 *);

/* Handles a control release: if the event is current, drops this console's ownership of the
   guber. */
void func_L39_0066D9A8(Obj *guber, u8 sequence, u8 sender) {
    if (func_L39_0066D888(guber, sequence, sender)) {
        guber->unk50 = sequence;
        if (*(s32 *)((u8 *)guber + 0x34) == D_001A5CD0.f8) {
            func_L39_0061E278((s32 *)guber);
        }
        *(s32 *)((u8 *)guber + 0x34) = -1;
        *(s32 *)((u8 *)guber + 4) = -1;
    }
}
/* localdecomp:end func_L39_0066D9A8 */

/* localdecomp:start func_L39_0066DA10 */
extern s32 D_001A5CD8[];
extern void func_L39_0061E278(s32 *);
extern void func_L39_0066DA90(s32 *, s32, u8, u8);
/* Handles a hand-over: gives up this console's ownership of the guber if it holds it, then
   grants control to the new client. */
void func_L39_0066DA10(s32 *guber, s32 new_client, u8 sequence, u8 sender) {
    if (guber[13] == D_001A5CD8[0]) {
        func_L39_0061E278(guber);
    }
    func_L39_0066DA90(guber, new_client, sequence, sender);
    guber[13] = -1;
    guber[1] = -1;
}
/* localdecomp:end func_L39_0066DA10 */
