#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003E5520(void);
extern void func_003E55B8(void);
extern s32 func_003E56E0(void);
extern void func_003E54E0(s32);
extern void func_003E5070(f32 *, f32);
extern s32 func_003E5090(s32);
extern s32 func_003E51F8(s32);
extern s32 func_003E5360(s32);
/* --- end of declarations from other files --- */

/* declarations of 3E4D10.c's earlier functions */
typedef struct { s32 x0, x4, x8, xC; } S_3DF038;
extern S_3DF038 D_001DA938[];
extern u8 D_001D9554;
extern u8 D_001D9566;
extern s32 D_001D9550;
extern s32 func_003E7838(s32, s32, s32);
extern s32 func_003E4F30(s32);
extern void func_003E4EA8();

/* localdecomp:start func_003E4EA8 */
extern s32 D_001D9550;
extern u8 D_001D9566;
extern void func_003E4D70(s32);
extern void func_003E3E40(void);
extern void func_003E4440(void);
extern void func_003E4508(void);
extern s32 func_003E7838(s32, s32, s32);
/* Per-frame update of the health HUD screen: counts its timer down and redraws icons, health and
   experience while it runs, and hides the container once it is over. */
void func_003E4EA8(void) {
    if (D_001D9550 != 0 && D_001D9566 == 0) {
        D_001D9550--;
        func_003E4D70(0x90000);
        func_003E3E40();
        func_003E4440();
        func_003E4508();
    } else {
        func_003E7838(0x90000, 1, 0);
    }
}
/* localdecomp:end func_003E4EA8 */

/* localdecomp:start func_003E4F10 */
extern u8 D_001D9554;
extern s32 func_003E85A8();
/* Stop callback of the health HUD screen: marks the HUD as not built and releases root slot 7. */
void func_003E4F10(void) {
    D_001D9554 = 0;
    func_003E85A8(7);
}
/* localdecomp:end func_003E4F10 */

/* localdecomp:start func_003E4F30 */
typedef struct { u8 b[16]; } V16_3DF9E0;
extern void func_003E4588(s32);
extern void func_003E4F10(void);
extern void func_003E4EA8(void);
extern s32 func_003E6FA0(s32 *, s32, s32, s32, s32, s32);
extern s32 D_001DA780;
extern s32 D_001DA7A0;
extern s32 D_001DA7C0;
extern s32 D_001DA7E0;
extern s32 D_001DA768[2];
extern s32 D_001DA788[2];
extern s32 D_001DA7A8[2];
extern s32 D_001DA7C8[2];
extern V16_3DF9E0 D_001D9568[];
/* Returns the health HUD screen record for index idx, constructing the four records with their
   start, stop and update callbacks on first use. */
s32 func_003E4F30(s32 idx) {
    V16_3DF9E0 screens;
    if (D_001DA780 == 0) {
        func_003E6FA0(D_001DA768, (s32)func_003E4588, (s32)func_003E4F10, (s32)func_003E4EA8, 0, 0);
        D_001DA780 = 1;
    }
    if (D_001DA7A0 == 0) {
        func_003E6FA0(D_001DA788, (s32)func_003E4588, (s32)func_003E4F10, (s32)func_003E4EA8, 0, 0);
        D_001DA7A0 = 1;
    }
    if (D_001DA7C0 == 0) {
        func_003E6FA0(D_001DA7A8, (s32)func_003E4588, (s32)func_003E4F10, (s32)func_003E4EA8, 0, 0);
        D_001DA7C0 = 1;
    }
    if (D_001DA7E0 == 0) {
        func_003E6FA0(D_001DA7C8, (s32)func_003E4588, (s32)func_003E4F10, (s32)func_003E4EA8, 0, 0);
        D_001DA7E0 = 1;
    }
    screens = D_001D9568[0];
    return *(s32 *)(screens.b + (idx << 2));
}
/* localdecomp:end func_003E4F30 */

/* localdecomp:start func_003E5070 */
/* Lowers *p to a when a is smaller. */
void func_003E5070(f32 *value, f32 limit) {
    *value = (limit < *value) ? limit : *value;
}
/* localdecomp:end func_003E5070 */

