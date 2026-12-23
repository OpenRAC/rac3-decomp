#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L19_003B8A40 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003B6D90;
typedef struct {
    u8 pad0[0x24];
    f32 f24;
} W_003B6D90;
typedef struct {
    u8 pad0[0x30];
    f32 health;
    s16 h34;
    u8 pad36[3];
    u8 b39;
    u8 pad3A[4];
    u8 b3E;
    u8 pad3F;
    f32 f40;
    u8 pad44[0x14];
    u8 b58;
    u8 pad59;
    u8 b5A;
    u8 pad5B[0x35];
    s32 sound_slot;
} S_003B6D90;
typedef struct {
    u8 pad0[0x10];
    V4_003B6D90 v10;
    u8 b20;
    u8 pad21[3];
    W_003B6D90 *w24;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[4];
    u16 h34;
    u8 pad36[0x32];
    S_003B6D90 *p68;
    u8 pad6C[0x2C];
    s32 w98;
    u8 pad9C[0xE];
    s16 hAA;
    u8 padAC[0x4C];
    f32 yaw;
} O_003B6D90;

extern f32 D_L19_001DE668;
__asm__(".extern D_L19_001DE668, 4");
extern u8 D_001A30B0[];
extern u8 D_001A4C60[];
extern u8 D_L19_001D66F0[8];
extern s32 func_L01_0044C108(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00456BD0(void *, s32);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446A70(s32, void *, s32, void *, void *, f32);
extern void *func_L01_00447490(void *, s32, s32);
extern s32 func_L01_004561B8(void *);
extern void func_003A4F28(s32);
extern void func_L01_0044AF78(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, s32, s32, f32, s32, s32, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_L01_004AA7E8(void *, s32);
extern void func_003C2880(void *);
extern f32 func_0038DAB8(f32, f32);

/* Update of a destructible hazard. While alive it loops a sound and damages the hero when close;
   when hit it explodes, throws debris and is removed. It also turns about its z axis, except
   class 0x1B28. */
void func_L19_003B8A40(O_003B6D90 *moby) {
    S_003B6D90 *pvars;
    V4_003B6D90 offset;
    f32 hero_distance;

    if (func_L01_0044C108((u8 *)moby + 0x10) == 0) {
        return;
    }
    pvars = moby->p68;
    if (moby->b20 == 0) {
        pvars->b58 = 0x14;
        pvars->b5A = 0xE;
        if (pvars->h34 == 0) {
            pvars->health = 100.0f;
            pvars->h34 = 100;
        }
        pvars->b3E = 1;
        pvars->sound_slot = -1;
        pvars->f40 = 1.0f;
        pvars->b39 = 0;
        moby->h34 |= 0x1000;
        func_L01_004450F0(moby, 1, -1);
    } else if (moby->b20 == 1) {
        s32 sound_slot = pvars->sound_slot;
        u8 *sound;
        if (sound_slot == -1 || *(s32 *)((sound = (u8 *)((sound_slot << 7) + (s32)D_001A30B0)) + 0xDC) != (s32)moby) {
            pvars->sound_slot = func_003A52A0(0, 4, moby);
        }
        func_L01_00456BD0(moby, 3);
        hero_distance = func_0038CF38((u8 *)moby + 0x10, D_001A4C60);
        if (hero_distance < moby->f2C * 2.1f / moby->w24->f24) {
            vec_sub_ab(&offset, D_001A4C60, &moby->v10);
            func_0038CF68(&offset, &offset, 0.20000002f);
            func_L01_00446A70(*(s32 *)(D_001A4C60 + 0x2540), moby, 0x10001, D_001A4C60, &offset, 1.0f);
        }
        if (func_L01_00447490(moby, -1, 0) != 0) {
            func_L01_004450F0(moby, 2, -1);
        }
    } else if (moby->b20 == 2) {
        if (func_L01_004561B8(moby) != 0) {
            s32 sound_slot = pvars->sound_slot;
            if (sound_slot != -1) {
                u8 *sound = (u8 *)((sound_slot << 7) + (s32)D_001A30B0);
                if (*(s32 *)(sound + 0xDC) == (s32)moby && *(u8 *)(sound + 0xD0) != 0) {
                    func_003A4F28(sound_slot);
                }
            }
            pvars->sound_slot = -1;
            qzero(&offset);
            func_L01_0044AF78(moby, &offset, 0, 2.0f, 4.0f, 10, 3, 16, 4.0f, 2.0f, 9.0f, 1.0f, -1, 1, 15.0f, 1, -1, 0, 0x1010001);
            func_003A52A0(1, 0, moby);
            func_L01_00451FE0(moby, 0x3F, D_L19_001D66F0, 2.0f, 4.0f, 2.0f, 4.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            moby->h34 = (moby->h34 | 0x41) & 0xEFFF;
            moby->w98 = 0;
            func_L01_004AA7E8(moby, 1);
            func_003C2880(moby);
            return;
        }
    }
    if (moby->hAA != 0x1B28) {
        moby->yaw = func_0038DAB8(moby->yaw, D_L19_001DE668);
    }
}
/* localdecomp:end func_L19_003B8A40 */
