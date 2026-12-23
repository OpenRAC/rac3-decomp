#include "common.h"

LINKER_REMNANT("asm/levels", func_L39_0059A5F8);

/* localdecomp:start func_L39_0059A638 */
/*
 * mp_local_profile_reapply: Gives the local player slot arg0 the profile that is current (index
 * D_L39_00241444) by calling mp_local_profile_assign (func_L39_0059A660). Called for each of
 * the 8 slots by the menu's setup (func_L39_006C4448).
 */
extern s32 D_L39_00241444;
__asm__(".extern D_L39_00241444, 16");
void func_L39_0059A660(s32, s32);

void func_L39_0059A638(s32 slot) {
    func_L39_0059A660(D_L39_00241444, slot);
}
/* localdecomp:end func_L39_0059A638 */

/* localdecomp:start func_L39_0059A660 */
/*
 * mp_local_profile_assign: Gives local player slot k the profile idx. Copies the profile record
 * D_001FC6B0[idx] into the shared tables of D_001A5810 at column k: the three control mappings
 * (a, b and c, three entries each; a is inverted for the 2nd and 3rd entries), a flag pair set
 * when the profile's +0x4F byte is 0, the +0x172 value and the +0x171 byte. Also records idx in
 * D_L39_00240370[k] and the profile's first word in D_L39_001A5CEC[0]. This is where a player's
 * camera and control settings take effect for a match.
 */
typedef struct { u8 a; u8 b; u8 pad2[2]; s32 c; } Slot_0059A660;
typedef struct {
    s32 first_word;
    Slot_0059A660 s[3];
    u8 pad1C[0x4F - 0x1C];
    u8 flag_4F;
    u8 pad50[0x171 - 0x50];
    u8 byte_171;
    s16 value_172;
    u8 pad174[0x1F0 - 0x174];
} E_0059A660;
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 f5;
    u8 pad6[6];
    s32 fC;
    u8 pad10[4];
    s32 b[3][4];
    s32 a[3][4];
    s32 c[3][4];
    u8 padA4[0xAE - 0xA4];
    u8 fAE[4];
} G_0059A660;
extern E_0059A660 D_001FC6B0_0059A660[];
extern s32 D_L39_00240370[] __attribute__((section(".sdata")));
extern s32 D_L39_001A5CEC[];
/* the $at macro store of retail: a scalar the assembler is told is large */
extern s32 D_L39_00241444_0059A660;
__asm__(".extern D_L39_00241444_0059A660, 16");
extern G_0059A660 D_001A5810_0059A660;

void func_L39_0059A660(s32 profile_index, s32 slot)
{
    E_0059A660 *profile;
    s32 row;

    profile = &D_001FC6B0_0059A660[profile_index];
    D_L39_00240370[slot] = profile_index;
    D_L39_001A5CEC[0] = profile->first_word;
    D_L39_00241444_0059A660 = profile_index;
    for (row = 0; row < 3; row++) {
        D_001A5810_0059A660.a[row][slot] = (row == 0) ? profile->s[0].a : profile->s[row].a ^ 1;
        D_001A5810_0059A660.b[row][slot] = profile->s[row].b;
        D_001A5810_0059A660.c[row][slot] = profile->s[row].c;
    }
    D_001A5810_0059A660.f5 = profile->flag_4F == 0;
    D_001A5810_0059A660.f4 = profile->flag_4F == 0;
    D_001A5810_0059A660.fC = profile->value_172;
    D_001A5810_0059A660.fAE[slot] = profile->byte_171;
}
/* localdecomp:end func_L39_0059A660 */
