#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00589460 */
__asm__(".extern D_L39_0024BAC8_b, 4");
__asm__(".extern D_L39_0024CBD0_b, 4");
extern s32 mp_menu_frame_count_us;
extern s32 D_L39_0024BAC8_b;
extern u32 *draw_chain_next_mp_us;
extern u32 *D_L39_0024CBD0_b;
extern u8 D_1A3940[];
extern void packet_wait_flags_us(s32);
extern s32 func_139E08(s32);
extern void packet_buffers_reset_us(void);
extern void packet_buffer_swap_us(void);
extern void gfx_put_draw_env_mp(void);
extern void queue_clear_packet_us(s32);
extern void gfx_queue_second_draw_env_us(void);
extern void random_point_near_us(s32, unsigned long);
extern void display_list_send(void);

/* Draws arg0 passes of what is probably a fade-to-black: each pass renders a frame, writes a
 * draw-buffer packet with alpha stepped from (i << 7) / (i + 1), and flips buffers; then runs two
 * more frame set-ups. */
void fade_to_black_mp_us(s32 arg0) {
    s32 i;
    s32 t;

    packet_wait_flags_us(1);
    i = arg0 - 1;
    func_139E08(0);
    D_L39_0024BAC8_b = mp_menu_frame_count_us + 1;
    packet_buffers_reset_us();

    while (i >= 0) {
        gfx_put_draw_env_mp();
        queue_clear_packet_us(1);
        gfx_queue_second_draw_env_us();
        random_point_near_us(0x42, 0x8000000044UL);
        t = (i << 7) / (i + 1);
        i--;
        random_point_near_us(1, (long)(0x80 - t) << 24);

        draw_chain_next_mp_us[0] = 0x30000014;
        draw_chain_next_mp_us[1] = (u32)D_1A3940;
        draw_chain_next_mp_us[2] = 0;
        draw_chain_next_mp_us[3] = 0x50000014;
        D_L39_0024CBD0_b = draw_chain_next_mp_us + 4;

        packet_wait_flags_us(1);
        func_139E08(0);
        D_L39_0024BAC8_b = mp_menu_frame_count_us + 1;
        display_list_send();
        packet_buffer_swap_us();
    }

    packet_wait_flags_us(1);
    func_139E08(0);
    D_L39_0024BAC8_b = mp_menu_frame_count_us + 1;
    packet_buffers_reset_us();
    gfx_put_draw_env_mp();
    queue_clear_packet_us(1);
}
/* localdecomp:end func_L39_00589460 */
