#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"
#include "vu0.h"

/*
 * NTSC-U version of `phoenix_follower_path_start` in
 * src/levels/03_starship_phoenix/gameplay/phoenix_follower_update.c. Constants changed from PAL to
 * NTSC-U: 0.00251327 -> 0.00174533; 0.06 -> 0.05; 0.125664 -> 0.10472.
 */
extern void moby_anim_blend_us();
extern void moby_set_state();
extern void phoenix_follower_path_start_us(struct Moby *, struct PhoenixFollowerVars *);
extern void phoenix_follower_path_start_us();
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);

/* localdecomp:start func_L03_0039BE18 */
extern u8 *map_path_table_phoenix_us[];
extern s32 D_00142C14[];
extern s32 D_001DE3D0_sda;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} MapPathTablePhoenixData;

__asm__(".extern D_001DE3D0_sda, 4");

/* Initialises a moby: copies its position from a table entry, sets move parameters (+0x4C..+0x58)
 * and flags, plays animation 1 and calls moby_set_state 6, or position/animation 7 and state 12
 * when a global flag 0x200000 is set. */
void phoenix_follower_path_start_us(struct Moby *a0, struct PhoenixFollowerVars *a1) {
    *(vu0_q *)&a0->position = ((MapPathTablePhoenixData *)map_path_table_phoenix_us[a1->map_path_index])->unk_10;
    if (a0->cur_seq != 1) moby_anim_blend_us(a0, 1, 0, 0);
    a1->max_speed = 0.0500000045f;
    a1->max_turn_speed = DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME;
    a1->accel = DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME;
    a1->brake = DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME;
    a1->unk_344 = 0xFF;
    a1->unk_338 = 1;
    a1->unk_33A = 1;
    moby_set_state(a0, 6, -1);
    a0->update_dist = 0x40;
    if (D_00142C14[0] & 0x200000) {
        *(vu0_q *)&a0->position = *(vu0_q *)&D_001DE3D0_sda;
        a0->rotation.z = 1.5707964f;
        if (a0->cur_seq != 7) moby_anim_blend_us(a0, 7, 0, 0);
        moby_set_state(a0, 12, -1);
    }
}
/* localdecomp:end func_L03_0039BE18 */
