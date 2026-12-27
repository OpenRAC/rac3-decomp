#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L01_002FB230 */
extern u8 ball_touched_mobys_us[];
extern f32 lerp_us(f32, f32, f32);
extern s32 ball_damage_us(void *, s32, void *, s32, f32);
extern void blast_damage_apply(void *, void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void moby_remove_us(void *);

/* Steps a short-lived blast effect: sets flags, damages with ball_damage at a radius lerped from
 * 0.5 to 5.5 over 16 frames, applies blast_damage_apply, and removes the moby with moby_remove
 * after the 16th frame. */
void bomb_blast_update_us(struct Moby *obj) {
    vu0_v4 pos;
    f32 r;
    s32 v;

    obj->mode_flags |= 0x41;
    r = lerp_us(0.5f, 5.5f, (f32)obj->class_byte / 15.0f);
    v = ball_damage_us(&obj->position, 0x10, obj, 0, r);
    pos = obj->position;
    blast_damage_apply(obj, &pos, ball_touched_mobys_us, v, 0, 0x01030001, 2, 1, -1, 1.0f, 1.0f, 1.0f);
    obj->class_byte++;
    if (obj->class_byte >= 0x10) {
        moby_remove_us(obj);
    }
}
/* localdecomp:end func_L01_002FB230 */
