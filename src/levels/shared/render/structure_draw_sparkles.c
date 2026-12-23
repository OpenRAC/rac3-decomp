#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_00424920 */
#include "vu0.h"
extern s32 moby_has_attachment(u8 *);
extern s32 moby_is_class_1f1e(u8 *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 colour_lerp(f32, s32, s32);
extern u8 *particle_spawn_still_mp(void *, s32, u8, s32, s32, s32, s32, u8 *, f32);
typedef struct { s32 a, b; } StructureSparkleColours;
extern StructureSparkleColours structure_sparkle_colours[];
extern s32 frame_counter;
extern f32 structure_sparkle_size;
extern f32 structure_sparkle_size_step;
extern s32 D_L40_00247748;
extern s32 D_L40_0024774C;
__asm__(".extern D_L40_00247740, 4");
__asm__(".extern D_L40_00247744, 4");
__asm__(".extern D_L40_00247748, 4");
__asm__(".extern D_L40_0024774C, 4");

/* structure_draw_sparkles: draw callback for the four rotating sparkles around a structure (a family of classes such as 0x1F1E, or one with an attachment, picks the colour row in `structure_sparkle_colours` from pVar +0x7C or +0x80):
 * like ammo_pickup_draw_sparkles, but the centre is the attached glow's position (pVar +0x78) or 0.75 along the moby's up axis.
 * @param moby the structure */
void structure_draw_sparkles(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 centre;
    vu0_v4 offset;
    s32 i;
    s32 x;
    s32 a;
    f32 d;
    StructureSparkleColours *colour_row;

    if (moby_has_attachment(moby)) {
        colour_row = &structure_sparkle_colours[*(s32 *)(vars + 0x7C)];
    } else {
        if (!moby_is_class_1f1e(moby)) {
            return;
        }
        colour_row = &structure_sparkle_colours[*(s32 *)(vars + 0x80)];
    }
    if (*(void **)(vars + 0x78) != 0) {
        vec_scale(&centre, *(void **)(vars + 0x78), 0.0009765625f);
    } else {
        offset = *(vu0_v4 *)(moby + 0xE0);
        vec_set_length(&offset, &offset, 0.75f);
        vec_add_ba(&centre, moby + 0x10, &offset);
    }
    for (i = 0; i < 4; i++) {
        s32 col;
        x = (frame_counter + i * 0x14) & 0xFF;
        d = 0.5f - (f32)(0xD4 - (x * 5 + 2) / 6) / 212.0f;
        d = fabs_asm(d);
        col = colour_lerp(d, colour_row->a, colour_row->b);
        a = (u8)frame_counter;
        if (i & 2) {
            a = a << 1;
        }
        if (i & 1) {
            a = 0xFF - a;
        }
        particle_spawn_still_mp(&centre, col, a, D_L40_0024774C, D_L40_00247748, 2, 0, 0,
                          (structure_sparkle_size + (f32)i * structure_sparkle_size_step) * (*(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24)));
    }
}
/* localdecomp:end func_L40_00424920 */
