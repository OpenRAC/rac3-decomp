#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l24_001df51c.h"

typedef struct {
    u8 b[0x1C];
} TextBoxLayout;

/* localdecomp:start func_L24_003C4E38 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x1E0];
    s16 h1E0;
    u8 pad1E2[0x25ED - 0x1E2];
    u8 b25ED;
    u8 pad25EE[0x27FC - 0x25EE];
    s32 w27FC;
} HeroTeleportState;
extern HeroTeleportState hero;
__asm__(".extern D_001A4BE0, 16");
extern u8 hero_position[];
extern u8 *hero_pad;
extern u8 *moby_array;
extern f32 screen_fade_level;
__asm__(".extern D_L24_001DEED0, 16");
extern u8 *cuboids;
__asm__(".extern D_L24_001DF600, 16");
extern s32 D_L24_002CF5B0[];
extern void moby_set_state(void *, s32, s32);
extern f32 approach_float(void *, f32, f32);
extern void level_chunk_load(s32, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void moby_update_bounds(void *);
extern f32 vec_distance_xy(void *, void *);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern s32 message_slot_release(s32, s32);
extern void museum_teleporter_prompt_draw(void);

/* Update of a museum teleporter: within 6 units it offers a prompt, and on triangle fades the
   screen, moves the hero to the destination cuboid and fades back. A pvar flag marks that the
   return trip, offered while away, comes next. */
void museum_teleporter_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 state = moby[0x20];
    if (state == 0) {
        if (*(s32 *)(pvars + 0xC) != -1) {
            u8 *linked_moby = moby_array + (*(s32 *)(pvars + 0xC) << 8);
            *(u8 **)(pvars + 0x10) = linked_moby;
            *(u128_t *)(pvars + 0x20) = *(u128_t *)(linked_moby + 0x10);
            *(u128_t *)(pvars + 0x30) = *(u128_t *)(linked_moby + 0xF0);
        } else {
            *(u8 **)(pvars + 0x10) = 0;
        }
        *(s32 *)pvars = 0;
        moby[0x30] = 0xFF;
        *(f32 *)(pvars + 0x14) = 0.0f;
        moby_set_state(moby, 1, -1);
    } else {
        if (*(s32 *)(pvars + 0x4) == -1) {
            return;
        }
        if (*(s32 *)(pvars + 0x8) == -1) {
            return;
        }
        if (state == 2) {
            hero.h1E0 = 5;
            hero.b25ED = 1;
            approach_float(pvars + 0x14, 1.0f, 0.100000009f);
            screen_fade_level = *(f32 *)(pvars + 0x14);
            if (*(f32 *)(pvars + 0x14) != 1.0f) {
                return;
            }
            if (*(s32 *)pvars != 0) {
                hero.w27FC = 0;
                level_chunk_load(1, 0);
                hero_teleport(cuboids + (*(s32 *)(pvars + 0x8) << 7) + 0x30, cuboids + (*(s32 *)(pvars + 0x8) << 7) + 0x70, 0, 1);
            } else {
                hero.w27FC = 0;
                level_chunk_load(0, 0);
                hero_teleport(cuboids + (*(s32 *)(pvars + 0x4) << 7) + 0x30, cuboids + (*(s32 *)(pvars + 0x4) << 7) + 0x70, 0, 1);
            }
            moby_set_state(moby, 3, -1);
            return;
        }
        if (state == 3) {
            approach_float(pvars + 0x14, 0.0f, 0.100000009f);
            screen_fade_level = *(f32 *)(pvars + 0x14);
            if (*(f32 *)(pvars + 0x14) != 0.0f) {
                return;
            }
            moby_set_state(moby, 1, -1);
            return;
        }
    }
    if (*(s32 *)pvars != 0) {
        if (D_L24_002CF5B0[0] != 0) {
            return;
        }
        draw_callback2_add(museum_teleporter_prompt_draw, moby);
        if (!(*(u32 *)(hero_pad + 0x1A4) & 0x10)) {
            return;
        }
        if (*(u8 **)(pvars + 0x10) != 0) {
            *(u128_t *)(*(u8 **)(pvars + 0x10) + 0x10) = *(u128_t *)(pvars + 0x20);
            *(u128_t *)(*(u8 **)(pvars + 0x10) + 0xF0) = *(u128_t *)(pvars + 0x30);
            (*(u8 **)(pvars + 0x10))[0x20] = 0;
            moby_update_bounds(*(u8 **)(pvars + 0x10));
        }
        *(s32 *)pvars = 0;
        moby_set_state(moby, 2, -1);
        return;
    }
    if (vec_distance_xy(hero_position, moby + 0x10) <= 6.0f) {
        message_slot_show(0, 4, 0x16B8, 1, 0, 0, 0);
        if (*(u32 *)(hero_pad + 0x1A4) & 0x10) {
            *(s32 *)pvars = 1;
            message_slot_release(0, 4);
            moby_set_state(moby, 2, -1);
        }
    }
}
/* localdecomp:end func_L24_003C4E38 */

/* localdecomp:start func_L24_003C5138 */
extern u8 museum_teleporter_prompt_layout[];
extern s32 text_get(s32);
extern void gui_draw_framed_message(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Draw callback: draws text 0x850 using the text box layout at `museum_teleporter_prompt_layout`. */
void museum_teleporter_prompt_draw(void) {
    TextBoxLayout box;
    s32 text;

    box = *(TextBoxLayout *)museum_teleporter_prompt_layout;
    text = text_get(0x850);
    gui_draw_framed_message(&box, 0x80F0F0F0, text, 1, 0, -1, 0, 0, 0, 0);
}
/* localdecomp:end func_L24_003C5138 */
