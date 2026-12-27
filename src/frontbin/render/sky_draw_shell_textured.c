#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/render/sky_draw_shell_textured.h"
#include "structs/render_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3CE2C0.c's earlier functions */
extern void sky_draw_shell_gouraud(SkyDrawShellTexturedView *);
extern void sky_draw_shell_textured(SkyDrawShellTexturedView *);

extern u32 *front_dma_cursor_003CE440;
extern s32 glow_draw_requested;
extern u8 sky_textured_flagged_packet[];
extern u8 sky_textured_packet[];
extern void sky_clusters_cull(SkyCluster *, s32, u8 *);
extern void sky_shell_combine_matrix(void);
extern s32 sky_cluster_project_vertices(u8 *, u8 *, s32);
extern s32 sky_cluster_emit_textured(s32, u8 *, u8 *, u8 *, s32);
/* localdecomp:start func_003CE440 */
/* Draws a textured sky shell: culls its clusters into flags at 0x70003F00, then transforms and
   emits each visible one. Sets bit 2 of `glow_draw_requested` when a shell with flag bit 1 drew anything. */
void sky_draw_shell_textured(SkyDrawShellTexturedView *shell_arg) {
    SkyShell *shell = (SkyShell *)shell_arg;
    SkyCluster *cluster;
    u8 *culled;
    s32 i;
    s32 second_mode;
    s32 drawn;
    s32 prev_texture;
    if (shell->n != 0) {
        sky_clusters_cull(shell->items, shell->n, (u8 *)0x70003F00);
        sky_shell_combine_matrix();
        culled = (u8 *)0x70003F00;
        second_mode = (shell->flags >> 1) & 1;
        front_dma_cursor_003CE440[0] = 0x30000007;
        drawn = 0;
        front_dma_cursor_003CE440[2] = 0;
        front_dma_cursor_003CE440[3] = 0x50000007;
        if (second_mode) front_dma_cursor_003CE440[1] = (u32)sky_textured_flagged_packet;
        else front_dma_cursor_003CE440[1] = (u32)sky_textured_packet;
        prev_texture = -1;
        front_dma_cursor_003CE440 += 4;
        for (i = 0, cluster = shell->items; i < shell->n; i++, cluster++, culled++) {
            if (*culled == 0) {
                u8 *data = cluster->base;
                u8 *c = data + cluster->unk_1C;
                u8 *vertices = data + cluster->unk_18;
                u8 *d = data + cluster->unk_1A;
                if (sky_cluster_project_vertices(vertices, (u8 *)0x70000000, cluster->unk_14) == 0) {
                    drawn = 1;
                    prev_texture = sky_cluster_emit_textured(cluster->unk_16, c, d, (u8 *)0x70000000, prev_texture);
                }
            }
        }
        if (second_mode && drawn) glow_draw_requested |= 4;
    }
}
/* localdecomp:end func_003CE440 */

typedef SkyCluster E_3C9078;
typedef struct {
    /* 0x00 */ s16 n;
    /* 0x02 */ u16 flags;
    /* 0x04 */ u8 pad[0xC];
    /* 0x10 */ E_3C9078 items[1];
} S_3C9078;
extern u32 *front_dma_cursor_003CE5E8;
extern u8 sky_gouraud_packet[];
extern s32 front_vram_layout[];
extern void sky_clusters_cull(E_3C9078 *, s32, u8 *);
extern void sky_cluster_emit_gouraud(s32, u8 *, u8 *, u8 *);
extern void packet_set_gs_register(s32, unsigned long);
/* localdecomp:start func_003CE5E8 */
/* Draws an untextured, Gouraud-shaded sky shell cluster by cluster, then restores the GS TEST
   and depth buffer registers. From rac1-decomp's SkyDrawShellGouraud. */
void sky_draw_shell_gouraud(SkyDrawShellTexturedView *shell_arg) {
    S_3C9078 *shell = (S_3C9078 *)shell_arg;
    E_3C9078 *cluster;
    u8 *culled;
    s32 i;
    if (shell->n != 0) {
        sky_clusters_cull(shell->items, shell->n, (u8 *)0x70003F00);
        sky_shell_combine_matrix();
        culled = (u8 *)0x70003F00;
        cluster = shell->items;
        front_dma_cursor_003CE5E8[0] = 0x30000007;
        front_dma_cursor_003CE5E8[1] = (u32)sky_gouraud_packet;
        front_dma_cursor_003CE5E8[2] = 0;
        front_dma_cursor_003CE5E8[3] = 0x50000007;
        front_dma_cursor_003CE5E8 += 4;
        for (i = 0; i < shell->n; i++, cluster++, culled++) {
            if (*culled == 0) {
                u8 *data = cluster->base;
                u8 *c = data + cluster->unk_1C;
                u8 *vertices = data + cluster->unk_18;
                u8 *d = data + cluster->unk_1A;
                if (sky_cluster_project_vertices(vertices, (u8 *)0x70000000, cluster->unk_14) == 0) {
                    sky_cluster_emit_gouraud(shell->items[i].unk_16, c, d, (u8 *)0x70000000);
                }
            }
        }
        packet_set_gs_register(0x47, 0x3180B);
        {
            s32 *buffers = front_vram_layout;
            packet_set_gs_register(0x4E, ((buffers[2] >> 13) | 0x1000000) | 0x100000000L);
        }
    }
}
/* localdecomp:end func_003CE5E8 */

LINKER_REMNANT("asm/remnants", func_003CE778);