/* localdecomp:start func_003E5090 */
extern void *func_003E6C08();
extern s32 func_003E6DE8();
extern s32 func_003E6CC0();
extern s32 func_003E58F8();
extern void func_003E6348(void **, s32, s32);
extern void *func_003F1CA8();
extern s32 func_003F2388();
extern void func_003E73A0(s32);
extern s32 func_003E73A8();
/* Creates a model element with the given id on the current GUI page: allocates it from the
   element pool, constructs it and registers it. Returns 1 on success, 0 if the id is taken or
   anything fails. */
s32 func_003E5090(s32 id) {
    S_3DF038 *p;
    S_3DF038 *q;
    s32 ok = 0;
    s32 page;
    s32 block;
    s32 element;
    s32 size;
    s32 free_pool;
    s32 pool;
    q = D_001DA938;
    if (!q->x4) q = func_003E6C08();
    page = func_003E6DE8(q);
    func_003E73A0(0x48);
    size = func_003E73A8();
    if (page != 0) {
        if (func_003E58F8(page, id) == 0) {
            p = D_001DA938;
            if (p->x4) q = p;
            else q = func_003E6C08(p);
            pool = func_003E6CC0(q, 1);
            block = (*(s32 (**)(s32, s32))(*(s32 *)pool + 8))(pool, size);
            if (block != 0) {
                element = (s32)func_003F1CA8(func_003F2388(0x48, block));
                ok = ((s32 (*)())func_003E6348)(page, element, id) != 0;
                if (ok == 0) {
                    (*(void (**)(s32, s32))(*(s32 *)(element + 8) + 8))(element, 2);
                    p = D_001DA938;
                    if (p->x4) q = p;
                    else q = func_003E6C08(p);
                    free_pool = func_003E6CC0(q, 1);
                    (*(s32 (**)(s32, s32))(*(s32 *)free_pool + 0xC))(free_pool, block);
                }
            }
        }
    }
    return ok;
}
/* localdecomp:end func_003E5090 */

/* localdecomp:start func_003E51F8 */
extern void *func_003E6C08();
extern s32 func_003E6DE8();
extern s32 func_003E6CC0();
extern s32 func_003E58F8();
extern void func_003E6348(void **, s32, s32);
extern void *func_003EF110();
extern s32 func_003F2388();
extern void func_003E73A0(s32);
extern s32 func_003E73A8();
/* Creates a sprite element with the given id on the current GUI page: allocates it from the
   element pool, constructs it and registers it. Returns 1 on success, 0 if the id is taken or
   anything fails. */
s32 func_003E51F8(s32 id) {
    S_3DF038 *p;
    S_3DF038 *q;
    s32 ok = 0;
    s32 page;
    s32 block;
    s32 element;
    s32 size;
    s32 free_pool;
    s32 pool;
    q = D_001DA938;
    if (!q->x4) q = func_003E6C08();
    page = func_003E6DE8(q);
    func_003E73A0(0x54);
    size = func_003E73A8();
    if (page != 0) {
        if (func_003E58F8(page, id) == 0) {
            p = D_001DA938;
            if (p->x4) q = p;
            else q = func_003E6C08(p);
            pool = func_003E6CC0(q, 1);
            block = (*(s32 (**)(s32, s32))(*(s32 *)pool + 8))(pool, size);
            if (block != 0) {
                element = (s32)func_003EF110(func_003F2388(0x54, block));
                ok = ((s32 (*)())func_003E6348)(page, element, id) != 0;
                if (ok == 0) {
                    (*(void (**)(s32, s32))(*(s32 *)(element + 8) + 8))(element, 2);
                    p = D_001DA938;
                    if (p->x4) q = p;
                    else q = func_003E6C08(p);
                    free_pool = func_003E6CC0(q, 1);
                    (*(s32 (**)(s32, s32))(*(s32 *)free_pool + 0xC))(free_pool, block);
                }
            }
        }
    }
    return ok;
}
/* localdecomp:end func_003E51F8 */

/* localdecomp:start func_003E5360 */
typedef struct { u8 pad[8]; s32 (*f8)(); s32 (*fC)(); } VT_3DFE10;
typedef struct { VT_3DFE10 *vt; } O_3DFE10;
typedef struct { u8 pad[8]; VT_3DFE10 *vt; } D_3E5360;
extern void *func_003E6C08();
extern s32 func_003E6DE8();
extern void func_003E73A0(s32);
extern s32 func_003E73A8(void);
extern s32 func_003E58F8();
extern s32 func_003E6CC0();
extern s32 func_003F2388(s32, s32);
extern void *func_003EFF18();
extern void func_003E6348(void **, s32, s32);
/* Creates a text element with the given id on the current GUI page: allocates it from the
   element pool, constructs it and registers it. Returns 1 on success, 0 if the id is taken or
   anything fails. */
