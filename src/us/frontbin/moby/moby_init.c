#include "common.h"
#include "names/us/frontbin.h"
#include "structs/moby.h"
#include "structs/moby_types.h"

/* NTSC-U version of `moby_init`: no 0.8333333f (50/60 Hz) fallback for f48. */
/* localdecomp:start func_U_003BD0D8 */
extern void moby_anim_keys();
extern void fill_words();
typedef struct {
    /* 0x00 */ u8 unk_00[0x6];
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07[5];
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 unk_0D;
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x10];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 unk_28[0x18];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u16 unk_44;
    /* 0x46 */ u8 unk_46;
    /* 0x47 */ u8 unk_47;
    /* 0x48 */ MobyInitMobyAnimSeqHead *unk_48;
} MobyClassDef;
typedef struct {
    u8 unk_00[0x21]; u8 unk_21; u8 unk_22; u8 unk_23; MobyClassDef *unk_24; u8 unk_28[4]; f32 unk_2C; u8 unk_30[4]; u16 unk_34;
    s16 unk_36; long unk_38; u8 unk_40[8]; f32 unk_48; f32 unk_4C; u8 unk_50[0x11]; u8 unk_61; u8 unk_62; u8 unk_63; s32 unk_64;
    u8 unk_68[4]; u8 unk_6C; u8 unk_6D; u8 unk_6E; u8 unk_6F; s32 unk_70; s32 unk_74; s32 unk_78; u8 unk_7C[2]; u8 unk_7E;
    u8 unk_7F[0x19]; s32 unk_98; u8 unk_9C[8]; u8 unk_A4; u8 unk_A5; u8 unk_A6; u8 unk_A7; u8 unk_A8; u8 unk_A9; s16 unk_AA;
    s32 unk_AC; u8 unk_B0[0xD]; u8 unk_BD; u8 unk_BE[0x42];
} MobyInstance;
extern u8 moby_class_slots_us[];
extern s16 moby_class_ids_us[];
extern s32 moby_unloaded_class_update_funcs_us[];
extern s32 moby_class_update_funcs_us[];
extern MobyClassDef *D_U_002D67C0[];
extern u32 D_U_001DA51C;
__asm__(".extern D_U_001DA51C, 16");
/* Clears a moby and initializes it as class oclass: default opacity, tint, scale and light
   values, plus the class's update function, model data, animation and collision. A class that is
   not loaded gets only its update function and is flagged as such. */
void moby_init(struct Moby *moby, s32 idx) {
    MobyInstance *p = (MobyInstance *)moby;
    MobyClassDef *s;
    u8 c;
    fill_words(p, 0, 0x100);
    p->unk_22 = moby_class_slots_us[idx];
    c = p->unk_22;
    p->unk_23 = 0x80;
    p->unk_A8 = 0xFF;
    p->unk_21 = 0xFF;
    p->unk_61 = 0xFF;
    p->unk_62 = 0xFF;
    p->unk_38 = 0x40404000000000;
    p->unk_36 = 0x7F80;
    p->unk_AC = ((s32)((u32)p - D_U_001DA51C) >> 8) << 16;
    p->unk_AA = idx;
    p->unk_6E = 0;
    p->unk_6C = 0xFF;
    p->unk_A4 = 0x7F;
    p->unk_A6 = 0x80;
    p->unk_6D = 0xFF;
    p->unk_A5 = 0x7F;
    p->unk_A7 = 0x80;
    if (moby_class_ids_us[c] != idx) {
        p->unk_34 |= 5;
        p->unk_24 = 0;
        p->unk_98 = 0;
        p->unk_64 = moby_unloaded_class_update_funcs_us[p->unk_22];
        if (p->unk_64 == 0) p->unk_34 |= 2;
        return;
    }
    p->unk_64 = moby_class_update_funcs_us[c];
    if (p->unk_64 == 0) p->unk_34 |= 2;
    s = D_U_002D67C0[p->unk_22];
    p->unk_24 = s;
    p->unk_62 = s->unk_0E;
    p->unk_34 |= s->unk_44;
    p->unk_98 = s->unk_10;
    p->unk_2C = s->unk_24;
    p->unk_48 = 1.0f;
    p->unk_4C = 1.0f;
    if (s->unk_40) {
        p->unk_34 |= 0x10;
        p->unk_78 = s->unk_40;
    }
    if (p->unk_24->unk_0F) {
        p->unk_6F = 0x18;
        p->unk_34 |= 0x400;
        p->unk_70 = 0;
        p->unk_74 = 0;
        p->unk_BD = 0;
    }
    if (p->unk_24->unk_06) p->unk_63 = 0x18;
    if (p->unk_24->unk_48) {
        moby_anim_keys(p);
        if (p->unk_24->unk_48->unk_10 >= 2) p->unk_34 &= ~2;
        if (p->unk_24->unk_0C == 1) {
            if (p->unk_24->unk_48->unk_10 < 2) {
                p->unk_48 = 0.0f;
                if (p->unk_24->unk_48->unk_11 < 0) p->unk_34 |= 0x40;
            }
        }
    }
    p->unk_7E |= p->unk_24->unk_47;
}
/* localdecomp:end func_U_003BD0D8 */
