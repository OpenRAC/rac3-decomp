#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/render/render_target_begin_mp.h"

/* localdecomp:start func_L39_00597FF8 */
typedef struct {
    u8 pad0[0x160];
    s16 w;
    s16 h;
    s16 psm;
    s16 fbp;
    u8 pad168[4];
    s16 zpsm;
    s16 zbp;
} MpRenderTargetState;

typedef struct {
    unsigned long FBP : 9;
    unsigned long pad09 : 7;
    unsigned long FBW : 6;
    unsigned long pad22 : 2;
    unsigned long PSM : 6;
    unsigned long pad30 : 2;
    unsigned long FBMSK : 32;
} GsFrameRegMp;

__asm__(".extern D_L39_0024CAD0, 16");
extern u32 *draw_chain_next_mp;
extern u32 *draw_chain_next_mp_b;
__asm__(".extern D_L39_0024CAD0_b, 4");
extern unsigned long D_001D4C70_sda;
extern MpRenderTargetState mp_video_state;
extern void zero_qwords(void *, s32);
extern void sce_gs_set_def_draw_env(void *, s32, s32, s32, s32, s32);

/* Redirects drawing to an off-screen buffer of 2^width_log2 by 2^height_log2 pixels at
   vram_address, records its size and a TEX0 value for it, and clears it with a black sprite. A
   nonzero own_depth_buffer puts the depth buffer just below the target instead of using the
   usual one. */
void render_target_begin_mp(s32 width_log2, s32 height_log2, s32 vram_address, s32 own_depth_buffer) {
    s32 width_in_64s_log2;
    unsigned long *draw_env;
    unsigned long *regs;
    unsigned long z;

    width_in_64s_log2 = width_log2 - 6;
    if (width_in_64s_log2 <= 0) {
        width_in_64s_log2 = 1;
    }
    mp_video_state.fbp = vram_address >> 13;
    mp_video_state.w = 1 << width_log2;
    mp_video_state.h = 1 << height_log2;
    D_001D4C70_sda = (unsigned long)(vram_address >> 8) | ((unsigned long)(1 << width_in_64s_log2) << 14) | ((unsigned long)width_log2 << 26) | ((unsigned long)height_log2 << 30) | ((unsigned long)1 << 34);
    zero_qwords(draw_chain_next_mp, 0xF0);
    draw_chain_next_mp[0] = 0x1000000E;
    draw_chain_next_mp[1] = 0;
    draw_chain_next_mp[2] = 0;
    draw_chain_next_mp[3] = 0x5000000E;
    draw_chain_next_mp += 4;
    regs = (unsigned long *)draw_chain_next_mp;
    regs[0] = 0x1000000000000008L;
    regs[1] = 0xE;
    draw_chain_next_mp_b = draw_chain_next_mp + 4;
    draw_env = (unsigned long *)draw_chain_next_mp_b;
    sce_gs_set_def_draw_env(draw_env, mp_video_state.psm, mp_video_state.w, mp_video_state.h, 3, 0);
    ((GsFrameRegMp *)draw_env)->FBP = mp_video_state.fbp;
    if (own_depth_buffer == 0) {
        draw_env[2] = (unsigned long)mp_video_state.zbp | ((unsigned long)(mp_video_state.zpsm & 0xF) << 24);
    } else {
        s32 t = width_log2 + height_log2;
        if (t > 16) {
            t = 16;
        }
        draw_env[2] = (unsigned long)((vram_address - (4 << t)) >> 13) | ((unsigned long)(mp_video_state.zpsm & 0xF) << 24);
    }
    draw_chain_next_mp += 0x20;
    regs = (unsigned long *)draw_chain_next_mp;
    regs[0] = 0x1000000000000001L;
    regs[1] = 0xE;
    regs[2] = 0x30003;
    regs[3] = 0x47;
    regs[4] = 0x4400000000008001L;
    regs[5] = 0x4410;
    regs[6] = 0x106;
    regs[7] = 0;
    regs[8] = (unsigned long)(0x8000 - mp_video_state.w * 8) | ((unsigned long)(0x8000 - mp_video_state.h * 8) << 16);
    regs[9] = (unsigned long)(mp_video_state.w * 8 + 0x8000) | ((unsigned long)(mp_video_state.h * 8 + 0x7FF0) << 16);
    draw_chain_next_mp += 0x14;
}
/* localdecomp:end func_L39_00597FF8 */
