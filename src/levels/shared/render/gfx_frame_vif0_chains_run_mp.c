#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/render/gfx_frame_vif0_chains_run_mp.h"

/* localdecomp:start func_L39_005F61A0 */
extern void packet_set_gs_register(s32, unsigned long);
extern void mp_flush_cache(s32);
extern void func_003D9E28(void);
extern void moby_textures_upload_frame(void);
extern void func_003DCEA0(void);
extern void func_003DAD90(void);
extern void func_003DC160(void);
extern void vif0_send_chain(void *);
extern void copy_qwords(void *, void *, s32);
extern u8 render_frame_vif0_chain[];
extern u8 mp_scene_vif0_chain[];
extern s32 vram_alloc_next_mp;
extern s32 texture_allocation_base_mp;
extern u8 *draw_chain_next_mp;
extern u8 mp_frame_tail_packet[];

/* Sets the GS test register, restores the texture cursor to the saved base, runs the frame's
   setup and both VIF0 chains, then appends a fixed 32 byte packet to the DMA list. */
void gfx_frame_vif0_chains_run_mp(void)
{
    packet_set_gs_register(0x47, 0x5340B);
    vram_alloc_next_mp = texture_allocation_base_mp;
    mp_flush_cache(0);
    func_003D9E28();
    moby_textures_upload_frame();
    mp_flush_cache(0);
    func_003DCEA0();
    vif0_send_chain(render_frame_vif0_chain);
    func_003DAD90();
    func_003DC160();
    vif0_send_chain(mp_scene_vif0_chain);
    copy_qwords(draw_chain_next_mp, mp_frame_tail_packet, 0x20);
    draw_chain_next_mp += 0x20;
}
/* localdecomp:end func_L39_005F61A0 */
