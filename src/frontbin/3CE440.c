#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3CE2C0.c's earlier functions */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
typedef struct { u16 pad; u16 flags; } Q_3C8E70;
extern void func_003CE5E8(Q_3C8E70 *);
extern void func_003CE440(Q_3C8E70 *);

typedef struct { u8 pad[0x10]; u8 *base; s16 h14; s16 h16; s16 h18; s16 h1A; s16 h1C; s16 h1E; } E_3C8ED0;
typedef struct { s16 n; u16 flags; u8 pad[0xC]; E_3C8ED0 items[1]; } S_3C8ED0;
extern u32 *D_001DA050_003CE440;
extern s32 D_001D9348;
extern u8 D_001423C0[];
extern u8 D_00142350[];
extern void func_003CED08(E_3C8ED0 *, s32, u8 *);
extern void func_003CE780(void);
extern s32 func_003CE828(u8 *, u8 *, s32);
extern s32 func_003CEA20(s32, u8 *, u8 *, u8 *, s32);
/* localdecomp:start func_003CE440 */
/* Draws a textured sky shell: culls its clusters into flags at 0x70003F00, then transforms and
   emits each visible one. Sets bit 2 of D_001D9348 when a shell with flag bit 1 drew anything. */
void func_003CE440(Q_3C8E70 *shell_arg) {
    S_3C8ED0 *shell = (S_3C8ED0 *)shell_arg;
    E_3C8ED0 *cluster;
    u8 *culled;
    s32 i;
    s32 second_mode;
    s32 drawn;
    s32 prev_texture;
    if (shell->n != 0) {
        func_003CED08(shell->items, shell->n, (u8 *)0x70003F00);
        func_003CE780();
        culled = (u8 *)0x70003F00;
        second_mode = (shell->flags >> 1) & 1;
        D_001DA050_003CE440[0] = 0x30000007;
        drawn = 0;
        D_001DA050_003CE440[2] = 0;
        D_001DA050_003CE440[3] = 0x50000007;
        if (second_mode) D_001DA050_003CE440[1] = (u32)D_001423C0;
        else D_001DA050_003CE440[1] = (u32)D_00142350;
        prev_texture = -1;
        D_001DA050_003CE440 += 4;
        for (i = 0, cluster = shell->items; i < shell->n; i++, cluster++, culled++) {
            if (*culled == 0) {
                u8 *data = cluster->base;
                u8 *c = data + cluster->h1C;
                u8 *vertices = data + cluster->h18;
                u8 *d = data + cluster->h1A;
                if (func_003CE828(vertices, (u8 *)0x70000000, cluster->h14) == 0) {
                    drawn = 1;
                    prev_texture = func_003CEA20(cluster->h16, c, d, (u8 *)0x70000000, prev_texture);
                }
            }
        }
        if (second_mode && drawn) D_001D9348 |= 4;
    }
}
/* localdecomp:end func_003CE440 */

typedef E_3C8ED0 E_3C9078;
typedef struct { s16 n; u16 flags; u8 pad[0xC]; E_3C9078 items[1]; } S_3C9078;
extern u32 *D_001DA050_003CE5E8;
extern u8 D_1422E0[];
extern s32 D_1A1ED0[];
extern void func_003CED08(E_3C9078 *, s32, u8 *);
extern void func_003CE780(void);
extern s32 func_003CE828(u8 *, u8 *, s32);
extern void func_003CE920(s32, u8 *, u8 *, u8 *);
extern void func_003A9440(s32, unsigned long);
/* localdecomp:start func_003CE5E8 */
/* Draws an untextured, Gouraud-shaded sky shell cluster by cluster, then restores the GS TEST
   and depth buffer registers. From rac1-decomp's SkyDrawShellGouraud. */
void func_003CE5E8(Q_3C8E70 *shell_arg) {
    S_3C9078 *shell = (S_3C9078 *)shell_arg;
    E_3C9078 *cluster;
    u8 *culled;
    s32 i;
    if (shell->n != 0) {
        func_003CED08(shell->items, shell->n, (u8 *)0x70003F00);
        func_003CE780();
        culled = (u8 *)0x70003F00;
        cluster = shell->items;
        D_001DA050_003CE5E8[0] = 0x30000007;
        D_001DA050_003CE5E8[1] = (u32)D_1422E0;
        D_001DA050_003CE5E8[2] = 0;
        D_001DA050_003CE5E8[3] = 0x50000007;
        D_001DA050_003CE5E8 += 4;
        for (i = 0; i < shell->n; i++, cluster++, culled++) {
            if (*culled == 0) {
                u8 *data = cluster->base;
                u8 *c = data + cluster->h1C;
                u8 *vertices = data + cluster->h18;
                u8 *d = data + cluster->h1A;
                if (func_003CE828(vertices, (u8 *)0x70000000, cluster->h14) == 0) {
                    func_003CE920(shell->items[i].h16, c, d, (u8 *)0x70000000);
                }
            }
        }
        func_003A9440(0x47, 0x3180B);
        {
            s32 *buffers = D_1A1ED0;
            func_003A9440(0x4E, ((buffers[2] >> 13) | 0x1000000) | 0x100000000L);
        }
    }
}
/* localdecomp:end func_003CE5E8 */

LINKER_REMNANT("asm/remnants", func_003CE778);
