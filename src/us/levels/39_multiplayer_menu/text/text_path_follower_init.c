#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/vector.h"

/* localdecomp:start func_L39_005FFE38 */
typedef struct {
    Vec2f *unk_00;
    Vec2f *unk_04;
    u8 pad8[0x80];
    u8 unk_88[1];
    u8 pad89[0xFE];
    u8 unk_187;
    u8 pad188[8];
    s32 unk_190;
    u8 pad194[4];
    s32 unk_198;
    u8 pad19C[8];
    s32 mode;
    u8 pad1A8[0xC];
    s32 unk_1B4;
    void *unk_1B8;
} Obj;

extern s32 *mp_local_player_count_us;
extern f32 mp_split_text_width_table_us;
extern s32 text_width_font1(void *, s32);
extern s32 font_string_width_unscaled(void *, s32);
extern s32 func_L01_00444338_005FFE38(void *, s32, f32);

/* Initializes a path-follower object: stores the start point and mode, then by mode builds a path
 * via `text_width_font1`, `font_string_width_unscaled` or func_L01_00444338_005FFE38 (probably colour_lerp2),
 * and sets its fields to the running state. */
void text_path_follower_init_us(Obj *o, s32 mode, s32 arg2, f32 x, f32 y) {
    void *list = o->unk_88;
    s32 t;

    o->unk_00->x = x;
    o->unk_00->y = y;
    o->unk_198 = arg2;
    o->unk_187 = 0;
    o->unk_1B8 = list;
    o->mode = mode;
    switch (mode) {
    case 0:
        o->unk_1B4 = text_width_font1(list, -1);
        break;
    case 1:
        t = *mp_local_player_count_us;
        if (t > 1) {
            s32 i = t - 1;

            o->unk_1B4 = func_L01_00444338_005FFE38(list, -1, (&mp_split_text_width_table_us)[i] / mp_split_text_width_table_us);
        } else {
            o->unk_1B4 = font_string_width_unscaled(list, -1);
        }
        break;
    case 2:
        break;
    }
    o->unk_190 = 1;
    o->unk_04->x = 1.0f;
}
/* localdecomp:end func_L39_005FFE38 */
