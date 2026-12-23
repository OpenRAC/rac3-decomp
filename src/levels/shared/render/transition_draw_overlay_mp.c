#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/mp_core/single/d_00241128.h"
#include "names/levels/shared.h"

/* declared by functions of L39_0060B428.c, which this file was cut from */
extern void transition_draw_overlay_mp(void);

/* localdecomp:start func_L39_0060B478 */
extern void packet_set_gs_register(s32, unsigned long);
extern void screen_fill_rgba_mp(s32, s32, s32, s32);
__asm__(".extern D_001DA140_sda, 4");
extern f32 D_001DA140_sda;

/* Draws a black full-screen fade of strength D_001DA140 (0 to 1) over the frame. */
void transition_draw_overlay_mp(void)
{
    packet_set_gs_register(0x42, 0x8000000044UL);
    screen_fill_rgba_mp(0, 0, 0, (s32)(D_001DA140_sda * 128.0f));
}
/* localdecomp:end func_L39_0060B478 */

/* localdecomp:start func_L39_0060B4C8 */
typedef struct {
    u16 a, count;
} MpTransitionState;
extern MpTransitionState mp_transition_state[];
extern s32 mp_current_mode, mp_frame_count;
__asm__(".extern D_001DA108_sda, 4");
__asm__(".extern D_001DA10C_sda, 4");
__asm__(".extern D_001DA124_sda, 4");
extern s32 (*D_001DA108_sda)(s32);
extern void (*D_001DA10C_sda)(s32);
extern u32 D_001DA124_sda;
extern void particle_update_all(void);

/* Runs one frame of the transition: calls its step callback with load_done, updates particles if
   the scene flags ask, calls its event callback and counts the frame. Returns the step
   callback's result. */
s32 transition_update_mp(s32 load_done)
{
    s32 done;
    mp_current_mode = 6;
    mp_transition_state[8].count++;
    done = D_001DA108_sda(load_done);
    if (D_001DA124_sda & 16)
        particle_update_all();
    if (D_001DA10C_sda)
        D_001DA10C_sda(load_done);
    mp_frame_count++;
    return done;
}
/* localdecomp:end func_L39_0060B4C8 */
