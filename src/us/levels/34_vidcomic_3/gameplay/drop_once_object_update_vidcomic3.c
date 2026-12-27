#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_34.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_3.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `drop_once_object_update_vidcomic_3` in
 * src/levels/34_vidcomic_3/gameplay/drop_once_object_update_vidcomic_3.c, with 60 Hz movement and
 * effect timing.
 */
/* localdecomp:start func_L34_003B9968 */


extern struct Hero hero_us;
extern s16 D_001A4DC0[];
extern DropOnceObjectUpdateVidcomicView D_L34_001E24C0;
extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern f32 fabsf(f32);

/*
 * Drops the object to its floor height once the hero stands in its area. The landing plays a sound
 * and shakes the camera.
 */
void drop_once_object_update_vidcomic3_us(struct Moby *a0) {
    struct DropOnceObjectVars *v = a0->pvar;

    switch (a0->state) {
    case 0:
        if (point_in_cuboid_us(&hero_us.pos, v->cuboid, 0) && hero_us.ground_frames != 0
            && fabsf(a0->position.x - hero_us.pos.x) > 2.5f) {
            moby_set_state(a0, 1, -1);
        }
        break;
    case 1:
        D_001A4DC0[0] = 2;
        v->fall_speed += 0.011111111f;
        a0->position.z -= v->fall_speed;
        if (a0->position.z < v->floor_z) {
            moby_play_sound_us(0, 0, a0);
            D_L34_001E24C0.unk_40 = 0.07f;
            D_L34_001E24C0.unk_48 = 37;
            D_L34_001E24C0.unk_2C = 0;
            a0->position.z = v->floor_z;
            moby_set_state(a0, 2, -1);
        }
        break;
    case 2:
        break;
    }
}
/* localdecomp:end func_L34_003B9968 */