s32 func_003E5360(s32 id) {
    S_3DF038 *p;
    S_3DF038 *q;
    s32 page, size, block, ok;
    D_3E5360 *element;
    O_3DFE10 *pool;
    ok = 0;
    q = D_001DA938;
    if (!q->x4) q = func_003E6C08();
    page = func_003E6DE8(q);
    func_003E73A0(0x64);
    size = func_003E73A8();
    if (page != 0) {
        if (func_003E58F8(page, id) == 0) {
            p = D_001DA938;
            if (p->x4) q = p; else q = func_003E6C08(p);
            pool = (O_3DFE10 *)func_003E6CC0(q, 1);
            block = pool->vt->f8(pool, size);
            if (block != 0) {
                element = func_003EFF18(func_003F2388(0x64, block));
                ok = ((s32 (*)())func_003E6348)(page, element, id) != 0;
                if (ok == 0) {
                    ((void (*)())element->vt->f8)(element, 2);
                    p = D_001DA938;
                    if (p->x4) q = p; else q = func_003E6C08(p);
                    pool = (O_3DFE10 *)func_003E6CC0(q, 1);
                    pool->vt->fC(pool, block);
                }
            }
        }
    }
    return ok;
}
/* localdecomp:end func_003E5360 */

LINKER_REMNANT("asm/remnants", func_003E54C8);

/* localdecomp:start func_003E54E0 */
extern u8 D_001D9580;
extern s32 D_001D9578;
extern s32 func_003E7838(s32, s32, s32);
/* Shows the bolt HUD (element 0x10000) for a number of frames, 0 hiding it, when the HUD is
   built. */
void func_003E54E0(s32 frames) {
    if (D_001D9580 != 0) {
        D_001D9578 = frames;
        func_003E7838(0x10000, 1, frames != 0);
    }
}
/* localdecomp:end func_003E54E0 */

LINKER_REMNANT("asm/remnants", func_003E5510);

extern u8 D_001A71C4[];
extern s32 D_001D5B90;
extern s32 D_001D5B94;
extern s32 D_001D9C08;
extern s32 D_001D9C0C;
extern s32 D_001D9C10;
extern s32 D_001D9C14;
extern s32 D_001D9C38;
extern s32 D_001D9C40;
extern s16 D_001D9EB4;
extern s16 D_001D9EB6;
extern s16 D_001D9EB8;
extern s16 D_001D9EBA;
extern s16 D_001D9EBC;
/* localdecomp:start func_003E5520 */
/* large data: retail reaches these with lui/%lo through $at */
__asm__(".extern D_001D9C08_003E5520, 16");
__asm__(".extern D_001D9C0C_003E5520, 16");
__asm__(".extern D_001D9C10_003E5520, 16");
__asm__(".extern D_001D9C14_003E5520, 16");
__asm__(".extern D_001D9C38_003E5520, 16");
__asm__(".extern D_001D9EB4_003E5520, 16");
__asm__(".extern D_001D9EB6_003E5520, 16");
__asm__(".extern D_001D9EB8_003E5520, 16");
__asm__(".extern D_001D9EBA_003E5520, 16");
__asm__(".extern D_001D9EBC_003E5520, 16");
__asm__(".extern D_001D52FC_003E5520, 16");
extern void *D_001D52FC_003E5520;
extern s32 D_001D9C08_003E5520;
extern s32 D_001D9C0C_003E5520;
extern s32 D_001D9C10_003E5520;
extern s32 D_001D9C14_003E5520;
extern s32 D_001D9C38_003E5520;
extern s16 D_001D9EB4_003E5520;
extern s16 D_001D9EB6_003E5520;
extern s16 D_001D9EB8_003E5520;
extern s16 D_001D9EBA_003E5520;
extern s16 D_001D9EBC_003E5520;
/* Zeroes a group of HUD state words. While the hero's body kind is 1 (Clank), with no held pad
   bit 0x10 and neither D_001D5B90 nor D_001D5B94 equal to 4, also zeroes five counters at
   D_001D9EB4. Same code as boot_elf's func_003E58D8. */
