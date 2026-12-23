#include "common.h"

/* declared by functions of L30_0034EB98.c, which this file was cut from */
extern void func_L01_004AA7E8(void *, s32);

/* localdecomp:start func_L30_003501B0 */
typedef struct { u8 pad[0x4]; s32 explosion_frames_left; f32 x8; f32 xC; u8 pad10[0x30 - 0x10]; u8 velocity[1]; } V_3501B0;
typedef struct { u8 pad[0x10]; u8 pos[0x10]; u8 state; u8 pad21[0x34 - 0x21]; u16 flags; u8 pad36[0x68 - 0x36]; V_3501B0 *pvars; u8 pad6C[0x98 - 0x6C]; s32 x98; } O_3501B0;
typedef struct { u8 pad[0x20]; f32 x20; u8 pad24[4]; s32 x28; s32 x2C; } G_3501B0;
__asm__(".extern D_L30_001DD734, 4");
__asm__(".extern D_L30_001DD738, 4");
__asm__(".extern D_L30_001DD73C, 4");
__asm__(".extern D_L30_001DD740, 4");
__asm__(".extern D_L30_001DD754, 4");
__asm__(".extern D_L30_001DD758, 4");
extern f32 D_L30_001DD734;
extern f32 D_L30_001DD738;
extern f32 D_L30_001DD73C;
extern s32 D_L30_001DD740;
extern s32 D_L30_001DD754;
extern s32 D_L30_001DD758;
extern G_3501B0 D_L30_001E22C0;
extern void func_L30_003509A8(O_3501B0 *);
extern void func_L30_00350A30(O_3501B0 *);
extern s32 func_L30_0034D8D8(void *, f32);
extern void func_L30_00350970(u8 *);
extern s32 func_L01_004561B8(void *);
extern void func_L01_004AA7E8(void *, s32);
extern void func_L30_0034CB68(u8 *, void *, s32, s32, s32, s32, f32, f32);
extern void func_L30_00350690(O_3501B0 *);
extern s32 func_0038CAD0(void *);

/* Update for a vid-comic exploding shot. In flight it moves, leaves a trail and is removed once
   it leaves the camera's view; after a hit it hides, deals damage, shakes the camera (probably),
   draws the explosion and is removed when the explosion timer ends. */
void func_L30_003501B0(O_3501B0 *moby) {
    V_3501B0 *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        func_L30_003509A8(moby);
        func_L30_00350A30(moby);
        if (func_L30_0034D8D8(moby->pos, D_L30_001DD738) == 0) {
            func_L30_00350970((u8 *)moby);
        }
        break;
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            moby->x98 = 0;
            moby->flags = (moby->flags | 0x41) & ~0x1000;
            func_L01_004AA7E8(moby, 1);
            vars->explosion_frames_left = D_L30_001DD740;
            func_L30_0034CB68((u8 *)moby, vars->velocity, 0, -1, 0, 0, D_L30_001DD734, D_L30_001DD73C);
            D_L30_001E22C0.x20 = D_L30_001DD754;
            D_L30_001E22C0.x28 = D_L30_001DD758;
            D_L30_001E22C0.x2C = 0;
            vars->x8 = vars->xC = 0.0f;
        }
        func_L30_00350690(moby);
        if (func_0038CAD0(&vars->explosion_frames_left) != 0) {
            func_L30_00350970((u8 *)moby);
        }
        break;
    }
}
/* localdecomp:end func_L30_003501B0 */
