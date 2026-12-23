#include "common.h"

typedef struct {
    u8 pad0[0x30];
    f32 pos[3];
    u8 pad3C[0x28];
    f32 last[3];
    u8 pad70[0x1C];
    s16 kind;
    u8 pad8E[0x22];
} Obj_005796D0;
typedef struct {
    u8 pad0[0x50];
    Obj_005796D0 *cur;
    u8 pad54[0x460 - 0x54];
} Cam_005796D0;
typedef struct {
    s32 e[5];
} Disp_005796D0;
typedef void (*ObjFn_005796D0)(Obj_005796D0 *);

/* localdecomp:start func_L39_005796D0 */
extern Cam_005796D0 D_L39_0024DE80[];
extern Obj_005796D0 D_L39_0024F110[];
extern u8 D_L39_00259A90[];
extern Disp_005796D0 D_L39_004B2F80[];

extern void func_L01_003F3D10(Obj_005796D0 *);
extern s32 func_L39_005794E0(s32, Obj_005796D0 *, Obj_005796D0 *);
extern void func_00382E10(Obj_005796D0 *, s32);
extern void func_00382D48(s32, void *);
extern void func_L39_00578DB8(s32);

/* Picks the player's camera for this frame: runs the current mode's check, switches to any
   eligible mode object, runs the chosen mode's update, remembers its position and runs the
   queued callbacks. Returns -1. */
s32 func_L39_005796D0(s32 player) {
    Obj_005796D0 *chosen = ((Cam_005796D0 *)((u8 *)D_L39_0024DE80 + player * 0x460))->cur;
    s32 switched;
    s32 i;
    ObjFn_005796D0 update_fn;
    Obj_005796D0 *o;
    u8 *act;

    func_L01_003F3D10(chosen);
    switched = 0;
    for (i = 0; i < 48; i++) {
        if (D_L39_00259A90[player * 48 + i] != 0 && &D_L39_0024F110[player * 48 + i] != chosen && func_L39_005794E0(player, &D_L39_0024F110[player * 48 + i], chosen)) {
            chosen = &D_L39_0024F110[player * 48 + i];
            switched = 1;
        }
    }
    if (switched) func_00382E10(chosen, 0);
    update_fn = (ObjFn_005796D0)D_L39_004B2F80[chosen->kind].e[3];
    func_00382D48(player, chosen);
    if (update_fn != 0) update_fn(chosen);
    {
        f32 *src = chosen->pos;
        f32 *dst = chosen->last;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
    }
    func_L39_00578DB8(player);
    return -1;
}
/* localdecomp:end func_L39_005796D0 */
