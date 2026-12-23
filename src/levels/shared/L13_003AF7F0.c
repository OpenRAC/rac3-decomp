#include "common.h"

/* localdecomp:start func_L13_003AF7F0 */
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0x89];
    s16 hAA;
    u8 padAC[0x54];
} M_003AF7F0;
extern s16 *D_L13_0021C2A0[];
extern s32 D_L13_001DF5D8;
__asm__(".extern D_L13_001DF5D8, 16");
extern M_003AF7F0 *D_L13_001DF59C;
__asm__(".extern D_L13_001DF59C, 16");
/* Returns the first class 0x1B39 moby in group g that is in the dormant state 0x25, or 0 if
   there is none. */
M_003AF7F0 *func_L13_003AF7F0(s32 group) {
    s16 *member = D_L13_0021C2A0[group];

    while ((group & 0xFF) != 0xFF && group <= D_L13_001DF5D8 && member != 0 && (member[-1] >= 0 || member == D_L13_0021C2A0[group])) {
        M_003AF7F0 *moby = &D_L13_001DF59C[*member & 0x7FFF];
        if (moby == 0) break;
        if (moby->hAA == 0x1B39 && moby->b20 == 0x25) {
            return moby;
        }
        member++;
    }
    return 0;
}
/* localdecomp:end func_L13_003AF7F0 */

/* localdecomp:start func_L13_003AF8C0 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) W4_003AF8C0;
typedef struct { char p0[0x10]; s32 f10; char p1[0x10]; f32 f24; char p2[0x1c]; u16 f44; } C_003AF8C0;
typedef struct Q_003AF8C0 {
    char p0[0x23];
    u8 b23;
    C_003AF8C0 *f24;
    char p28[4];
    f32 f2c;
    char p30[4];
    u16 f34;
    char p36[0x32];
    struct P_003AF8C0 *f68;
    char p6c[0x2c];
    s32 f98;
} Q_003AF8C0;
typedef struct { char p0[0x10]; W4_003AF8C0 f10; char p1[0xa0]; W4_003AF8C0 fC0; char p2[0x20]; W4_003AF8C0 fF0; } R_003AF8C0;
typedef struct P_003AF8C0 {
    char p0[0x200];
    f32 f200;
    char p1[0x3D8 - 0x204];
    s32 f3D8;
    f32 f3DC;
} P_003AF8C0;

extern f32 D_L13_001DE6F0;
__asm__(".extern D_L13_001DE6F0, 4");
extern f32 D_L13_001DE6F4;
__asm__(".extern D_L13_001DE6F4, 4");
extern f32 D_L13_001DE6FC;
__asm__(".extern D_L13_001DE6FC, 4");
extern void func_0038D308(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_004450F0(void *, s32, s32);

/* Brings a dormant Tyhrranoid in at the given position and yaw: restores collision, starts it
   small and transparent with a forward velocity, and enters the appearing state 0x26. */
void func_L13_003AF8C0(Q_003AF8C0 *moby, W4_003AF8C0 *position, f32 yaw, s32 value) {
    W4_003AF8C0 rotation;
    P_003AF8C0 *pvars;

    qzero(&rotation);
    pvars = (P_003AF8C0 *)moby->f68;
    rotation.z = yaw;
    ((R_003AF8C0 *)moby)->f10 = *position;
    ((R_003AF8C0 *)moby)->fF0 = rotation;
    func_0038D308((char *)moby + 0xC0, &rotation);
    moby->f34 = (moby->f34 & 0xFFBE);
    moby->f34 |= moby->f24->f44 & 0x1000;
    moby->f98 = moby->f24->f10;
    pvars->f3DC = D_L13_001DE6F4;
    moby->f2c = moby->f24->f24 * pvars->f3DC;
    pvars->f3D8 = value;
    func_0038CE20((char *)pvars + 0x1F0, (char *)moby + 0xC0, D_L13_001DE6F0 * 0.020000001f);
    pvars->f200 = D_L13_001DE6F0 * 0.020000001f;
    moby->b23 = (s32)(D_L13_001DE6FC * 0.020000001f * 127.0f);
    moby->f34 |= 0x2800;
    func_L01_004450F0(moby, 0x26, 0);
}
/* localdecomp:end func_L13_003AF8C0 */
