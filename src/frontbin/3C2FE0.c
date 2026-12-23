#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void func_003C31B0(void);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003C31B0();
extern void func_003C2FE8();
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/remnants", func_003C2FE0);

/* localdecomp:start func_003C2FE8 */
typedef struct { f32 x, y, z, w; } V4_3BDAC8;
typedef struct { f32 m[12]; V4_3BDAC8 v; } M_3BDAC8;
typedef int Q_3BDAC8 __attribute__((mode(TI)));
extern void func_003CA4A0();
extern void func_0038CE20(f32 *, void *, f32);
extern void func_0038D570();
extern void func_0038D640();
/* Writes the world-space matrices of count of the moby's joints to out, applying the moby's
   scale, rotation and position. */
void func_003C2FE8(u8 *moby, s32 count, s32 joints, u8 *out) {
    f32 buf[16];
    f32 scale;
    u8 *p, *q;
    s32 i;
    M_3BDAC8 *o;
    Q_3BDAC8 x, y;
    scale = *(f32 *)(moby + 0x2C) * 0.0009765625f;
    func_0038D570(buf, moby + 0xC0);
    func_003CA4A0(moby, count, joints, out);
    o = (M_3BDAC8 *)out;
    for (i = 0; i < count; i++) {
        func_0038D640(&o[i], buf, &o[i]);
        func_0038CE20((f32 *)&o[i].v, &o[i].v, scale);
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(V4_3BDAC8 *)&o[i].v));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(V4_3BDAC8 *)(moby + 0x10)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(*(V4_3BDAC8 *)&o[i].v) : "j"(x));
    }

}
/* localdecomp:end func_003C2FE8 */

/* localdecomp:start func_003C30C0 */
extern int D_001DA050_003C30C0;
__asm__(".extern D_001DA050_003C30C0, 16");
extern int D_001DA490_003C30C0;
__asm__(".extern D_001DA490_003C30C0, 16");
extern s32 D_001D4BB0_003C30C0;
__asm__(".extern D_001D4BB0_003C30C0, 4");
extern void func_003CB050();
extern void func_003A9618();
/* Builds a side segment of the DMA chain from func_003CB050 and func_003A9618, links it in at
   the slot reserved at D_001DA490 and lets the chain carry on afterwards. */
void func_003C30C0(void) {
    u32 *skip_tag, *cursor;
    u32 next_tag;
    next_tag = 0x20000000;
    cursor = ((u32 *)D_001DA050_003C30C0);
    skip_tag = cursor;
    cursor += 4;
    D_001DA050_003C30C0 = (int)cursor;
    ((u32 *)D_001DA490_003C30C0)[0] = next_tag;
    ((u32 *)D_001DA490_003C30C0)[1] = D_001DA050_003C30C0;
    ((u32 *)D_001DA490_003C30C0)[2] = 0;
    ((u32 *)D_001DA490_003C30C0)[3] = 0;
    func_003CB050(D_001D4BB0_003C30C0);
    func_003A9618();
    ((u32 *)D_001DA050_003C30C0)[0] = next_tag;
    ((u32 *)D_001DA050_003C30C0)[1] = D_001DA490_003C30C0 + 0x10;
    ((u32 *)D_001DA050_003C30C0)[2] = 0;
    ((u32 *)D_001DA050_003C30C0)[3] = 0;
    D_001DA050_003C30C0 = (int)(((u32 *)D_001DA050_003C30C0) + 4);
    skip_tag[0] = next_tag;
    skip_tag[1] = D_001DA050_003C30C0;
    skip_tag[2] = 0;
    skip_tag[3] = 0;
}
/* localdecomp:end func_003C30C0 */

/* localdecomp:start func_003C31B0 */
typedef struct { s16 a; s16 b; } T_BDC90;
typedef struct { u8 c[0xC]; s32 fC; } E_BDC90;
typedef struct { u8 p0[0x20]; E_BDC90 *f20; } O_BDC90;
extern s32 D_002DDFF0[];
extern O_BDC90 *D_002DA740[];
extern T_BDC90 D_002DD830[];
/* For each class listed in D_002DDFF0, rewrites the low 14 bits of two words in each 0x40-byte
   record of its model data from the D_002DD830 pairs; probably relocating texture addresses. */
