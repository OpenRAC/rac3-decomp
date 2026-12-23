#include "common.h"

typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
} S_3AC810;

/* localdecomp:start func_L13_003ADAD0 */
typedef struct A_003ADAD0 {
    u8 pad0[0x10];
    u8 b10;
    u8 pad11[0x1F];
    f32 f30;
    f32 f34;
    u8 pad38[4];
    f32 f3C;
    u8 pad40[8];
    u8 b48;
    u8 pad49;
    s16 h4A;
    u8 pad4C[0x2B];
    u8 b77;
    u8 pad78[0x38];
    f32 fB0;
} A_003ADAD0;

typedef struct B_003ADAD0 {
    u8 pad0[4];
    s16 h4;
    u8 pad6[2];
    u8 b8;
    u8 b9;
    u8 padA[4];
    u8 bE;
    u8 bF;
    f32 f10;
    u8 pad14[0x14];
    u8 b28;
    u8 pad29;
    u8 b2A;
} B_003ADAD0;

typedef struct C_003ADAD0 {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    u8 pad14[0x18];
    f32 f2C;
    f32 f30;
    f32 f34;
    u8 pad38[0xB4];
    s32 wEC;
} C_003ADAD0;


extern s32 D_L13_001DF0C0;
extern s32 D_L13_001D67C4;
extern s32 D_001D545C;
extern f32 D_L13_001DE650;
extern u8 D_L13_001DE654;
extern f32 D_L13_001DE69C;
extern f32 D_L13_001DE6A0;
__asm__(".extern D_L13_001DE650, 4");
__asm__(".extern D_L13_001DE654, 1");
__asm__(".extern D_L13_001DE69C, 4");
__asm__(".extern D_L13_001DE6A0, 4");
extern S_3AC810 *func_L01_0043B548(s32, s32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern void func_L01_004AA7E8(u8 *, s32);
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00456160(u8 *, u8 *);
extern void func_L13_003ADA98(u8 *a, u8 *b);

/* Sets up the Tyhrranoid on its first update: health, damage, knockback and walker settings, the
   starting state and, when flying, the class 0x1C8E pack it wears. Returns 0 if class 0x19E1's
   routine takes the moby over instead. */
s32 func_L13_003ADAD0(u8 *moby) {
    u8 *pvars;
    A_003ADAD0 *hit_block;
    B_003ADAD0 *damage_record;
    C_003ADAD0 *walker;
    u8 *ptr;
    S_3AC810 *handlers;
    s32 i;

    pvars = *(u8 **)(moby + 0x68);
    if (D_L13_001DF0C0 == 0) {
        D_L13_001D67C4 = 0;
    }
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    hit_block = (A_003ADAD0 *)(pvars + 0x70);
    hit_block->f30 = 1.5f;
    hit_block->b48 = 0xFF;
    hit_block->b10 = 0x22;
    hit_block->b77 = 1;
    hit_block->f34 = 0.5f;
    hit_block->f3C = 0.15f;
    hit_block->fB0 = 1.0f;
    pvars[0xB9] = 1;
    if (D_001D545C != 0xD) {
        *(f32 *)(pvars + 0xB0) = *(f32 *)(moby + 0x18) - 32.0f;
    }
    if (D_001D545C == 0xC) {
        hit_block->h4A = 0x280B;
    }
    damage_record = (B_003ADAD0 *)(pvars + 0x30);
    damage_record->b28 = 0x14;
    damage_record->b2A = 0xE;
    damage_record->f10 = 1.5f;
    damage_record->bE = 1;
    damage_record->bF = 0;
    damage_record->b8 = 1;
    damage_record->b9 = 1;
    if (damage_record->h4 == 0) {
        damage_record->h4 = (s16)D_L13_001DE650;
        *(f32 *)(pvars + 0x30) = (f32)*(s16 *)(pvars + 0x34);
    }
    ptr = pvars + 0x44;
    for (i = 0; i < 2; i++) {
        if (ptr[i] == 0) {
            ptr[i] = D_L13_001DE654;
        }
    }
    walker = (C_003ADAD0 *)(pvars + 0x150);
    walker->f0 = 1.5f;
    walker->f4 = 0.5f;
    walker->wEC = 0;
    walker->f8 = 0.5f;
    walker->fC = 0.5f;
    walker->f10 = 1.5707964f;
    walker->f2C = 0.0039200001f;
    walker->f34 = D_L13_001DE69C;
    walker->f30 = D_L13_001DE6A0 * 0.017453292f;
    if (pvars[0x3AC] != 0) {
        *(u16 *)(moby + 0x34) = *(u16 *)(moby + 0x34) | 0x8000;
    }
    pvars[0x5E] = 0;
    pvars[0x5F] = 0;
    if (*(s32 *)(pvars + 0x260) > 0) {
        handlers = func_L01_0043B548(0x19E1, 0x6C);
        *(s32 *)(pvars + 0x260) = -1;
        if (moby[0x43] != 0) {
            func_003C3A10(moby, 0, 0, 0);
        }
        pvars[0x26E] = 0x24;
        pvars[0x26F] = 4;
        handlers->f0(moby);
        return 0;
    }
    if (*(s32 *)(pvars + 0x3D4) != 0) {
        func_L01_004450F0(moby, 0x25, 0x25);
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        func_L01_004AA7E8(moby, 1);
    } else {
        func_L13_003ADA98(moby, pvars);
        if (*(s32 *)(pvars + 0x3C0) != 0) {
            func_L01_004450F0(moby, 0x23, 3);
            if (moby[0x43] != 0xB) {
                func_003C3A10(moby, 0xB, 0, 0x32);
            }
        }
    }
    if (moby[0x95] == 0) {
        ptr = func_003C24B0(0x1C8E, 0x80);
        *(u8 **)(pvars + 0x3E0) = ptr;
        if (ptr != 0) {
            func_L01_00456160(ptr, moby);
            *(f32 *)(*(u8 **)(pvars + 0x3E0) + 0x2C) = *(f32 *)(*(u8 **)(*(u8 **)(pvars + 0x3E0) + 0x24) + 0x24) * 1.25f;
        }
    }
    *(s32 *)(pvars + 0x3E8) = 0;
    return 1;
}
/* localdecomp:end func_L13_003ADAD0 */
