#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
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
extern void func_L39_00590C70(float *);
extern void func_L39_00590508(float *, void *, float);
extern void func_L39_00591050(float *, void *, float *);
extern void func_L39_005FCFB8(int, void *, int);
extern void func_L39_005F4768(void);
extern void func_L39_005F44E0(void);
extern unsigned int func_L39_00590458(void *, unsigned int, unsigned int);

/* from rac2-decomp's func_002EF3B0 */
void func_L39_005F4690(void) {
    float m[16];
    unsigned char *p = draw_chain_next_mp;
    vram_alloc_next_mp = texture_allocation_base_mp;
    frame_draw_chain_start_mp = p;
    p += 0x10;
    draw_chain_next_mp_b = p;
    func_L39_00590C70(m);
    func_L39_00590508(m + 12, view_camera_mp, -1024.0f);
    m[15] = 1.0f;
    func_L39_00591050(m, view_camera_mp - 0x100, m);
    func_L39_005FCFB8(5, m, 4);
    func_L39_005FCFB8(0x14D, m, 4);
    mp_flush_cache(0);
    func_L39_005F4768();
    func_L39_005F44E0();
    func_L39_00590458(D_L39_002BA040, 0x3000, 0x40);
}
/* localdecomp:end func_L39_005F4690 */
