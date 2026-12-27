#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/sky_draw_shell_textured.h"
#include "structs/render_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void sky_draw_shell_gouraud(SkyDrawShellTexturedView *);
extern void sky_draw_shell_textured(SkyDrawShellTexturedView *);

extern u32 *packet_write_ptr_003CE7F8;
extern s32 frame_blur_request_flags;
extern u8 sky_textured_flagged_packet[];
extern u8 sky_textured_packet[];
extern void sky_clusters_cull(SkyCluster *, s32, u8 *);
extern void sky_shell_combine_matrix(void);
extern s32 sky_cluster_project_vertices(u8 *, u8 *, s32);
extern s32 sky_cluster_emit_textured(s32, u8 *, u8 *, u8 *, s32);
/* localdecomp:start func_003CE7F8 */
/* from rac3-uya-decomp's func_003CE690 */
/* Draws one textured sky shell: visibility flags for its clusters are written to scratchpad
   0x70003F00, then every cluster that is not culled and not fully off screen is transformed and
   appended to the DMA list. Probably sets bit 2 of `frame_blur_request_flags` when flag bit 1 of the shell is
   set and something was drawn. */
void sky_draw_shell_textured(SkyDrawShellTexturedView *shell_header) {
    SkyShell *shell = (SkyShell *)shell_header;
    SkyCluster *cluster;
    u8 *culled;
    s32 i;
    s32 special_setup;
    s32 drawn;
    s32 last_texture;
    if (shell->n != 0) {
        sky_clusters_cull(shell->items, shell->n, (u8 *)0x70003F00);
        sky_shell_combine_matrix();
        culled = (u8 *)0x70003F00;
        special_setup = (shell->flags >> 1) & 1;
        packet_write_ptr_003CE7F8[0] = 0x30000007;
        drawn = 0;
        packet_write_ptr_003CE7F8[2] = 0;
        packet_write_ptr_003CE7F8[3] = 0x50000007;
        if (special_setup) packet_write_ptr_003CE7F8[1] = (u32)sky_textured_flagged_packet;
        else packet_write_ptr_003CE7F8[1] = (u32)sky_textured_packet;
        last_texture = -1;
        packet_write_ptr_003CE7F8 += 4;
        for (i = 0, cluster = shell->items; i < shell->n; i++, cluster++, culled++) {
            if (*culled == 0) {
                u8 *cluster_data = cluster->base;
                u8 *triangles = cluster_data + cluster->unk_1C;
                u8 *vertices = cluster_data + cluster->unk_18;
                u8 *attributes = cluster_data + cluster->unk_1A;
                if (sky_cluster_project_vertices(vertices, (u8 *)0x70000000, cluster->unk_14) == 0) {
                    drawn = 1;
                    last_texture = sky_cluster_emit_textured(cluster->unk_16, triangles, attributes, (u8 *)0x70000000, last_texture);
                }
            }
        }
        if (special_setup && drawn) frame_blur_request_flags |= 4;
    }
}
/* localdecomp:end func_003CE7F8 */

typedef SkyCluster E_3C9078;
typedef struct {
    /* 0x00 */ s16 n;
    /* 0x02 */ u16 flags;
    /* 0x04 */ u8 pad[0xC];
    /* 0x10 */ E_3C9078 items[1];
} S_3C9078;
extern u32 *packet_write_ptr_003CE9A0;
extern u8 sky_gouraud_packet[];
extern s32 gs_buffer_addresses[];
extern void sky_clusters_cull(E_3C9078 *, s32, u8 *);
extern void sky_cluster_emit_gouraud(s32, u8 *, u8 *, u8 *);
extern void packet_set_gs_register(s32, unsigned long);
/* localdecomp:start func_003CE9A0 */
/* Draws one untextured (gouraud) sky shell: culls its clusters, transforms and emits the visible
   ones, then restores the TEST and ZBUF registers. */
void sky_draw_shell_gouraud(SkyDrawShellTexturedView *shell_header) {
    S_3C9078 *shell = (S_3C9078 *)shell_header;
    E_3C9078 *cluster;
    u8 *culled;
    s32 i;
    if (shell->n != 0) {
        sky_clusters_cull(shell->items, shell->n, (u8 *)0x70003F00);
        sky_shell_combine_matrix();
        culled = (u8 *)0x70003F00;
        cluster = shell->items;
        packet_write_ptr_003CE9A0[0] = 0x30000007;
        packet_write_ptr_003CE9A0[1] = (u32)sky_gouraud_packet;
        packet_write_ptr_003CE9A0[2] = 0;
        packet_write_ptr_003CE9A0[3] = 0x50000007;
        packet_write_ptr_003CE9A0 += 4;
        for (i = 0; i < shell->n; i++, cluster++, culled++) {
            if (*culled == 0) {
                u8 *cluster_data = cluster->base;
                u8 *triangles = cluster_data + cluster->unk_1C;
                u8 *vertices = cluster_data + cluster->unk_18;
                u8 *attributes = cluster_data + cluster->unk_1A;
                if (sky_cluster_project_vertices(vertices, (u8 *)0x70000000, cluster->unk_14) == 0) {
                    sky_cluster_emit_gouraud(shell->items[i].unk_16, triangles, attributes, (u8 *)0x70000000);
                }
            }
        }
        packet_set_gs_register(0x47, 0x3180B);
        packet_set_gs_register(0x4E, ((gs_buffer_addresses[2] >> 13) | 0x1000000) | 0x100000000L);
    }
}
/* localdecomp:end func_003CE9A0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003CEB30);
