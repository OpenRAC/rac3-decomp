#include "common.h"

typedef struct {
    u8 pad0[1];
    u8 b1;
    u8 pad2[238];
} E_4B4898;
typedef struct {
    u8 pad0[0x1200];
    s32 w1200;
    u8 pad1204[0x1228 - 0x1204];
    s32 w1228;
    u8 pad122C[0x25C0 - 0x122C];
    s32 w25C0;
} S_4B4898;

/* localdecomp:start func_L02_004B8AE0 */


extern S_4B4898 D_001A4BE0;
extern u8 D_001425C0[];
extern E_4B4898 D_L02_002C31C0[];
extern void func_L01_004E6D10_004B8AE0(s32, s32);

/* If the weapon row of the item at hero +0x1228 has byte +1 set and the first item slot has a
   moby, calls func_L01_004E6D10 with that moby and the body moby (the shared level-1 version is
   empty). */
void func_L02_004B8AE0(void) {
    S_4B4898 *hero = &D_001A4BE0;
    s32 item = hero->w1228;
    if (item >= 0 && ((E_4B4898 *)((u8 *)D_L02_002C31C0 + D_001425C0[item] * 240))->b1 != 0 && hero->w1200 != 0) {
        func_L01_004E6D10_004B8AE0(hero->w1200, hero->w25C0);
    }
}
/* localdecomp:end func_L02_004B8AE0 */