void func_003E5520(void) {
    D_001D9C08_003E5520 = 0;
    D_001D9C10_003E5520 = 0;
    D_001D9C14_003E5520 = 0;
    D_001D9C0C_003E5520 = 0;
    D_001D9C38_003E5520 = 0;
    D_001D9C40 = 0;
    if ((D_001A71C4[0] == 1) && !((*(s32 *)((u8 *)D_001D52FC_003E5520 + 0x1A0)) & 0x10) && (D_001D5B94 != 4) && (D_001D5B90 != 4)) {
        D_001D9EB4_003E5520 = 0;
        D_001D9EB6_003E5520 = 0;
        D_001D9EB8_003E5520 = 0;
        D_001D9EBA_003E5520 = 0;
        D_001D9EBC_003E5520 = 0;
    }
}
/* localdecomp:end func_003E5520 */

/* func_003E55B8 (frontbin): PAL matching candidate.
   Based on the US draft (rac3-uya-decomp func_003E0068, commit 13cf5c5) with the
   names moved to the PAL addresses.  The US build needed the single-function
   override @ps2as; here the file's own flags (-mvu0-use-vf0-vf2 -O2 -G8
   -fopt-stack -mno-check-zero-division) have to produce the retail bytes, so
   the globals the retail touches with %hi/%lo (large data) are declared with a
   .extern size above -G8, and the ones the retail touches with $gp (small data)
   with a size of 4.  The frame-counter threshold is the PAL constant 0x2EE. */

/* large data: the retail reaches these with lui/lw (or lui/addiu) */
__asm__(".extern D_001D52FC_003E55B8, 16");
__asm__(".extern D_001D9D00_003E55B8, 16");
__asm__(".extern D_001D4C38_003E55B8, 16");
__asm__(".extern D_001D5BC4_003E55B8, 16");
__asm__(".extern D_001DA580_003E55B8, 16");
__asm__(".extern D_001D9110_003E55B8, 16");
/* small data: the retail reaches these with $gp */
__asm__(".extern D_001D95C8_003E55B8, 4");
__asm__(".extern D_001D4C38_gp_003E55B8, 4");
__asm__(".extern D_001D545C_003E55B8, 4");

extern u8 *D_001D52FC_003E55B8;
extern s32 D_001D95C8_003E55B8;
extern s32 D_001D4C38_gp_003E55B8;
extern s32 D_001D4C38_003E55B8;
extern s32 D_001D545C_003E55B8;
extern s32 D_001D9D00_003E55B8;
extern s32 D_001D5BC4_003E55B8;
extern s32 D_001DA580_003E55B8;
extern s32 D_001D9110_003E55B8;
extern s32 D_001A91E8_003E55B8[];

/* localdecomp:start func_003E55B8 */
/* Per-frame bookkeeping: counts the frames the pad has been untouched, advances the frame
   counters, adds one to the level's bolt-rate frame count while that is on and the pad was used
   in the last 750 frames, and clears D_001D9110 after a skipped frame. */
void func_003E55B8(void) {
    u8 *pad = D_001D52FC_003E55B8;
    s32 *frames;
    if (*(s32 *)(pad + 0x1A0) != 0) {
        D_001D95C8_003E55B8 = 0;
    } else if (*(f32 *)(pad + 0x108) != 0.0f) {
        D_001D95C8_003E55B8 = 0;
    } else if (*(f32 *)(pad + 0x10C) != 0.0f) {
        D_001D95C8_003E55B8 = 0;
    } else if (*(f32 *)(pad + 0x100) != 0.0f) {
        D_001D95C8_003E55B8 = 0;
    } else if (*(f32 *)(pad + 0x104) != 0.0f) {
        D_001D95C8_003E55B8 = 0;
    } else {
        D_001D95C8_003E55B8 = D_001D95C8_003E55B8 + 1;
    }
    D_001D9D00_003E55B8 += 1;
    D_001D4C38_gp_003E55B8 = D_001D4C38_003E55B8 + 1;
    if (D_001D5BC4_003E55B8 != 0 && D_001D95C8_003E55B8 < 0x2EE) {
        frames = &D_001A91E8_003E55B8[D_001D545C_003E55B8];
        *frames += 1;
    }
    if (D_001DA580_003E55B8 != D_001D4C38_003E55B8 - 1) {
        D_001D9110_003E55B8 = -1;
    }
}
/* localdecomp:end func_003E55B8 */
TEXT_PADDING(2);

