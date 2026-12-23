#include "common.h"

typedef struct { u8 pad[0x60]; u8 x60; } V_3D6A28;
typedef struct { u8 pad[0x68]; V_3D6A28 *x68; } M_3D6A28;
typedef struct { u8 pad[0x70]; u8 x70[0x100]; s32 x170; u8 pad174[0x18C - 0x174]; M_3D6A28 *x18C; } B_3D6A28;
typedef struct { u8 pad[0xA8]; u8 xA8; } O_3D6A28;

typedef struct { s32 x0; f32 x4; s32 x8; f32 xC; u8 pad10[0x20 - 0x10]; s32 x20; s32 x24; u8 pad28[0x3C - 0x28]; s32 x3C; u8 pad40[0x54 - 0x40]; s32 x54; } Src_003D9000;
typedef struct { u8 pad[0x68]; Src_003D9000 *x68; } Req_003D9000;
typedef struct { u8 pad[0x160]; f32 x160; s32 x164; f32 x168; s32 x16C; s32 x170; s32 x174; u8 pad178[0x180 - 0x178]; s32 x180; s32 x184; } Dst_003D9000;
typedef struct { u8 pad[0x68]; Dst_003D9000 *x68; } Obj_003D9000;

/* localdecomp:start func_L12_003D9000 */
extern void func_003C3938(void *a0, s32 a1, s32 a2);

/* Copies the turret's settings (zones, ranges, team, cuboid and side) from the pvars of source
   into those of moby, probably when a spawner creates it, and restarts animation 1. */
void func_L12_003D9000(Obj_003D9000 *moby, Req_003D9000 *source) {
    Dst_003D9000 *pvars = moby->x68;
    Src_003D9000 *settings = source->x68;
    pvars->x164 = settings->x0;
    if (0.0f < settings->x4) {
        pvars->x160 = settings->x4;
    }
    pvars->x16C = settings->x8;
    if (0.0f < settings->xC) {
        pvars->x168 = settings->xC;
    }
    pvars->x170 = settings->x3C;
    pvars->x174 = settings->x54;
    pvars->x180 = settings->x20;
    pvars->x184 = settings->x24;
    func_003C3938(moby, 1, 0);
}
/* localdecomp:end func_L12_003D9000 */
