#include "common.h"

/* localdecomp:start func_L02_004C2BA0 */
extern u8 D_001A4BE0[];
extern f32 D_L02_001DBC18;
extern void func_L02_004C2D20(s32);
extern void func_L01_004EAA80(void);
extern void func_L01_004ED188(void);
extern void func_L01_0044E740(void *);
extern void func_L01_005108C0(s32);
extern void func_L01_004E1560(void);
extern void func_L01_004E04E8(void);
extern void func_L02_004C3638(s32);
extern void func_L01_0050FED0(void);
extern void func_L01_004436F4(void *);
extern void func_L01_004E2ED0(void);
extern s32 func_L02_004D36C0(s32, s32);

/* Puts the hero in control of another body: stops firing and sounds, hides Ratchet's state,
   makes obj the body moby for the given body mode, snaps the collision capsule and changes to
   the given hero state. */
void func_L02_004C2BA0(s32 body_mode, s32 new_state, u8 *body)
{
    u8 *hero = D_001A4BE0;
    u8 *body_moby;

    if (hero[0x25E4] == body_mode)
        return;
    if (hero[0x25E4] != 0)
        func_L02_004C2D20(0);
    *(u16 *)(body + 0x34) &= 0xFFBE;
    func_L01_004EAA80();
    hero[0x25E6] = 1;
    func_L01_004ED188();
    *(u8 **)(hero + 0x25C0) = *(u8 **)(hero + 0xBF8);
    func_L01_0044E740(hero + 0x1B90);
    func_L01_0044E740(hero + 0x1CE0);
    *(s32 *)(*(u8 **)(hero + 0x25C0) + 0x9C) = -1;
    func_L01_005108C0(1);
    func_L01_004E1560();
    func_L01_004E04E8();
    hero[0x25E4] = body_mode;
    *(u8 **)(hero + 0xBF4) = body;
    *(u8 **)(hero + 0x25C0) = body;
    if ((body_mode & 0xFF) == 2)
        *(f32 *)(hero + 0x16CC) = D_L02_001DBC18;
    func_L02_004C3638(1);
    body_moby = *(u8 **)(hero + 0x25C0);
    *(u16 *)(body_moby + 0x34) |= 6;
    *(f32 *)(hero + 0xC00) = 1.0f;
    *(f32 *)(hero + 0xC04) = 1.0f;
    func_L01_0050FED0();
    func_L01_004436F4(*(u8 **)(hero + 0x25C0));
    func_L01_004E2ED0();
    func_L02_004D36C0(new_state, 2);
}
/* localdecomp:end func_L02_004C2BA0 */
