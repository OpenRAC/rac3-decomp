#include "common.h"

/* localdecomp:start func_L20_003F32D0 */
#include "vu0.h"
typedef int Q_003F32D0 __attribute__((mode(TI)));
extern s32 D_L20_001DF400;
__asm__(".extern D_L20_001DF400, 4");
extern s32 D_L20_001DF404;
__asm__(".extern D_L20_001DF404, 4");
extern s32 D_L20_001DF3A0;
__asm__(".extern D_L20_001DF3A0, 4");
extern s32 D_L20_001DF3A4;
__asm__(".extern D_L20_001DF3A4, 4");
extern s32 D_L20_001DF3A8;
__asm__(".extern D_L20_001DF3A8, 4");
extern s32 func_0038DBD8(s32, s32, f32);

typedef struct {
    vu0_v4 v[0x61];
} Sub_003F32D0;

typedef struct {
    u8 pad0[0x28];
    s32 x28;
    u8 pad2C[0x16];
    s16 x42;
    s32 x44;
    u8 idx[4];
    u8 pad4C[4];
    Sub_003F32D0 sub[2];
} T_003F32D0;

/* Advances the orb's two ribbons by one frame, moving their points and branches by their
   velocities and re-attaching each branch to its ribbon, then sets the ribbon color from the
   frames left in the strike. The frames-left counter drops once per ribbon. */
void func_L20_003F32D0(u8 *moby)
{
    T_003F32D0 *pvars = *(T_003F32D0 **)(moby + 0x68);
    s32 frames_left;

    if (pvars->x42 != 0) {
        s32 m;
        s32 j;
        s32 k;
        vu0_v4 *p;
        s32 i;

        pvars->x42--;
        for (m = 0; m < 23; m++) {
            vec_add_ab(&pvars->sub[0].v[4 + m], &pvars->sub[0].v[4 + m], &pvars->sub[0].v[36 + m]);
        }
        for (j = 0; j < 4.0f; j++) {
            p = pvars->sub[0].v + j + 68;
            for (k = 0; k < 3; k++) {
                vec_add_ab(p, p, p + 16);
                p += 4;
            }
        }
        for (i = 0; i < 4; i++) {
            *(Q_003F32D0 *)&pvars->sub[0].v[64 + i] = *(Q_003F32D0 *)&pvars->sub[0].v[pvars->idx[i]];
        }
    }
    frames_left = pvars->x42;
    if (D_L20_001DF400 < frames_left) {
        pvars->x44 = func_0038DBD8(D_L20_001DF3A4, D_L20_001DF3A0,
                               (f32)(frames_left - D_L20_001DF400) / (f32)(pvars->x28 - D_L20_001DF400));
    } else if (D_L20_001DF404 < frames_left) {
        pvars->x44 = func_0038DBD8(D_L20_001DF3A8, D_L20_001DF3A4,
                               (f32)(frames_left - D_L20_001DF404) / (f32)(D_L20_001DF400 - D_L20_001DF404));
    } else {
        pvars->x44 = 0;
    }
    if (pvars->x42 != 0) {
        s32 m;
        s32 j;
        s32 k;
        vu0_v4 *p;
        s32 i;

        pvars->x42--;
        for (m = 0; m < 23; m++) {
            vec_add_ab(&pvars->sub[1].v[4 + m], &pvars->sub[1].v[4 + m], &pvars->sub[1].v[36 + m]);
        }
        for (j = 0; j < 4.0f; j++) {
            p = pvars->sub[1].v + j + 68;
            for (k = 0; k < 3; k++) {
                vec_add_ab(p, p, p + 16);
                p += 4;
            }
        }
        for (i = 0; i < 4; i++) {
            *(Q_003F32D0 *)&pvars->sub[1].v[64 + i] = *(Q_003F32D0 *)&pvars->sub[1].v[pvars->idx[i]];
        }
    }
}
/* localdecomp:end func_L20_003F32D0 */
