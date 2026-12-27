#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "pvars/florana.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `florana_swaying_platform_update` in
 * src/levels/02_florana/gameplay/florana_vent_update.c. Constants changed from PAL to NTSC-U: 0.12
 * -> 0.1.
 */
#include "vu0.h"

/* localdecomp:start func_L02_0039DBE0 */
extern u8 hero_position_us[];
extern u8 flying_enemy_death_chunk_particle_position_jitter;
extern u8 flying_enemy_death_chunk_rise_speed_min;
extern u8 flying_enemy_death_chunk_end_size;
__asm__(".extern D_L02_001DDCB0, 4");
__asm__(".extern D_L02_001DDCC0, 4");
__asm__(".extern D_L02_001DDCD0, 4");
extern void front_moby_wobble_init_us(void *, void *, s32, s32, void *, s32, s32, s32, void *, void *, s32);
extern void moby_sway_update_us(void *, void *, s32);
extern void moby_record_motion_us(void *, void *, void *, void *);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern f32 approach_float_us(f32 *, f32, f32);

/*
 * Updates a moby with a record: runs setup in state 0 and a follow-up in state 2, applies the
 * position/rotation change, and in state 1 uses approach to ease its z toward a stored target
 * until reached, then sets state 2.
 */
void florana_swaying_platform_update_us(struct Moby *self) {
    struct FloranaSwayingPlatformVars *d = self->pvar;
    vu0_v4 pos, rot, dp;

    if (d == 0) return;
    pos = self->position;
    rot = self->rotation;
    if (self->state == 0) {
        front_moby_wobble_init_us(self, d->wobble, 0, 0, &flying_enemy_death_chunk_particle_position_jitter, 0, 0, 0, &flying_enemy_death_chunk_end_size, &flying_enemy_death_chunk_rise_speed_min, 0);
    } else if (self->state == 2) {
        moby_sway_update_us(self, d->wobble, 0);
    }
    vec_sub_ab(&dp, &pos, &self->position);
    moby_record_motion_us(d->unk_30, &dp, &rot, &self->rotation);
    if (self->state == 0) {
        if (d->unk_130 != 0) {
            d->position_z = self->position.z;
            self->state = 1;
            self->position.z = self->position.z - 7.0f;
        } else {
            self->state = 2;
        }
    }
    if (self->state == 1) {
        if (point_in_cuboid_us(hero_position_us, d->cuboid_index, 0) != 0) {
            approach_float_us(&self->position.z, d->position_z, 0.100000009f);
            if (self->position.z == d->position_z) self->state = 2;
        }
    }
}
/* localdecomp:end func_L02_0039DBE0 */
