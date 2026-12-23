#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3CE790.c's earlier functions */
typedef struct { u16 pad; u16 flags; } Q_3C8E70;
extern void func_003CE9A0(Q_3C8E70 *);
extern void func_003CE7F8(Q_3C8E70 *);

typedef struct { u8 pad[0x10]; u8 *base; s16 h14; s16 h16; s16 h18; s16 h1A; s16 h1C; s16 h1E; } E_3C8ED0;
typedef struct { s16 n; u16 flags; u8 pad[0xC]; E_3C8ED0 items[1]; } S_3C8ED0;
extern u32 *D_001DA050_003CE7F8;
extern s32 D_001D9348;
extern u8 D_001423C0[];
extern u8 D_00142350[];
extern void func_003CF0C0(E_3C8ED0 *, s32, u8 *);
extern void func_003CEB38(void);
extern s32 func_003CEBE0(u8 *, u8 *, s32);
extern s32 func_003CEDD8(s32, u8 *, u8 *, u8 *, s32);
/* localdecomp:start func_003CE7F8 */
/* from rac3-uya-decomp's func_003CE690 */
/* Draws one textured sky shell: visibility flags for its clusters are written to scratchpad
   0x70003F00, then every cluster that is not culled and not fully off screen is transformed and
   appended to the DMA list. Probably sets bit 2 of D_001D9348 when flag bit 1 of the shell is
   set and something was drawn. */
void func_003CE7F8(Q_3C8E70 *shell_header) {
    S_3C8ED0 *shell = (S_3C8ED0 *)shell_header;
    E_3C8ED0 *cluster;
    u8 *culled;
    s32 i;
    s32 special_setup;
    s32 drawn;
    s32 last_texture;
    if (shell->n != 0) {
        func_003CF0C0(shell->items, shell->n, (u8 *)0x70003F00);
        func_003CEB38();
        culled = (u8 *)0x70003F00;
        special_setup = (shell->flags >> 1) & 1;
        D_001DA050_003CE7F8[0] = 0x30000007;
        drawn = 0;
        D_001DA050_003CE7F8[2] = 0;
        D_001DA050_003CE7F8[3] = 0x50000007;
        if (special_setup) D_001DA050_003CE7F8[1] = (u32)D_001423C0;
        else D_001DA050_003CE7F8[1] = (u32)D_00142350;
        last_texture = -1;
        D_001DA050_003CE7F8 += 4;
        for (i = 0, cluster = shell->items; i < shell->n; i++, cluster++, culled++) {
            if (*culled == 0) {
                u8 *cluster_data = cluster->base;
                u8 *triangles = cluster_data + cluster->h1C;
                u8 *vertices = cluster_data + cluster->h18;
                u8 *attributes = cluster_data + cluster->h1A;
                if (func_003CEBE0(vertices, (u8 *)0x70000000, cluster->h14) == 0) {
                    drawn = 1;
                    last_texture = func_003CEDD8(cluster->h16, triangles, attributes, (u8 *)0x70000000, last_texture);
                }
            }
        }
        if (special_setup && drawn) D_001D9348 |= 4;
    }
}
/* localdecomp:end func_003CE7F8 */

typedef E_3C8ED0 E_3C9078;
typedef struct { s16 n; u16 flags; u8 pad[0xC]; E_3C9078 items[1]; } S_3C9078;
extern u32 *D_001DA050_003CE9A0;
extern u8 D_1422E0[];
extern s32 D_1A1ED0[];
extern void func_003CF0C0(E_3C9078 *, s32, u8 *);
extern void func_003CEB38(void);
extern s32 func_003CEBE0(u8 *, u8 *, s32);
extern void func_003CECD8(s32, u8 *, u8 *, u8 *);
extern void func_003A97F8(s32, unsigned long);
/* localdecomp:start func_003CE9A0 */
/* Draws one untextured (gouraud) sky shell: culls its clusters, transforms and emits the visible
   ones, then restores the TEST and ZBUF registers. */
void func_003CE9A0(Q_3C8E70 *shell_header) {
    S_3C9078 *shell = (S_3C9078 *)shell_header;
    E_3C9078 *cluster;
    u8 *culled;
    s32 i;
    if (shell->n != 0) {
        func_003CF0C0(shell->items, shell->n, (u8 *)0x70003F00);
        func_003CEB38();
        culled = (u8 *)0x70003F00;
        cluster = shell->items;
        D_001DA050_003CE9A0[0] = 0x30000007;
        D_001DA050_003CE9A0[1] = (u32)D_1422E0;
        D_001DA050_003CE9A0[2] = 0;
        D_001DA050_003CE9A0[3] = 0x50000007;
        D_001DA050_003CE9A0 += 4;
        for (i = 0; i < shell->n; i++, cluster++, culled++) {
            if (*culled == 0) {
                u8 *cluster_data = cluster->base;
                u8 *triangles = cluster_data + cluster->h1C;
                u8 *vertices = cluster_data + cluster->h18;
                u8 *attributes = cluster_data + cluster->h1A;
                if (func_003CEBE0(vertices, (u8 *)0x70000000, cluster->h14) == 0) {
                    func_003CECD8(shell->items[i].h16, triangles, attributes, (u8 *)0x70000000);
                }
            }
        }
        func_003A97F8(0x47, 0x3180B);
        func_003A97F8(0x4E, ((D_1A1ED0[2] >> 13) | 0x1000000) | 0x100000000L);
    }
}
/* localdecomp:end func_003CE9A0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003CEB30);
