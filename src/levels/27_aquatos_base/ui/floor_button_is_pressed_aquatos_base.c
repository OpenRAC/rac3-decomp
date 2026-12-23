#include "common.h"

/* localdecomp:start func_L27_003A43A8 */
__asm__(".extern D_001D545C, 4");
typedef struct { u8 pad[0x18]; u8 *f18; } S_3A43A8;
extern u8 D_001BBC40[];
__asm__(".extern D_001D5570, 16");
extern u8 D_001D5570[8];
extern u8 D_001A4BE0[];
extern S_3A43A8 D_L27_001E83C0;
extern s32 D_001D545C;
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern void func_L01_0043B510(s32);
extern void func_L01_004A3610(u8 *, u8 *);
extern u8 *func_L01_0045B958(u8 *);
/* Returns 1 when a floor button (probably) counts as pressed: its saved progress flag or a level
   flag is set, the hero has been on it for two frames, or something touching it is the hero or a
   creature of one of five classes standing on it. If pvars +0x20 is set, the hero's touch also
   saves the flag and a checkpoint. */
s32 func_L27_003A43A8(u8 *self) {
    u8 *pvars = *(u8 **)(self + 0x68);
    u8 *hero; u8 *hero_again; S_3A43A8 *contact; S_3A43A8 *contact_again;
    u8 *walker;
    s32 moby_class;
    if (*(s32 *)(pvars + 0x20) != 0) {
        if (D_001BBC40[self[0xB0] + (D_001D545C << 4)] & 0x80) return 1;
    }
    if (*(s32 *)(pvars + 0x30) != 0) {
        if (D_001D5570[*(s32 *)(pvars + 0x30)] != 0) return 1;
    }
    hero = D_001A4BE0;
    if (*(u8 **)(hero + 0x35C) == self) {
        if (*(s32 *)(hero + 0x360) >= 2) return 1;
    }
    if (func_L01_003FB640(self + 0x10, 1, self, *(f32 *)(self + 0x2C) * 1.1f / *(f32 *)(*(u8 **)(self + 0x24) + 0x24)) != 0) {
        contact = &D_L27_001E83C0;
        if (contact->f18 != 0) {
            hero_again = D_001A4BE0;
            if (contact->f18 == *(u8 **)(hero_again + 0x25C0) && *(u8 **)(hero_again + 0x35C) == self) {
                if (*(s32 *)(pvars + 0x20) != 0) {
                    func_L01_0043B510(self[0xB0]);
                    func_L01_004A3610(hero_again + 0x80, hero_again + 0x90);
                }
                return 1;
            }
            contact_again = &D_L27_001E83C0;
            if (*(u16 *)(contact_again->f18 + 0x34) & 0x20) {
                walker = func_L01_0045B958(contact_again->f18);
                if (walker != 0 && (*(u8 **)(walker + 0x88) == self || *(u8 **)(walker + 0x84) == self)) {
                    moby_class = *(s16 *)(contact_again->f18 + 0xAA);
                    if (moby_class == 0x1A4E || moby_class == 0x1AA0 || moby_class == 0x1BD3 || moby_class == 0x16BE || moby_class == 0x1BA0) return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L27_003A43A8 */