LINKER_REMNANT("asm/remnants", func_003E56C8);

/* localdecomp:start func_003E56E0 */
#include "vu0.h"
typedef int Q_003E56E0 __attribute__((mode(TI)));
typedef struct { f32 v[3]; u8 tag; u8 pad[3]; f32 r[4]; } E_003E56E0;
typedef struct { u8 pad[0x38]; s32 index; u8 pad3C[0x28]; E_003E56E0 *entries; } C_003E56E0;
typedef struct { u8 pad[0xB0]; f32 fB0; } H_003E56E0;
typedef struct { vu0_v4 v0; u8 pad[0x370]; f32 f380[4]; f32 f390[4]; f32 f3A0[4]; } M_003E56E0;
__asm__(".extern D_001D5471_003E56E0, 16");
__asm__(".extern D_001D5BC8_003E56E0, 16");
__asm__(".extern D_001D5BCC_003E56E0, 16");
extern C_003E56E0 D_00225700_003E56E0;
extern H_003E56E0 D_00225900_003E56E0;
extern M_003E56E0 D_00222480_003E56E0;
extern u8 D_002224A0[];
extern u8 D_001D5471_003E56E0;
extern f32 D_001D5BC8_003E56E0;
extern f32 D_001D5BCC_003E56E0;
extern void func_003873C0();
extern void func_12FF40(f32 *);
extern void func_130088(f32 *, f32 *, f32);
extern void func_130130(f32 *, f32 *, f32);
extern void func_12FFE0(f32 *, f32 *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_00384260(s32, void *, s32);
extern void func_00384CC8(s32);
/* Sets the camera from the current entry of a camera track: position, field of view and
   orientation, with a pull-back along the view and camera shake applied, and returns the entry's
   tag byte. */
s32 func_003E56E0(void) {
    f32 matrix[16] __attribute__((aligned(16)));
    vu0_v4 offset;
    E_003E56E0 *entry = &D_00225700_003E56E0.entries[D_00225700_003E56E0.index];
    f32 *angles = entry->r;
    s32 tag = entry->tag;
    f32 pull_back;
    f32 fov = angles[3];
    D_00225900_003E56E0.fB0 = fov;
    if (D_001D5471_003E56E0) {
        D_00225900_003E56E0.fB0 = fov * D_001D5BC8_003E56E0;
    }
    func_003873C0();
    *(Q_003E56E0 *)&D_00222480_003E56E0.v0 = *(Q_003E56E0 *)entry;
    func_12FF40(matrix);
    func_130088(matrix, matrix, entry->r[0]);
    func_130130(matrix, matrix, angles[1]);
    func_12FFE0(matrix, matrix, angles[2]);
    D_00222480_003E56E0.f380[0] = -matrix[8];
    D_00222480_003E56E0.f390[0] = -matrix[0];
    D_00222480_003E56E0.f3A0[0] = matrix[4];
    D_00222480_003E56E0.f380[1] = -matrix[9];
    D_00222480_003E56E0.f390[1] = -matrix[1];
    D_00222480_003E56E0.f3A0[1] = matrix[5];
    D_00222480_003E56E0.f380[2] = -matrix[10];
    D_00222480_003E56E0.f390[2] = -matrix[2];
    D_00222480_003E56E0.f3A0[2] = matrix[6];
    if (D_001D5471_003E56E0 && (pull_back = D_001D5BCC_003E56E0) != 0.0f) {
        *(Q_003E56E0 *)&offset = *(Q_003E56E0 *)D_00222480_003E56E0.f380;
        func_0038CF68(&offset, &offset, pull_back);
        vec_sub_ab(&D_00222480_003E56E0.v0, &D_00222480_003E56E0.v0, &offset);
    }
    func_00384260(0, D_002224A0, 0);
    func_00384260(0, D_002224A0 + 0x10, 1);
    func_00384260(0, D_002224A0 + 0x20, 2);
    func_00384CC8(0);
    return tag;
}
/* localdecomp:end func_003E56E0 */
