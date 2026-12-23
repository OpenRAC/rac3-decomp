#include "common.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L24_003B6320 (src/levels/24_insomniac_museum/L24_003B6050.c): 0.12 -> 0.1 */
/* localdecomp:start func_L24_003B4728 */
extern s32 level_current_us;
extern s32 bomb_game_player1_init(void);
extern void moby_attach_to_joint(void *, s32, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void bomb_game_player1_beams_draw(void);
extern void bomb_game_player1_trail_record(void *);
extern f32 moby_anim_frame_number(void *);
extern void func_003C4138(void *, f32, f32);

/* Per-frame update: returns 1 early on first frame when `bomb_game_player1_init` says so; otherwise
 * advances a counter, queues draw callbacks, eases two floats by animation frame, and sets height
 * to 101.86 or 48.84 by a global. */
s32 bomb_game_player1_common_update(u8 *a0) {
    u8 *p = *(u8 **)(a0 + 0x68);
    f32 f1;
    if (a0[0x20] == 0 && bomb_game_player1_init() != 0) {
        return 1;
    }
    if (*(s32 *)(p + 0x900) < 6) {
        *(s32 *)(p + 0x900) += 1;
    }
    if (*(s32 *)(p + 0x8DC) != 0) {
        moby_attach_to_joint(a0, *(s32 *)(p + 0x8DC), 0, 0);
        draw_callback2_add(bomb_game_player1_beams_draw, a0);
        bomb_game_player1_trail_record(a0);
    }
    f1 = moby_anim_frame_number(a0);
    if (a0[0x43] == 0 || (a0[0x42] == 3 && f1 > 17.0f)) {
        func_003C4138(p + 0x8E4, 2.0f, 0.100000009f);
        func_003C4138(p + 0x8E8, 2.0f, 0.100000009f);
    } else if (a0[0x42] == 5 && f1 > 16.0f) {
        func_003C4138(p + 0x8E4, 3.5f, 0.100000009f);
        func_003C4138(p + 0x8E8, 1.5f, 0.100000009f);
    }
    if (level_current_us == 0x18) {
        *(f32 *)(a0 + 0x18) = 101.86f;
    } else {
        *(f32 *)(a0 + 0x18) = 48.84f;
    }
    return 0;
}
/* localdecomp:end func_L24_003B4728 */
