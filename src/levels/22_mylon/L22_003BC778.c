#include "common.h"

/* localdecomp:start func_L22_003BC778 */
__asm__(".extern D_001D545C, 4");
typedef struct { u8 pad[0x18]; u8 *f18; } S_3BC778;
extern u8 D_001BBC40[];
__asm__(".extern D_001D5570, 16");
extern u8 D_001D5570[8];
extern u8 D_001A4BE0[];
extern S_3BC778 D_L22_001E9840;
extern s32 D_001D545C;
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern void func_L01_0043B510(s32);
extern void func_L01_004A3610(u8 *, u8 *);
extern u8 *func_L01_0045B958(u8 *);
/* Returns 1 when the moby counts as activated: its progress flag or an item flag is set, the
   hero is riding or touching it (which may set the flag and save a checkpoint), or one of
   certain creatures stands on it. */
s32 func_L22_003BC778(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hero; u8 *hero_again; S_3BC778 *last_hit; S_3BC778 *last_hit_again;
    u8 *walker;
    s32 moby_class;
    if (*(s32 *)(pvars + 0x20) != 0) {
        if (D_001BBC40[moby[0xB0] + (D_001D545C << 4)] & 0x80) return 1;
    }
    if (*(s32 *)(pvars + 0x30) != 0) {
        if (D_001D5570[*(s32 *)(pvars + 0x30)] != 0) return 1;
    }
    hero = D_001A4BE0;
    if (*(u8 **)(hero + 0x35C) == moby) {
        if (*(s32 *)(hero + 0x360) >= 2) return 1;
    }
    if (func_L01_003FB640(moby + 0x10, 1, moby, *(f32 *)(moby + 0x2C) * 1.1f / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24)) != 0) {
        last_hit = &D_L22_001E9840;
        if (last_hit->f18 != 0) {
            hero_again = D_001A4BE0;
            if (last_hit->f18 == *(u8 **)(hero_again + 0x25C0) && *(u8 **)(hero_again + 0x35C) == moby) {
                if (*(s32 *)(pvars + 0x20) != 0) {
                    func_L01_0043B510(moby[0xB0]);
                    func_L01_004A3610(hero_again + 0x80, hero_again + 0x90);
                }
                return 1;
            }
            last_hit_again = &D_L22_001E9840;
            if (*(u16 *)(last_hit_again->f18 + 0x34) & 0x20) {
                walker = func_L01_0045B958(last_hit_again->f18);
                if (walker != 0 && (*(u8 **)(walker + 0x88) == moby || *(u8 **)(walker + 0x84) == moby)) {
                    moby_class = *(s16 *)(last_hit_again->f18 + 0xAA);
                    if (moby_class == 0x1A4E || moby_class == 0x1AA0 || moby_class == 0x1BD3 || moby_class == 0x16BE || moby_class == 0x1BA0) return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L22_003BC778 */
