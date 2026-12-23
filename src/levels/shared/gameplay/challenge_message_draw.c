#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"

typedef struct {
    u8 pad[0x34];
    u16 h34;
    u8 pad36[0x32];
    s32 *w68;
} MissionResultMoby;
typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x1C - 0x14];
    s32 w1C;
    u8 pad20[0x30 - 0x20];
    s32 w30;
} EnemySpawnerCounts;
typedef struct {
    u8 pad0[0x68];
    EnemySpawnerCounts *p68;
} EnemySpawnerMoby;
typedef int u128_3B5048 __attribute__((mode(TI)));
typedef struct { u8 p0[0x10]; s32 w10; u8 p14[0x30]; u16 h44; } PoolMobyClass;
typedef struct { u8 p0[0x81]; u8 b81; u16 h82; } PoolMobySourceVars;
typedef struct {
    u8 p0[0x10]; u128_3B5048 pos; u8 b20; u8 b21; u8 p22[2]; PoolMobyClass *w24; u8 p28[8];
    u8 b30; u8 b31; u16 h32; u16 h34; u8 p36[0x32]; PoolMobySourceVars *w68; u8 p6C[0x13]; u8 b7F; u8 p80[0x15]; u8 b95;
    u8 p96[2]; s32 w98; u8 p9C[0x24]; u8 vC0[0x30]; u128_3B5048 vF0;
} PoolMoby;
typedef struct { f32 f0; s16 h4; } PoolMobyHealth;
typedef struct { s16 h0; s16 h2; u8 b4; u8 b5; u8 b6; u8 p7[0x13]; u8 b1A; u8 p1B[0x1D]; s16 h38; } PoolMobyTint;
typedef struct { u8 p0[8]; void *w8; } PoolMobyOwnerLink;
typedef struct UpdatableMoby {
    u8 pad[0x24];
    s32 w24;
    u8 pad28[0x3C];
    void (*fn64)(struct UpdatableMoby *);
} UpdatableMoby;
typedef void (*Fn_003B52B0)(u8 *, s32);

extern void moby_set_state(s32, s32, s32);
extern u8 *moby_array;
extern void challenge_round_release_carriers(u8 *a0);
extern u8 *challenge_next_round(u8 *a0);
extern u8 *level_cuboids_l01[];
extern void hero_teleport(u8 *, u8 *, s32, s32);
extern void camera_fixed_reset(s32);
extern s32 challenge_round_enemy_total(u8 *);

/* localdecomp:start func_L01_003B42E8 */
extern s32 text_get(s32);
extern s32 libc_sprintf();
extern void font_set_window_forward(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void text_box_draw(u16 *, long, char *, s32, unsigned long, f32, f32);
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);
extern void hud_box_frame_draw(s32, s32, f32, f32, f32, f32);
extern char challenge_message_buffer[];
typedef struct { u8 p0[4]; s32 w4; u8 p8[0xE8]; } ChallengeRewardItemRow;
extern ChallengeRewardItemRow weapon_table_l01[];
extern u8 challenge_message_format_item_extra[];
extern u8 challenge_message_format_extra[];
extern u8 challenge_message_format_item[];
extern u8 challenge_message_format_amount[];
extern u8 challenge_message_format_plain[];
extern f32 screen_scale_y;
__asm__(".extern D_L01_001E11A4, 16");
extern s32 level_gui_aspect_mode;
__asm__(".extern D_L01_001E11A0, 16");
extern s32 screen_center_x;
__asm__(".extern D_001D4BC8, 16");
extern s32 D_L01_001D64E8;
__asm__(".extern D_L01_001D64E8, 16");

/* Scales a vertical screen coordinate by the factor at `screen_scale_y` and rounds it to the
   nearest integer. */
static __inline__ s32 scale_003B42E8(f32 y) {
    f32 zero_a = 0.0f, zero_b = 0.0f;
    return (s32)(y * screen_scale_y + 0.5f + (level_gui_aspect_mode == 1 ? zero_a : zero_b));
}

/* Builds a message from the text number and the optional amount, item name and extra phrase,
   then draws it in a framed box near the bottom center of the screen. */
void challenge_message_draw(s32 text_id, s32 amount, s32 item, s32 extra_phrase) {
    u32 text_color = 0x8066CCFF;
    s32 box_y = 0x100;
    u16 text_box[16];
    s32 h, w;
    s32 c, b, item_name;

    if (amount != 0 || item != 0 || extra_phrase != 0) {
        s32 x = text_get(0x125C);
        if (amount != 0) {
            if (extra_phrase != 0) {
                if (item != 0) {
                    c = text_get(0x282);
                    b = text_get(0x12B4);
                    item_name = text_get(((ChallengeRewardItemRow *)(item * 0xF0 + (u8 *)weapon_table_l01))->w4);
                    libc_sprintf(challenge_message_buffer, challenge_message_format_item_extra, text_get(text_id), b, x, item_name, x, amount, c);
                } else {
                    c = text_get(0x282);
                    b = text_get(0x12B4);
                    libc_sprintf(challenge_message_buffer, challenge_message_format_extra, text_get(text_id), b, x, amount, c);
                }
            } else {
                if (item != 0) {
                    c = text_get(0x282);
                    item_name = text_get(((ChallengeRewardItemRow *)(item * 0xF0 + (u8 *)weapon_table_l01))->w4);
                    libc_sprintf(challenge_message_buffer, challenge_message_format_item, text_get(text_id), x, item_name, x, amount, c);
                } else {
                    c = text_get(0x282);
                    libc_sprintf(challenge_message_buffer, challenge_message_format_amount, text_get(text_id), x, amount, c);
                }
            }
        }
    } else {
        libc_sprintf(challenge_message_buffer, challenge_message_format_plain, text_get(text_id));
    }
    font_set_window_forward((s16 *)text_box, scale_003B42E8((f32)box_y), scale_003B42E8(384.0f), screen_center_x - 0x90, screen_center_x + 0x90, screen_center_x, 0x140, 0x10, 0x27);
    text_box[12] = 2;
    text_box[13] = 2;
    text_box_draw(text_box, text_color, challenge_message_buffer, -1, 0x80000000UL, 1.0f, 1.0f);
    w = (s16)text_box[6] / 2 + 8;
    h = (s16)text_box[7] / 2 + 8;
    draw_rounded_box((s16)text_box[5] - h, (s16)text_box[5] + h, (s16)text_box[4] - w, (s16)text_box[4] + w, 0x33, 0x331465B7);
    hud_box_frame_draw(0x60, 0x332299DE, (s16)text_box[5] - h, (s16)text_box[5] + h, (s16)text_box[4] - w, (s16)text_box[4] + w);
    text_box[9] &= 0xFFFB;
    text_box_draw(text_box, text_color, challenge_message_buffer, -1, 0x80000000UL, 1.0f, 1.0f);
    D_L01_001D64E8 = 1;
}
/* localdecomp:end func_L01_003B42E8 */
