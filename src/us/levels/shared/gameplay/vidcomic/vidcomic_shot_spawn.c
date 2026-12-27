#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"

/* NTSC-U version of `vidcomic_shot_spawn`. Constants changed from PAL to NTSC-U: 200 -> 240. */

/* localdecomp:start func_L30_0034B420 */
extern struct Moby *moby_spawn_us(s32, s32);
extern float vec3_scale_in_place_us(float, float);
extern float vec_length_xy_us(char *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ long light;
} VidcomicShotSpawnObject;


/* Spawns a projectile moby (class 0x1614) at a2 with direction a1 and a 240-frame life, remembers
 * the owner object and stores a3, a4 and f12; sets its yaw and pitch from the direction, and
 * returns it. */
struct Moby *vidcomic_shot_spawn_us(VidcomicShotSpawnObject *object, struct VidcomicShotSpawnRecord *a1, char *a2, s32 a3, s32 a4, float f12) {
    struct Moby *s1 = moby_spawn_us(0x1614, 0x80);
    struct VidcomicShot2Vars *s0;
    float d;

    if (s1 != 0) {
        s1->update_dist = 0xFF;
        s1->draw_dist = 0xFF;
        s1->in_view = 1;
        s1->state = 0;
        s0 = s1->pvar;
        s1->light = object->light;
        *(vu0_q *)&s1->position = *(vu0_q *)a2;
        *(vu0_q *)&s0->unk_00 = *(vu0_q *)a1;
        s0->unk_10 = 240;
        s0->unk_1C = -1;
        s0->shooter = object;
        s0->damage = f12;
        s0->color_a = a3;
        s0->color_b = a4;
        s0->unk_28 = -1;
        s0->unk_2C = 0;
        s1->rotation.z = vec3_scale_in_place_us(*(float *)a1, a1->unk_04);
        d = vec_length_xy_us(a1);
        s1->rotation.y = -vec3_scale_in_place_us(d, a1->unk_08);
    }
    return s1;
}
/* localdecomp:end func_L30_0034B420 */
