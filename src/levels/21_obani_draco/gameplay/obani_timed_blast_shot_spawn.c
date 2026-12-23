#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "vu0.h"

/* localdecomp:start func_L21_003B2A40 */
extern u8 *moby_spawn(s32, s32);
void vec_set_length(void *, void *, f32);

/* Spawns a class 0x1C79 moby 0.25 units from the given moby along its matrix row at +0xE0, with
   its rotation and forward axis; stores twice arg1 in pvars +0x14. Returns it, or 0. */
void *obani_timed_blast_shot_spawn(void *owner, s32 arg1) {
    u8 *moby;
    u8 *pvars;
    vu0_v4 offset;

    moby = moby_spawn(0x1C79, 0x80);
    if (moby != 0) {
        *(void **)(moby + 0xB8) = owner;
        *(u8 *)(moby + 0x30) = 0xFF;
        *(vu0_q *)(moby + 0x10) = *(vu0_q *)((u8 *)owner + 0x10);
        pvars = *(u8 **)(moby + 0x68);
        *(vu0_q *)(moby + 0xF0) = *(vu0_q *)((u8 *)owner + 0xF0);
        vec_set_length(&offset, (u8 *)owner + 0xE0, 0.25f);
        vec_add_ab(moby + 0x10, &offset, moby + 0x10);
        *(vu0_q *)pvars = *(vu0_q *)((u8 *)owner + 0xC0);
        *(s32 *)(pvars + 0x14) = (s32) ((f32) arg1 + (f32) arg1);
    }
    return moby;
}
/* localdecomp:end func_L21_003B2A40 */
