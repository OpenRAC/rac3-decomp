#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/3ceb38.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
typedef struct { u8 pad[0x10]; u8 *base; s16 h14; s16 h16; s16 h18; s16 h1A; s16 h1C; s16 h1E; } SkyCluster;
extern void sky_clusters_cull(SkyCluster *, s32, u8 *);
extern void sky_shell_combine_matrix(void);
extern s32 sky_cluster_project_vertices(u8 *, u8 *, s32);
extern s32 sky_cluster_emit_textured(s32, u8 *, u8 *, u8 *, s32);
typedef SkyCluster E_3C9078;
extern void sky_clusters_cull(E_3C9078 *, s32, u8 *);
extern void sky_cluster_emit_gouraud(s32, u8 *, u8 *, u8 *);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/boot_elf/handwritten", func_003CEB38);

ASM_FUNC("asm/boot_elf/handwritten", func_003CEBE0);

ASM_FUNC("asm/boot_elf/handwritten", func_003CECD8);

ASM_FUNC("asm/boot_elf/handwritten", func_003CEDD8);

ASM_FUNC("asm/boot_elf/handwritten", func_003CF0C0);
