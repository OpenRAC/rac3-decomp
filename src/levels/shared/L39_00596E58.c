#include "common.h"

/* localdecomp:start func_L39_00596E58 */
typedef int u128_t __attribute__((mode(TI)));
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_003EB350(void *, void *);
extern void func_L01_003EB3C0(void *, void *);

/* Copies this camera's position and angles, with the pitch and yaw offsets at +0xD4 and +0xD8
   added, into a player's scripted camera. */
void func_L39_00596E58(u8 *cam, void *player) {
    f32 angles[4];
    f32 zeroed[4];
    *(u128_t *)zeroed = 0;
    zeroed[1] = *(f32 *)(cam + 0x60);
    zeroed[2] = *(f32 *)(cam + 0x40);
    *(u128_t *)angles = *(u128_t *)zeroed;
    angles[1] = func_0038DAB8(angles[1], *(f32 *)(cam + 0xD4));
    angles[2] = func_0038DAB8(angles[2], *(f32 *)(cam + 0xD8));
    func_L01_003EB350(player, cam + 0x30);
    func_L01_003EB3C0(player, angles);
}
/* localdecomp:end func_L39_00596E58 */

/* localdecomp:start func_L39_00596EE0 */
extern void func_00133100(void), func_001393E8(s32, s32, s32, s32);
extern s32 D_001A5810[];
extern s32 D_002413A0;

/* Resets the GS for the video mode: progressive 480p when that setting is on (never on PAL),
   otherwise interlaced PAL or NTSC. From rac4-decomp's func_00458670. */
void func_L39_00596EE0(void)
{
    s32 is_pal;
    func_00133100();
    is_pal = D_001A5810[0];
    if (is_pal)
        D_002413A0 = 0;
    if (D_002413A0)
        func_001393E8(0, 0, 80, 1);
    else
        func_001393E8(0, 1, is_pal ? 3 : 2, 0);
}
/* localdecomp:end func_L39_00596EE0 */
