#include "common.h"

/* localdecomp:start func_L16_003CBC88 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003CBC88;

typedef struct {
    u8 pad0[0x50];
    f32 f50;
    u8 pad54[0x34];
    f32 f88;
    f32 f8C;
    f32 f90;
    u8 pad94[0x18];
    f32 fAC;
    u8 padB0[8];
    s32 wB8;
    u8 padBC[0xDC];
    f32 f198;
    u8 pad19C[0x18];
    s32 w1B4;
    u8 pad1B8[4];
    s32 w1BC;
    u8 pad1C0[0x48];
    s32 w208;
} S_003CBC88;

extern u8 D_001A30B0[];
extern f32 D_001DE920;
extern f32 D_001DE914;
extern f32 D_001DE924;
__asm__(".extern D_001DE914, 4");
__asm__(".extern D_001DE920, 4");
__asm__(".extern D_001DE924, 4");
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_L01_0045A748(void *, void *);
extern s32 func_L01_0045BD10(void *, f32);
extern s32 func_L01_0045A898(void *, void *, f32);

/* Moves the Kerwan boss towards a goal point and turns it to a yaw, according to its movement
   mode: mode 2 hovers (with a looping sound and a height that depends on the distance), mode 0
   walks, any other only stops the sound. */
void func_L16_003CBC88(u8 *moby, V_003CBC88 *goal_in, f32 yaw)
{
    V_003CBC88 goal = *goal_in;
    S_003CBC88 *pvars = *(S_003CBC88 **)(moby + 0x68);
    s32 sound_slot;
    u8 *sound_entry;

    if (pvars->w1BC == 2) {
        s32 slot = pvars->w208;
        if (slot < 0) {
            if (slot == -1 || *(u8 **)((sound_entry = D_001A30B0 + (slot << 7)) + 0xDC) != moby || sound_entry[0xD0] == 0) {
                pvars->w208 = func_003A52A0(10, 4, moby);
            }
        }
        if (pvars->w1BC != pvars->w1B4) {
            pvars->fAC = 0.0f;
            pvars->f8C = pvars->f88 = 20.0f;
            pvars->wB8 = 0x415;
            pvars->f90 = 1.5707964f;
            func_L01_0045BD78(moby, 0.012f, 0.6f, 0.0050265486f, 0.25132743f);
            pvars->f50 = D_001DE920;
        }
        if (moby[0x20] == 6) {
            func_L01_0045BD78(moby, 0.024f, 1.2f, 0.0050265486f, 0.25132743f);
        }
        pvars->f198 = sqrt_asm(func_0038CF38(moby + 0x10, &goal));
        /* The hover height follows the ground under the goal, raised by the square root of the
           planar distance. */
        goal.z = func_003C3D30(&goal, 0, 0, 0.5f) + pvars->f198;
        if (goal.z < 100.0f) {
            goal.z = *(f32 *)(moby + 0x18);
        }
        func_L01_0045A748(moby, &goal);
        func_L01_0045BD10(moby, yaw);
    } else if (pvars->w1BC == 0) {
        sound_slot = pvars->w208;
        if (sound_slot >= 0) {
            if (sound_slot != -1) {
                sound_entry = D_001A30B0 + (sound_slot << 7);
                if (*(u8 **)(sound_entry + 0xDC) == moby && sound_entry[0xD0] != 0) {
                    func_003A4F28(sound_slot);
                }
            }
            pvars->w208 = -1;
        }
        if (pvars->w1BC != pvars->w1B4) {
            pvars->wB8 = 0;
            pvars->f88 = 1.5f;
            pvars->fAC = D_001DE914;
            pvars->f8C = 1.5f;
            pvars->f90 = 1.3962634f;
            pvars->f50 = D_001DE924;
        }
        func_L01_0045A898(moby, &goal, yaw);
    } else {
        sound_slot = pvars->w208;
        if (sound_slot >= 0) {
            if (sound_slot != -1) {
                sound_entry = D_001A30B0 + (sound_slot << 7);
                if (*(u8 **)(sound_entry + 0xDC) == moby && sound_entry[0xD0] != 0) {
                    func_003A4F28(sound_slot);
                }
            }
            pvars->w208 = -1;
        }
    }
    pvars->w1B4 = pvars->w1BC;
}
/* localdecomp:end func_L16_003CBC88 */
