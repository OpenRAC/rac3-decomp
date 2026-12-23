#include "common.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_0039AE18(s32);
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */
extern void func_0038CF58(void *, s32, s32);
extern u8 D_0016C690[];
extern s32 D_001D600C;
typedef struct { u8 pad[0x34]; s32 arr[8]; } T_00395958;
extern T_00395958 D_0016C690_0039AB28;
typedef struct { s32 f0; s32 f4; } S_00395958;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } E_003959A8;
typedef struct { u8 pad[0x458C]; s32 g458C; E_003959A8 el[0x30]; } S_003959A8;
typedef struct { s32 w0; s32 w4; s32 w8; s32 wC; } L_003959A8;
typedef struct { s32 f0; s32 f4; u8 *f8; } A_003959A8;
extern S_003959A8 D_160C40_0039AB78;
extern void func_0039AB28();
extern void func_11F0A0();
extern s32 func_11F1E0();
extern s32 func_11F1C0();
extern s32 func_003A2A30();
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } E_00395AC8;
typedef struct { u8 pad[0x458C]; s32 g458C; E_00395AC8 el[0x30]; } S_00395AC8;
extern S_00395AC8 D_160C40_0039AC98;
typedef struct { u8 pad[0x34]; s32 f34[3]; } T_00395AC8;
extern T_00395AC8 D_16C690_0039AC98;
extern s32 D_001D6000_0039AC98;
extern u8 D_001D6004_0039AC98;
extern u8 D_001D6008_0039AC98;
extern s32 func_003A2A30();
extern void func_0039AB28();
extern void func_0039AB78();

/* localdecomp:start func_0039AD90 */
typedef struct { s32 k; u8 pad[0x10]; } E_395BC0;
typedef struct { u8 pad[0x4590]; E_395BC0 e[0x30]; } S_395BC0;
typedef struct { u8 d[0xC800]; } B_395BC0;
typedef struct { u8 pad[0x34]; s32 f34[3]; B_395BC0 blk[1]; } S_395BC0b;
extern S_395BC0 D_160C40_0039AD90;
extern S_395BC0b D_16C690_0039AD90;
/* Looks up the gadget with this id and reads it into the given slot, unless the slot already
   holds it. */
void func_0039AD90(s32 gadget_id, s32 slot) {
    s32 index;
    for (index = 0; index < 0x30; index++) {
        if (D_160C40_0039AD90.e[index].k == gadget_id) break;
    }
    if (index == 0x30) return;
    if (D_16C690_0039AD90.f34[slot] == index) return;
    func_0039AC98(index, slot, &D_16C690_0039AD90.blk[slot], 0);
}
/* localdecomp:end func_0039AD90 */

/* localdecomp:start func_0039AE18 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 D_001D4C40_0039AE18;
__asm__(".extern D_001D4C40_0039AE18, 16");
typedef struct { u8 pad[0x10]; s32 f10; u8 pad2[0xDC]; } E_395C48;
typedef struct { s32 id; s32 pad[4]; } F_395C48;
typedef struct { u8 pad[0x4590]; F_395C48 e[0x30]; } S_395C48;
typedef struct { u8 pad[0x34]; s32 v[3]; } T_395C48;
typedef struct { u8 pad[0x25F8]; s32 f25F8; u8 pad2[0x18]; s32 f2614; } A_395C48;
extern A_395C48 D_1A4BE0;
extern u8 D_001425C0[];
extern s32 D_00142674[];
extern s16 D_001CCFD4[];
extern E_395C48 D_001DAA40[];
extern S_395C48 D_160C40_0039AE18;
extern T_395C48 D_16C690_0039AE18;
extern s32 func_0039AFE8(s32);
/* Returns the gadget id in an item's current weapon table row. */
static __inline__ s32 get_395C48(s32 item) {
    E_395C48 *row = &D_001DAA40[D_001425C0[item]];
    return row->f10;
}
/* Loads a gadget ahead of time into one of the three slots, avoiding the slots that hold the
   gadgets the hero currently has out or selected. Does nothing when it is already resident. */
