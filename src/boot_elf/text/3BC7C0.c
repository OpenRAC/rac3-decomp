#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_003A0B60(u8 *, u32);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
void func_003A0B60(u8 *, u32);
extern void func_003A0B60();
/* --- end of declarations from other files --- */

/* declarations of 3BBDC0.c's earlier functions */
extern void func_0038CF58();
extern void func_11F0A0();
extern void func_003BBB80(s32 a, s32 *p);

typedef struct { u8 pad0[8]; s32 f8; u8 pad1[0x90]; s32 tbl[1]; } B_3B6F28;
extern B_3B6F28 *D_00227598_003BC7C0[];
typedef struct { s32 a[1]; } A_3B6F28;
extern s32 D_001DA218_003BC7C0[2];
extern s32 D_001DA240_003BC7C0[2];
extern s32 D_001DA1F0_003BC7C0[2];
typedef struct { u8 pad[0xA4]; u32 fA4; } S_1A30B0_3B6F28;
extern S_1A30B0_3B6F28 D_001A30B0;
extern void func_11F0A0();
extern void func_13BED0();
/* localdecomp:start func_003BC7C0 */
__asm__(".extern D_001DA218_003BC7C0, 16");
__asm__(".extern D_001DA240_003BC7C0, 16");
__asm__(".extern D_001DA1F0_003BC7C0, 16");
/* Loads count sound banks for the transition: the ones listed in selection, or banks 0 to
   count-1 if selection is null, and records which slot holds which bank number. */
void func_003BC7C0(s32 count, s32 *selection) {
    extern void func_003BBB80(s32, s32 *);
    extern void func_11F0A0();
    extern void func_13BED0();
    s32 all_banks[10];
    s32 invalid = -1;
    B_3B6F28 *base = D_00227598_003BC7C0[0];
    u8 *bank_data = (u8 *)base + base->f8;
    s32 *handles = D_001DA240_003BC7C0;
    s32 *slot_of_bank = D_001DA218_003BC7C0;
    s32 *indices = slot_of_bank;
    s32 *result;
    s32 i;
    s32 *p;
    for (i = 9; i >= 0; i--) {
        *indices++ = invalid;
        *handles++ = invalid;
    }
    if (selection == 0) {
        for (i = 0; i < count; i++) all_banks[i] = i;
        selection = all_banks;
    }
    D_001A30B0.fA4 = 0xFFFFFFFFU;
    if (count > 0) {
    u8 *entryBase = bank_data + 0x18;
    s32 *offsets = base->tbl;
    s32 flag = 0xC000;
    p = selection;
    i = count;
    do {
        u8 *entry = entryBase + *(s32 *)((u8 *)offsets + (*p++ << 2));
        *(s32 *)(entry + 0x2C) = flag;
        *(s32 *)(entry + 0x28) = flag;
    } while (--i != 0);
    }
    func_11F0A0(0);
    i = 0;
    if (count > 0) {
    s32 *table = base->tbl;
    result = D_001DA1F0_003BC7C0;
    do {
        s32 index = *selection;
        s32 *output = result++;
        selection++;
        slot_of_bank[index] = i;
        func_003BBB80((s32)(bank_data + *(s32 *)((u8 *)table + (index << 2))), output);
        i++;
    } while(i < count);
    }
    func_13BED0();
}
/* localdecomp:end func_003BC7C0 */

/* localdecomp:start func_003BC940 */
typedef struct { u8 p0[0xC]; s32 fC; } P_3B70A8;
extern P_3B70A8 *D_00227598[];
extern s32 D_0037FFE8[];
extern void func_11F0A0();
/* Unpacks the data block for code a into c and stores the unpacked size in *out; an unknown or
   empty code uses code 0's entry. */
void func_003BC940(s32 code, s32 *size_out, s32 dest) {
    u8 *base;
    s32 block_count;
    s32 *offsets;
    s32 block;
    base = (u8 *)D_00227598[0] + D_00227598[0]->fC;
    block_count = *(s32 *)base;
    offsets = (s32 *)(base + 0x10);
    if (code < 0x1E && (block = D_0037FFE8[code]) != -1 && block < block_count && offsets[block] != 0) {
    } else {
        code = 0;
    }
    func_11F0A0(0);
    *size_out = ((s32 (*)(u8 *, u32))func_003A0B60)(base + offsets[D_0037FFE8[code]], dest);
    func_11F0A0(0);
}
/* localdecomp:end func_003BC940 */

/* localdecomp:start func_003BCA28 */
extern unsigned long func_0039B088(s32);
/* Stores the texture register value func_0039B088 returns for a in *out. */
void func_003BCA28(s32 image, unsigned long *tex0_out) {
    *tex0_out = func_0039B088(image);
}
/* localdecomp:end func_003BCA28 */

