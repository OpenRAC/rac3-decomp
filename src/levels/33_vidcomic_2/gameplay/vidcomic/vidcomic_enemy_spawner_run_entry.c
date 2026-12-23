#include "common.h"

/* localdecomp:start func_L33_0034B2B0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0034B2B0;
typedef struct {
    s16 id;
    u8 pad2[6];
    s32 f8;
    u8 padC[4];
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    u8 pad20[8];
    s32 f28;
    s32 f2C;
} E_0034B2B0;
typedef struct {
    E_0034B2B0 ent[1];
} P_0034B2B0;
extern u8 *D_L33_001DFB1C;
extern f32 D_L33_001DD788;
extern f32 D_L33_001DD78C;
extern f32 D_L33_001DD794;
__asm__(".extern D_L33_001DD788, 16");
__asm__(".extern D_L33_001DD78C, 16");
__asm__(".extern D_L33_001DD794, 16");
extern void func_L01_00456230(u8 *, s32);
extern f32 func_003824E0(f32, f32);
extern void *func_L33_0034FEE8(void *, V_0034B2B0 *, s32, s32, s32, f32, f32, f32, f32, f32);
extern void *func_L33_00353800(void *, V_0034B2B0 *, s32, s32, s32, s32, s32);

/* Carries out entry i of the moby's table of 0x30-byte actions, chosen by class id: 0x174A marks
   another moby as triggered, 0x174B spawns something with a fixed velocity, and 0x175F to 0x1761
   spawn one of three variants with a random velocity. */
void func_L33_0034B2B0(u8 *moby, s32 i, void *spawn_pos) {
    P_0034B2B0 *table = *(P_0034B2B0 **)(moby + 0x68);
    V_0034B2B0 velocity;
    s32 variant;

    switch (table->ent[i].id) {
    case 0x174A:
        if (table->ent[i].f8 != -1) {
            func_L01_00456230(D_L33_001DFB1C + (table->ent[i].f8 << 8), 1);
        }
        break;
    case 0x174B:
        qzero(&velocity);
        velocity.x = table->ent[i].f10;
        velocity.z = table->ent[i].f14;
        func_L33_0034FEE8(spawn_pos, &velocity, 0, 1, 0, 1.0f, 0.0f, D_L33_001DD788, D_L33_001DD794, D_L33_001DD78C);
        break;
    case 0x175F:
    case 0x1760:
    case 0x1761:
        if (table->ent[i].id == 0x175F) {
            variant = 2;
        } else if (table->ent[i].id == 0x1760) {
            variant = 1;
        } else if (table->ent[i].id == 0x1761) {
            variant = 0;
        }
        qzero(&velocity);
        velocity.x = func_003824E0(table->ent[i].f10, table->ent[i].f14);
        velocity.z = func_003824E0(table->ent[i].f18, table->ent[i].f1C);
        func_L33_00353800(spawn_pos, &velocity, variant, table->ent[i].f28, table->ent[i].f2C, table->ent[i].f8, 0);
        break;
    }
}
/* localdecomp:end func_L33_0034B2B0 */