void func_0039AE18(s32 gadget_id) {
    s32 held_id, gun_id, held_slot, gun_slot, slot, queued_item, queued_index;
    if (func_0039AFE8(gadget_id) != 0) return;
    if (D_001CCFD4[0] != 0) return;
    slot = 0;
    held_id = get_395C48(D_1A4BE0.f2614);
    gun_id = get_395C48(D_001D4C40_0039AE18); /* through $gp (a plain sized extern) it schedules differently */
    if (gun_id == held_id) {
        gun_id = get_395C48(D_00142674[0]);
    }
    gun_slot = -1;
    if (held_id == gadget_id) held_id = -1;
    if (gun_id == gadget_id) gun_id = -1;
    held_slot = -1;
    for (; slot < 3; slot++) {
        s32 resident_id = D_160C40_0039AE18.e[D_16C690_0039AE18.v[slot]].id;
        if (held_id == resident_id) held_slot = slot;
        if (gun_id == resident_id) gun_slot = slot;
    }
    for (slot = 0; slot == held_slot || slot == gun_slot; slot++);
    queued_item = D_1A4BE0.f25F8;
    if (queued_item != 0) {
        queued_index = D_16C690_0039AE18.v[slot];
        if (queued_index != -1) {
            if (get_395C48(queued_item) == D_160C40_0039AE18.e[queued_index].id) {
                D_1A4BE0.f25F8 = 0;
            }
        }
    }
    func_0039AD90(gadget_id, slot);
}
/* localdecomp:end func_0039AE18 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039AFE0);

/* localdecomp:start func_0039AFE8 */
typedef struct { s32 id; s32 pad[4]; } E_395E18;
typedef struct { u8 pad[0x4590]; E_395E18 e[0x30]; } S_395E18;
typedef struct { u8 pad[0x34]; s32 v[3]; } T_395E18;
extern S_395E18 D_160C40[];
extern T_395E18 D_16C690[];
/* Returns 1 when the gadget is loaded in one of the three slots, or when the id is not a gadget
   that needs loading; otherwise 0. */
s32 func_0039AFE8(s32 gadget_id) {
    s32 index, slot;
    for (index = 0; index < 0x30; index++) if (D_160C40[0].e[index].id == gadget_id) break;
    if (index == 0x30) return 1;
    for (slot = 0; slot < 3; slot++) if (D_16C690[0].v[slot] == index) break;
    return slot != 3;
}
/* localdecomp:end func_0039AFE8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039B078);

typedef struct { u8 *palette; u8 *pixels; u8 pad8[0xC]; s32 f14; u8 pad18[0x34]; s32 tw; s32 th; u8 pad54[4]; } T_395EB8;
typedef struct { u8 *palette; s16 f4; s16 f6; u8 *pixels; u8 tw; u8 th; s16 fE; } E_395EB8;
extern s32 D_001D4BB0;
extern s32 D_001D9BFC;
extern E_395EB8 D_00225C00[];
/* localdecomp:start func_0039B088 */
/* Allocates VRAM for a 256-color texture, queues its palette and pixels for upload (at most 0x40
   queued) and returns its TEX0 register value. image has the width at +8, the height at +0xC,
   the palette at +0x20 and the pixels at +0x420. */
long func_0039B088(u8 *image) {
    T_395EB8 tex;
    s32 w, h, buffer_width_shift, vram_addr, clut_block, tex_block;
    long tex0;
    E_395EB8 *entry;
    w = *(s32 *)(image + 8);
    w = plzcw_asm(w);
    h = *(s32 *)(image + 0xC);
    h = plzcw_asm(h);
    tex.tw = 0x1E - w;
    tex.th = 0x1E - h;
    buffer_width_shift = tex.tw - 6;
    if (buffer_width_shift < 0) buffer_width_shift = 0;
    vram_addr = D_001D4BB0;
    clut_block = vram_addr >> 8;
    vram_addr += 0x400;
    tex_block = vram_addr >> 8;
    tex.palette = image + 0x20;
    tex.pixels = image + 0x420;
    tex.f14 = 0x400;
    D_001D4BB0 = vram_addr + (1 << (tex.tw + tex.th));
    tex0 = (long)tex_block | ((long)(1 << buffer_width_shift) << 14) | (0x13UL << 20) | ((long)tex.tw << 26) | ((long)tex.th << 30) | (1UL << 34) | ((long)clut_block << 37) | (4UL << 61);
    if (D_001D9BFC < 0x40) {
        entry = &D_00225C00[D_001D9BFC];
        entry->palette = tex.palette;
        entry->f6 = clut_block;
        entry->f4 = 0;
        D_00225C00[D_001D9BFC].pixels = tex.pixels;
        entry->tw = tex.tw;
        entry->th = tex.th;
        entry->fE = tex_block;
        D_001D9BFC++;
    }
    return tex0;
}
/* localdecomp:end func_0039B088 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0039B1B0);

/* localdecomp:start func_0039B1B8 */
/* Save screen state 34: does nothing. */
void func_0039B1B8(void) {
}
/* localdecomp:end func_0039B1B8 */