typedef struct { s32 off; s32 sz; } E_3B71B8;
typedef struct { u8 pad0[0x68]; s32 f68; s32 f6C; u8 pad70[0x20]; s32 f90[0x44]; } S_225780_3B71B8;
typedef struct { u8 pad0[8]; s32 f8; u8 pad1[0x60]; s32 tbl[1]; } H_3B71B8;
typedef struct { u8 pad0[0xC]; s32 fC; s32 f10; u8 *f14; H_3B71B8 *f18; } S_227600_3B71B8;
extern S_225780_3B71B8 D_00225700_003BCA50;
extern S_227600_3B71B8 D_00227580;
extern s32 D_001DA058;
extern void func_0038CF58();
/* localdecomp:start func_003BCA50 */
/* PAL candidate for func_003BCA50 (frontbin).

   Retail reaches D_001DA058_003BCA50 (0x1DA058) with `lui $a2, %hi(D)` +
   `lw $a2, %lo(D)($a2)`, not through $gp, and with the address and the
   loaded word in the same register: the assembler's expansion of a load
   from a global, not gcc's split (an unsized array alias splits into two
   pseudos and the load lands in a different register than the lui).
   The global is declared sized (so gcc leaves the access to the assembler as
   one `lui $at` / `%lo` macro, as for any small global), with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md). The hint tells the assembler the global is not small data, so it expands the macro with `lui`,
   as SN's single-pass Ps2EeAs did for a global whose size it had not seen yet.
   The value is read into a local so it is loaded once, like retail.
   See docs/wiki/Matching-Patterns.md, "Globals: gp vs lui". */

typedef struct { s32 off; s32 sz; } E_3B71B8_003BCA50;
typedef struct { u8 pad0[0x68]; s32 f68; s32 f6C; u8 pad70[0x20]; s32 f90[0x44]; } S_225780_3B71B8_003BCA50;
typedef struct { u8 pad0[8]; s32 f8; u8 pad1[0x60]; s32 tbl[1]; } H_3B71B8_003BCA50;
typedef struct { u8 pad0[0xC]; s32 fC; s32 f10; u8 *f14; H_3B71B8_003BCA50 *f18; } S_227600_3B71B8_003BCA50;
extern S_225780_3B71B8_003BCA50 D_00225700_003BCA50_003BCA50;
extern S_227600_3B71B8_003BCA50 D_00227580_003BCA50;
extern s32 D_001DA058_003BCA50;
__asm__(".extern D_001DA058_003BCA50, 16");
extern void func_0038CF58_003BCA50();
/* Clears the scene block at D_00225700 and fills its pointers: two buffer addresses and up to
   0x44 chunk addresses of set a from the scene header. */
void func_003BCA50(s32 set) {
    H_3B71B8_003BCA50 *header;
    u8 *table;
    E_3B71B8_003BCA50 *chunk;
    s32 i;
    s32 chunk_base;
    s32 base_offset;
    S_227600_3B71B8_003BCA50 *s;
    func_0038CF58_003BCA50(&D_00225700_003BCA50_003BCA50, 0, 0x1E0);
    base_offset = D_001DA058_003BCA50;
    s = &D_00227580_003BCA50;
    D_00225700_003BCA50_003BCA50.f68 = s->fC + base_offset;
    D_00225700_003BCA50_003BCA50.f6C = s->f10 + base_offset;
    header = s->f18;
    table = (u8 *)header + header->f8 + header->tbl[set];
    chunk_base = (s32)table + 0x800;
    chunk = (E_3B71B8_003BCA50 *)table;
    for (i = 0; i < 0x44 && chunk->sz != 0; i++, chunk++) {
        D_00225700_003BCA50_003BCA50.f90[i] = chunk_base + chunk->off;
    }
}
/* localdecomp:end func_003BCA50 */

/* localdecomp:start func_003BCB20 */
extern void func_003C2C38(s32 p);
typedef struct { u8 p0[0x44]; s16 n; u8 p1[0x15A]; void *slot[1]; } S_B7288;
typedef struct { u8 p0[0xC]; u8 c; u8 p1[0x3B]; s32 q[1]; } I_B7288;
typedef struct { u8 p0[0x24]; I_B7288 *in; } O_B7288;
extern S_B7288 D_00225700;
/* Releases every moby listed in the scene block at D_00225700: removes it from its class's
   instance list, frees it and clears the slot. */
void func_003BCB20(void) {
    s32 slot;
    for (slot = 0; slot < D_00225700.n; slot++) {
        O_B7288 *moby = D_00225700.slot[slot];
        if (moby != 0) {
            moby->in->c--;
            *(s32 *)((u8 *)moby->in + (moby->in->c << 2) + 0x48) = 0;
            func_003C2C38((s32)moby);
            D_00225700.slot[slot] = 0;
        }
    }
}
/* localdecomp:end func_003BCB20 */

/* localdecomp:start func_003BCBB8 */
extern void func_003865D0(void);
extern void func_003C3178(void);
extern void func_00388348(void);
extern void func_003BCC10(void);
extern void func_00392AC8(void);
extern s32 D_001D9D1C;
extern void (*D_001D8CC0)(void);
/* Builds the frame's draw list: camera and animation setup, the transition's render callback if
   set, then the screen overlay. */
void func_003BCBB8(void) {
    void (*render)(void);
    func_003865D0();
    func_003C3178();
    func_00388348();
    render = D_001D8CC0;
    D_001D9D1C = -1;
    if (render != 0) render();
    func_003BCC10();
    func_00392AC8();
}
/* localdecomp:end func_003BCBB8 */