void func_003C31B0(void) {
    s32 *class_slot;
    E_BDC90 *entry;
    u8 *tex_index;
    u8 *record;
    T_BDC90 *tex_pair;
    for (class_slot = D_002DDFF0; *class_slot >= 0; class_slot++) {
        entry = D_002DA740[*class_slot]->f20;
        for (;;) {
            record = (u8 *)(entry->fC & 0x7FFFFFFF);
            tex_index = entry->c;
            if (*tex_index != 0xFF) {
                do {
                    tex_pair = &D_002DD830[*tex_index];
                    if (tex_pair->a != 0) { *(u32 *)(record + 0x30) = (*(u32 *)(record + 0x30) & 0xFFFFC000) | tex_pair->a; }
                    if (tex_pair->b != 0) { *(u32 *)(record + 0x40) = (*(u32 *)(record + 0x40) & 0xFFFFC000) | tex_pair->b; }
                    tex_index++;
                    record += 0x40;
                } while (*tex_index != 0xFF);
            }
            if (entry->fC < 0) break;
            entry++;
        }
    }
}
/* localdecomp:end func_003C31B0 */

/* localdecomp:start func_003C3288 */
extern int D_001DA4E4_003C3288;
__asm__(".extern D_001DA4E4_003C3288, 16");
extern s32 D_001DA4E0;
__asm__(".extern D_001DA4E0, 16");
extern s32 D_001D9D34_003C3288;
__asm__(".extern D_001D9D34_003C3288, 4");
extern s32 D_001D5BA8_003C3288;
__asm__(".extern D_001D5BA8_003C3288, 16");
extern void func_003D1708();
extern void func_003D13B0();
/* Fills the slot reserved at D_001DA4E4: with an empty end tag when D_001DA4E0 is 0, otherwise
   with a side segment built by func_003D1708 and func_003D13B0 that is linked into the DMA
   chain. */
void func_003C3288(void) {
    u32 *skip_tag, *cursor;
    u32 next_tag;
    if (D_001DA4E0 == 0) {
        ((u32 *)D_001DA4E4_003C3288)[0] = 0x10000000;
        ((u32 *)D_001DA4E4_003C3288)[1] = 0;
        ((u32 *)D_001DA4E4_003C3288)[2] = 0;
        ((u32 *)D_001DA4E4_003C3288)[3] = 0;
    } else {
        next_tag = 0x20000000;
        cursor = ((u32 *)D_001DA050_003C30C0);
        skip_tag = cursor;
        cursor += 4;
        D_001DA050_003C30C0 = (int)cursor;
        ((u32 *)D_001DA4E4_003C3288)[0] = next_tag;
        ((u32 *)D_001DA4E4_003C3288)[1] = D_001DA050_003C30C0;
        ((u32 *)D_001DA4E4_003C3288)[2] = 0;
        ((u32 *)D_001DA4E4_003C3288)[3] = 0;
        func_003D1708(D_001D9D34_003C3288, D_001D5BA8_003C3288);
        func_003D13B0(D_001D9D34_003C3288);
        ((u32 *)D_001DA050_003C30C0)[0] = next_tag;
        ((u32 *)D_001DA050_003C30C0)[1] = D_001DA4E4_003C3288 + 0x10;
        ((u32 *)D_001DA050_003C30C0)[2] = 0;
        ((u32 *)D_001DA050_003C30C0)[3] = 0;
        D_001DA050_003C30C0 = (int)(((u32 *)D_001DA050_003C30C0) + 4);
        skip_tag[0] = next_tag;
        skip_tag[1] = D_001DA050_003C30C0;
        skip_tag[2] = 0;
        skip_tag[3] = 0;
    }
}
/* localdecomp:end func_003C3288 */
