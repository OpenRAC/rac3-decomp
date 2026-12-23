#include "common.h"

typedef struct { u8 pad[0x18]; u8 *moby; } S_003A9348;

/* localdecomp:start func_L08_003A9348 */
extern u8 D_1BBC40[];
extern u8 D_1D5570[8];
extern u8 D_1A4BE0[];
extern S_003A9348 D_L08_001E8A80;
extern s32 D_001D545C;
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern void func_L01_0043B510(s32);
extern void func_L01_004A3610(u8 *, u8 *);
extern u8 *func_L01_0045B958(u8 *);
/* Returns 1 when this trigger counts as activated: its progress flag or unlock byte is already
   set, the hero has been on it for two frames, or a walking moby of certain classes is standing
   on it. When the hero steps on it and pvars +0x20 is set, it also sets the progress flag and
   saves a checkpoint. Probably a floor button. */
s32 func_L08_003A9348(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hero; u8 *hero_again; S_003A9348 *contact; S_003A9348 *contact2;
    u8 *walker;
    s32 class_id;
    if (*(s32 *)(pvars + 0x20) != 0) {
        if (D_1BBC40[moby[0xB0] + (D_001D545C << 4)] & 0x80) return 1;
    }
    if (*(s32 *)(pvars + 0x30) != 0) {
        if (D_1D5570[*(s32 *)(pvars + 0x30)] != 0) return 1;
    }
    hero = D_1A4BE0;
    if (*(u8 **)(hero + 0x35C) == moby) {
        if (*(s32 *)(hero + 0x360) >= 2) return 1;
    }
    if (func_L01_003FB640(moby + 0x10, 1, moby, *(f32 *)(moby + 0x2C) * 1.1f / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24)) != 0) {
        contact = &D_L08_001E8A80;
        if (contact->moby != 0) {
            hero_again = D_1A4BE0;
            if (contact->moby == *(u8 **)(hero_again + 0x25C0) && *(u8 **)(hero_again + 0x35C) == moby) {
                if (*(s32 *)(pvars + 0x20) != 0) {
                    func_L01_0043B510(moby[0xB0]);
                    func_L01_004A3610(hero_again + 0x80, hero_again + 0x90);
                }
                return 1;
            }
            contact2 = &D_L08_001E8A80;
            if (*(u16 *)(contact2->moby + 0x34) & 0x20) {
                walker = func_L01_0045B958(contact2->moby);
                if (walker != 0 && (*(u8 **)(walker + 0x88) == moby || *(u8 **)(walker + 0x84) == moby)) {
                    class_id = *(s16 *)(contact2->moby + 0xAA);
                    if (class_id == 0x1A4E || class_id == 0x1AA0 || class_id == 0x1BD3 || class_id == 0x16BE || class_id == 0x1BA0) return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L08_003A9348 */
