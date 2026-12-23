#include "common.h"

/* localdecomp:start func_L35_003A5780 */
typedef int u128_003A5780 __attribute__((mode(TI)));
extern u8 *func_003C24B0(s32, s32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 D_L35_001DEA74;
extern f32 D_L35_001DEA84;
extern f32 D_L35_001DEA98_003A5780;
extern const s32 D_L35_001DEA9C;
__asm__(".extern D_L35_001DEA74, 4");
__asm__(".extern D_L35_001DEA84, 4");
__asm__(".extern D_L35_001DEA98_003A5780, 4");
__asm__(".extern D_L35_001DEA9C, 4");

/* Spawns a rocket at pos flying at angle ang in the x/z plane, with its starting velocity,
   acceleration and lifetime. Returns the moby, or 0 if none is free. */
u8 *func_L35_003A5780(void *pos, f32 angle) {
    u8 *moby = func_003C24B0(0x19FB, 0x80);
    u8 *pvars;

    if (moby == 0) {
        return 0;
    }
    moby[0x30] = 0xFF;
    *(s16 *)(moby + 0x32) = 0x40;
    pvars = *(u8 **)(moby + 0x68);
    *(f32 *)(moby + 0x2C) = D_L35_001DEA84 * *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    *(u128_003A5780 *)(moby + 0x10) = *(u128_003A5780 *)pos;
    *(f32 *)(pvars + 0x20) = angle;
    *(f32 *)(pvars + 0x10) = func_0038D098(angle) * D_L35_001DEA98_003A5780;
    *(f32 *)(pvars + 0x18) = func_0038D0B0(*(f32 *)(pvars + 0x20)) * D_L35_001DEA98_003A5780;
    *(s32 *)(pvars + 0x14) = 0;
    *(f32 *)(pvars + 0x00) = func_0038D098(*(f32 *)(pvars + 0x20)) * D_L35_001DEA74;
    *(f32 *)(pvars + 0x08) = func_0038D0B0(*(f32 *)(pvars + 0x20)) * D_L35_001DEA74;
    *(s32 *)(pvars + 0x28) = -1;
    *(s32 *)(pvars + 0x24) = D_L35_001DEA9C;
    *(s32 *)(pvars + 0x04) = 0;
    return moby;
}
/* localdecomp:end func_L35_003A5780 */

/* localdecomp:start func_L35_003A5878 */
/* Raises the height (+8) of every active 0x20-byte entry in the moby's pvars by rise, capped at
   max_height. */
void func_L35_003A5878(void *moby, f32 rise, f32 max_height) {
    f32 height;
    s32 i;
    void *pvars;
    void *entry;

    if (moby != 0) {
        pvars = *(void **)((u8 *)moby + 0x68);
        entry = pvars + 0x60;
        if (pvars != 0) {
            i = 0;
            if ((*(s32 *)((u8 *)pvars + 0x20)) > 0) {
                do {
                    if ((*(s32 *)((u8 *)entry + 0x14)) != -1) {
                        height = (*(f32 *)((u8 *)entry + 8)) + rise;
                        *(f32 *)((u8 *)entry + 8) = height;
                        if (max_height < height) {
                            *(f32 *)((u8 *)entry + 8) = max_height;
                        }
                    }
                    i += 1;
                    entry += 0x20;
                } while (i < (*(s32 *)((u8 *)pvars + 0x20)));
            }
        }
    }
}
/* localdecomp:end func_L35_003A5878 */

/* localdecomp:start func_L35_003A58E8 */
void func_L35_003A5978(void *);
void func_L35_003A5E20(void *);
void func_L35_003A5F00(void *);
void func_L35_003A60F0(void *);
void func_L35_003A6240(void *);

/* Update of the rising hazard (probably acid or lava): runs the init, waiting or rising state,
   then rebuilds the surface and checks whether the hero is in it. */
void func_L35_003A58E8(void *moby) {
    u8 state;

    state = *(u8 *)((u8 *)moby + 0x20);
    switch (state) {                              /* irregular */
    case 0:
        func_L35_003A5F00(moby);
        break;
    case 1:
        func_L35_003A6240(moby);
        break;
    case 2:
        func_L35_003A60F0(moby);
        break;
    }
    func_L35_003A5978(moby);
    func_L35_003A5E20(moby);
}
/* localdecomp:end func_L35_003A58E8 */
