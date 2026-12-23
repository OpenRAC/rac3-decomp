#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void func_003DEF28(void);
extern void func_003DEE20(void);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003DED18 */
extern u32 *D_001DA050;
extern u32 *D_001DA760_003DED18;
extern s32 D_001DA764;
extern s32 D_001D4BB0;
extern s32 func_003E0868(s32);
extern void func_003A9618(void);
/* Builds the texture upload chain for this frame and links it into the display list with DMA
   next tags, keeping the largest result of func_003E0868 in D_001DA764. */
void func_003DED18(void) {
    u32 *skip_tag = D_001DA050;
    s32 size;
    D_001DA050 += 4;
    D_001DA760_003DED18[0] = 0x20000000;
    D_001DA760_003DED18[1] = (u32)D_001DA050;
    D_001DA760_003DED18[2] = 0;
    D_001DA760_003DED18[3] = 0;
    size = func_003E0868(D_001D4BB0);
    func_003A9618();
    if (D_001DA764 < size) { D_001DA764 = size; }
    D_001DA050[0] = 0x20000000;
    D_001DA050[1] = (u32)(D_001DA760_003DED18 + 4);
    D_001DA050[2] = 0;
    D_001DA050[3] = 0;
    D_001DA050 += 4;
    skip_tag[0] = 0x20000000;
    skip_tag[1] = (u32)D_001DA050;
    skip_tag[2] = 0;
    skip_tag[3] = 0;
}
/* localdecomp:end func_003DED18 */

typedef struct { s16 h0; s16 h2; } S_98T;
extern s32 D_003063C0_003DEE20[];
extern u8 *D_003059C0_003DEE20[];
extern S_98T D_00305EC0_003DEE20[];
/* localdecomp:start func_003DEE20 */
/* For every shrub class listed in D_003063C0, rewrites the low 14 bits of two GS register words
   in each of its texture entries with the VRAM addresses that D_00305EC0 holds for the entry's
   texture index (zero means leave as is). */
void func_003DEE20(void) {
    s32 *class_id = D_003063C0_003DEE20;
    u8 *shrub_class;
    u8 *mesh;
    u8 *e;
    u8 *entry; u8 *meshes;
    s32 j, k, off;
    S_98T *addresses;
    while (*class_id >= 0) {
        shrub_class = D_003059C0_003DEE20[*class_id];
        j = 0;
        if (*(s16 *)(shrub_class + 0x28) > 0) {
            meshes = shrub_class + 0x40;
            do {
                off = j * 8;
                mesh = *(u8 **)(meshes + off);
                e = mesh + 0x10;
                entry = e + *(s32 *)(e + 4) * 16 + 0x10;
                for (k = 0; k < *(s32 *)e; k++, entry += 0x40) {
                    addresses = &D_00305EC0_003DEE20[entry[0x13]];
                    if (addresses->h0 != 0) *(u32 *)(entry + 0x30) = (*(u32 *)(entry + 0x30) & 0xFFFFC000) | addresses->h0;
                    if (addresses->h2 != 0) *(u32 *)(entry + 0x20) = (*(u32 *)(entry + 0x20) & 0xFFFFC000) | addresses->h2;
                }
                j++;
            } while (j < *(s16 *)(shrub_class + 0x28));
        }
        class_id++;
    }
}
/* localdecomp:end func_003DEE20 */

/* localdecomp:start func_003DEF28 */
extern s32 D_001D4BB0;
extern s32 D_001D4BB4;
void func_0038CD80(s32 *, s32, s32);
void func_003DEF90();
void func_11F0A0(s32);
extern s32 D_001DA050_003DEF28;
extern s32 D_001DA760;
extern u8 D_003064C0[];

/* Starts the shrub display list: reserves 4 words at the cursor D_001DA050 (remembered in
   D_001DA760), restarts D_001D4BB0 from D_001D4BB4, runs ShrubProc and links the texture
   uploads. */
void func_003DEF28(void) {
    s32 cursor = D_001DA050_003DEF28;
    D_001DA760 = cursor;
    cursor += 0x10;
    D_001D4BB0 = D_001D4BB4;
    D_001DA050_003DEF28 = cursor;
    func_11F0A0(0);
    func_003DEF90();
    func_0038CD80(D_003064C0, 0x3200, 0x40);
    func_003DED18();
}
/* localdecomp:end func_003DEF28 */
