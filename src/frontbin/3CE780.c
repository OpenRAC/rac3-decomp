#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/3ce780.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
typedef struct { u8 pad[0x10]; u8 *base; s16 h14; s16 h16; s16 h18; s16 h1A; s16 h1C; s16 h1E; } SkyCluster;
extern void sky_clusters_cull(SkyCluster *, s32, u8 *);
extern void sky_shell_combine_matrix(void);
extern s32 sky_cluster_project_vertices(u8 *, u8 *, s32);
extern s32 sky_cluster_emit_textured(s32, u8 *, u8 *, u8 *, s32);
typedef SkyCluster E_3C9078;
extern void sky_clusters_cull(E_3C9078 *, s32, u8 *);
extern void sky_cluster_emit_gouraud(s32, u8 *, u8 *, u8 *);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/handwritten", func_003CE780);

ASM_FUNC("asm/handwritten", func_003CE828);

ASM_FUNC("asm/handwritten", func_003CE920);

ASM_FUNC("asm/handwritten", func_003CEA20);

ASM_FUNC("asm/handwritten", func_003CED08);
