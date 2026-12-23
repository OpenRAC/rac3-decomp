#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00398E50(void);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00398E50 */
typedef struct { s32 off; s32 size; } E_94060;
typedef struct { u8 p0[0x18]; s32 f18; s32 f1C; E_94060 e[5]; } B_94060;
typedef struct { u8 p0[4]; s32 f4; s32 f8; s32 fC; s32 f10; u8 p14[0x40]; s32 f54; s32 f58; s32 f5C; s32 f60; s32 f64; u8 p68[0x2C]; s32 f94; u8 p98[4]; s32 f9C; s32 fA0; s32 fA4; } G_94060;
typedef struct { u8 p0[0x10]; s32 f10; } Q_94060;
extern B_94060 *D_001D4B50_00398E50;
extern G_94060 *D_001D9EA0_00398E50;
extern s32 D_001D9EC8[5];
extern u8 D_001D5F50[];
extern u8 D_001D5F60[];
extern u8 D_001D5F70[];
extern u8 D_001D5F80[];
extern u8 D_001D5F90[];
extern s32 D_001D9EA4;
extern s32 D_001D9EA8;
extern s32 D_001D9EAC;
extern s32 D_001D9EB0;
extern Q_94060 D_00227580[];
extern s32 func_003932C0();
extern void func_0038CD28();
extern void func_003990F0();
extern s32 func_003A8678();
extern void func_00393168();
extern void func_11F0A0();
extern void func_00392FD0();
extern u32 func_00393138();
/* Probably loads the HUD: copies the header block out of the HUD archive, sets the pointers to
   its tables, then loads the five banks, decompressing the first two and copying the others to
   IOP memory. */
void func_00398E50(void) {
    B_94060 *archive;
    s32 *hud;
    s32 *memory_slots;
    s32 bank;
    s32 header_size, scratch, bank_buffer;
    archive = D_001D4B50_00398E50;
    for (bank = 0; bank < 5; bank++) {
        D_001D9EC8[bank] = (archive->e[bank].size + 0x3F) & 0xFFFFFFC0;
    }
    header_size = (archive->f1C + 0x3F) & 0xFFFFFFC0;
    memory_slots = (s32 *)D_00227580;
    hud = (s32 *)func_003932C0(header_size, 0, D_001D5F50, 0x39E);
    func_0038CD28(hud, (void *)(archive->f18 + (s32)archive), header_size);
    scratch = memory_slots[4] + 0x30000;
    D_001D9EA0_00398E50 = (G_94060 *)hud;
    D_001D9EA4 = (s32)hud + hud[1];
    D_001D9EA8 = (s32)hud + hud[2];
    D_001D9EB0 = (s32)hud + hud[3];
    D_001D9EAC = (s32)hud + hud[4];
    if (hud[0x15]) {
        u32 quadwords = (u32)((archive->e[0].size + 0x3F) & 0xFFFFFFC0) >> 4;
        func_003990F0(0, scratch);
        D_001D9EA0_00398E50->f94 = func_003A8678((void *)(archive->e[0].off + (s32)archive), quadwords, quadwords, D_001D5F60);
        func_00393168(0, scratch, 1);
    }
    if (D_001D9EA0_00398E50->f58) {
        bank_buffer = func_003932C0(D_001D9EA0_00398E50->f58, 0, D_001D5F50, 0x3CE);
        func_003990F0(1, bank_buffer);
        func_11F0A0(0);
        func_00392FD0(1, bank_buffer);
    }
    if (D_001D9EA0_00398E50->f5C) {
        s32 quadwords = ((archive->e[2].size + 0x3F) & 0xFFFFFFC0);
        quadwords = (u32)quadwords >> 4;
        D_001D9EA0_00398E50->f9C = func_003A8678((void *)(archive->e[2].off + (s32)archive), quadwords, quadwords, D_001D5F70);
    }
    if (D_001D9EA0_00398E50->f60) {
        s32 quadwords = ((archive->e[3].size + 0x3F) & 0xFFFFFFC0);
        quadwords = (u32)quadwords >> 4;
        D_001D9EA0_00398E50->fA0 = func_003A8678((void *)(archive->e[3].off + (s32)archive), quadwords, quadwords, D_001D5F80);
    }
    if (D_001D9EA0_00398E50->f64) {
        s32 quadwords = ((archive->e[4].size + 0x3F) & 0xFFFFFFC0);
        quadwords = (u32)quadwords >> 4;
        D_001D9EA0_00398E50->fA4 = func_003A8678((void *)(archive->e[4].off + (s32)archive), quadwords, quadwords, D_001D5F90);
    }
    func_00393138();
}
/* localdecomp:end func_00398E50 */
