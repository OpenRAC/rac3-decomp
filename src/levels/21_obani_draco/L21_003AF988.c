#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L21_003AF988 */
extern u8 D_L21_001E1700[];
extern s32 D_L21_001DE8C0;
extern u8 D_L21_001DCF40;
extern f32 D_L21_001DCF50;
__asm__(".extern D_L21_001DE8C0, 4");
__asm__(".extern D_L21_001DCF50, 4");
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern s32 func_L01_00452860(void *, void *, s32);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void func_L21_003AFBA8(void *);
extern void func_L01_00456BD0(void *, s32);
extern void func_L01_00456C98(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_L01_00451DF8(u8 *, void *, s32, s32, f32);

/* Per-frame senses and damage of the enemy: probes the ground when near the camera or hero,
   updates infection and damage, joins the enemy roster while alive (team 5 when infected, else
   3) and in state 4 looks for a target every eighth frame. */
void func_L21_003AF988(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L21_001E1700, moby + 0x10) < 1024.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x1E;
        }
    }
    func_L01_00452860(moby, pvars + 0x30, 0);
    func_L01_00452FB0(moby, pvars + 0xD0, 0, 0, 0);
    if (pvars[0x3E] == 2) {
        func_L21_003AFBA8(moby);
    }
    if ((*(unsigned long *)(moby + 0x30) & ((unsigned long)0x8208 << 29)) != ((unsigned long)0x8200 << 23) || *(s32 *)(moby + 0x98) != 0) {
        if (0.0f < *(f32 *)(pvars + 0x30)) {
            if (pvars[0x5F] != 0) {
                func_L01_00456BD0(moby, 5);
            } else {
                func_L01_00456BD0(moby, 3);
            }
        }
    }
    if (moby[0x20] == 4 && (*(s16 *)(moby + 0xB2) + 8) % 8 == D_L21_001DE8C0 % 8) {
        if (pvars[0x5F] != 0) {
            func_L01_00456C98(moby, -1, (s32)&D_L21_001DCF40, 0, 0, 0, 3, 0, 0, 0, D_L21_001DCF50, 10.0f, 1.0f);
        } else {
            func_L01_00456C98(moby, -1, (s32)&D_L21_001DCF40, 0, 0, 0, 2, 0, 0, 0, D_L21_001DCF50, 10.0f, 1.0f);
        }
    }
    func_L01_00451DF8(moby, pvars + 0x280, 2, 1, 2.5f);
}
/* localdecomp:end func_L21_003AF988 */

/* localdecomp:start func_L21_003AFBA8 */
extern u8 *func_00382348(void *);
extern u8 *func_L01_00448FF0(u8 *);
extern void func_L01_004AA7E8(void *, s32);
extern s32 func_L01_004AA710(void *, s32);
extern void func_003A4F28(s32);
extern void func_L01_004443E8(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L21_003B00A0(void *, s8);
extern void func_L21_003B00C0(void *, s8);
/* Resets the enemy: restores full health, clears its targeting, hides it without collision,
   stops its sounds, then puts it in state 1, substate 4. */
void func_L21_003AFBA8(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *damage_record;
    u8 *target_record;
    s32 i;
    moby[0x7F] = 0;
    damage_record = func_00382348(moby);
    *(f32 *)(damage_record + 0) = (f32)*(s16 *)(damage_record + 4);
    target_record = func_L01_00448FF0(moby);
    *(s16 *)(target_record + 0x38) = 0;
    target_record[0x7] = 0;
    target_record[0x9] = 0;
    target_record[0x8] = 0;
    damage_record[0xE] = 1;
    damage_record[0x2F] = 0;
    ((s32 (*)(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32))func_L01_00456C98)(moby, -1, 0, 0, 0, 0, 3, 0, 0, 0, 0.0f, 0.0f, 1.0f);
    *(s32 *)(moby + 0x98) = 0;
    moby[0xA8] = 0xFF;
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
    func_L01_004AA7E8(moby, 1);
    for (i = 0; i < 0x34; i++) {
        if (func_L01_004AA710(moby, i) != 0) {
            func_003A4F28(i);
        }
    }
    func_L21_003B00A0(moby, 0);
    func_L21_003B00C0(moby, -1);
    if (moby[0x20] != 0) {
        func_L01_004443E8(moby, 0, 3);
        moby[0x7F] = 0;
    }
    func_L01_004450F0(moby, 1, 4);
}
/* localdecomp:end func_L21_003AFBA8 */
