#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/render/gfx_begin_render_frame.h"

/* localdecomp:start func_L39_005F4690 */
__asm__(".extern D_L39_0024C9CC, 16");
__asm__(".extern D_L39_002402F4, 16");
__asm__(".extern D_L39_002402F0, 16");
__asm__(".extern D_L39_0024CAD0, 16");
__asm__(".extern D_L39_0024CAD0_b, 4");
extern unsigned char *draw_chain_next_mp;
extern unsigned char *draw_chain_next_mp_b;
extern unsigned char *frame_draw_chain_start_mp;
extern int texture_allocation_base_mp;
extern int vram_alloc_next_mp;
extern char view_camera_mp[];
extern int D_L39_002BA040[];
extern void mp_flush_cache(int);
extern void mat4_identity(float *);
extern void vec_scale(float *, void *, float);
extern void mat4_multiply(float *, void *, float *);
extern void packet_add_vu_unpack(int, void *, int);
extern void tfrag_proc(void);
extern void tfrag_upload_textures(void);
extern unsigned int spr_dma_from_start(void *, unsigned int, unsigned int);

/* from rac2-decomp's func_002EF3B0 */
void gfx_begin_render_frame(void) {
    float m[16];
    unsigned char *p = draw_chain_next_mp;
    vram_alloc_next_mp = texture_allocation_base_mp;
    frame_draw_chain_start_mp = p;
    p += 0x10;
    draw_chain_next_mp_b = p;
    mat4_identity(m);
    vec_scale(m + 12, view_camera_mp, -1024.0f);
    m[15] = 1.0f;
    mat4_multiply(m, view_camera_mp - 0x100, m);
    packet_add_vu_unpack(5, m, 4);
    packet_add_vu_unpack(0x14D, m, 4);
    mp_flush_cache(0);
    tfrag_proc();
    tfrag_upload_textures();
    spr_dma_from_start(D_L39_002BA040, 0x3000, 0x40);
}
/* localdecomp:end func_L39_005F4690 */
