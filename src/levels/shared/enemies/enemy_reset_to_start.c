#include "common.h"

/* localdecomp:start func_L07_00351148 */
/* follows func_L04_00362DF0 (src/levels/shared/L04_00362CE0.c) */
typedef int Q_00351148 __attribute__((mode(TI)));
extern u8 *func_00382348(void *);
extern s32 func_L01_00448FF0(u8 *);
extern s32 func_L01_00456C98(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_L01_004AA7E8(void *, s32);
extern void func_L01_004450F0(void *, s32, s32);

/* Resets the enemy to its saved start position and angles: full health, hit and target data
   cleared, sounds stopped, then state 7. */
void func_L07_00351148(u8 *moby) {
    u8 *vars;
    u8 *damage_record;
    u8 *hit_data;

    vars = *(u8 **)(moby + 0x68);
    moby[0x7F] = 0;
    damage_record = func_00382348(moby);
    *(f32 *)damage_record = *(s16 *)(damage_record + 4);
    hit_data = func_L01_00448FF0(moby);
    *(s16 *)(hit_data + 0x38) = 0;
    hit_data[7] = 0;
    hit_data[9] = 0;
    hit_data[8] = 0;
    func_L01_00456C98(moby, -1, 0, 0, 0, 0, 3, 0, 0, 0, 0.0f, 0.0f, 1.0f);
    *(s32 *)(moby + 0x98) = 0;
    moby[0xA8] = 0xFF;
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x43) & ~0x1000;
    func_L01_004AA7E8(moby, 1);
    *(Q_00351148 *)(moby + 0x10) = *(Q_00351148 *)(vars + 0x260);
    *(Q_00351148 *)(moby + 0xF0) = *(Q_00351148 *)(vars + 0x270);
    func_L01_004450F0(moby, 7, 4);
}
/* localdecomp:end func_L07_00351148 */
