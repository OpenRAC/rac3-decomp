#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L02_003BBA80 */
void moby_sounds_stop(s32, s32);
/*
 * In state 0, clears the word, sets mode flag bits 0x41, clears 0x1000 and stops the moby's
 * sounds.
 */
void music_zone_hide_moby(struct Moby *moby) {
    if ((moby->state) == 0) {
        moby->collision = 0;
        moby->mode_flags = (u16) (((moby->mode_flags) | 0x41) & 0xEFFF);
        moby_sounds_stop((s32) moby, 1);
    }
}
/* localdecomp:end func_L02_003BBA80 */

/* localdecomp:start func_L02_003BBAC0 */
typedef struct {
    /* 0x00 */ s32 cuboid_1a;
    /* 0x04 */ s32 cuboid_2;
    /* 0x08 */ s32 cuboid_3;
    /* 0x0C */ s32 cuboid_1b;
    /* 0x10 */ s32 track_1;
    /* 0x14 */ s32 track_2;
    /* 0x18 */ s32 track_3;
} MusicZoneVars;
extern u8 hero_position[];
s32 point_in_cuboid(void *, s32, s32);
void music_request_track(s32, s32);
void moby_set_state(void *, s32, s32);
/* Music switcher: an invisible moby that watches which cuboid the hero is in and requests that
   area's track. Its state (1 to 3) is the area whose music was last chosen. */
void music_zone_update(struct Moby *moby) {
    MusicZoneVars *pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (point_in_cuboid(hero_position, pvars->cuboid_2, 0)) {
            music_request_track(pvars->track_2, -1);
            moby_set_state(moby, 2, -1);
        } else if (point_in_cuboid(hero_position, pvars->cuboid_3, 0)) {
            music_request_track(pvars->track_3, -1);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 2:
        if (point_in_cuboid(hero_position, pvars->cuboid_1a, 0) || point_in_cuboid(hero_position, pvars->cuboid_1b, 0)) {
            music_request_track(pvars->track_1, -1);
            moby_set_state(moby, 1, -1);
        } else if (point_in_cuboid(hero_position, pvars->cuboid_3, 0)) {
            music_request_track(pvars->track_3, -1);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (point_in_cuboid(hero_position, pvars->cuboid_1a, 0) || point_in_cuboid(hero_position, pvars->cuboid_1b, 0)) {
            music_request_track(pvars->track_1, -1);
            moby_set_state(moby, 1, -1);
        }
        if (point_in_cuboid(hero_position, pvars->cuboid_2, 0)) {
            music_request_track(pvars->track_2, -1);
            moby_set_state(moby, 2, -1);
        }
        break;
    }
}
/* localdecomp:end func_L02_003BBAC0 */

/* localdecomp:start func_L02_003BBC98 */
extern s32 zero_vector[2];
extern f32 explosive_breakable_blast_size;
extern f32 explosive_breakable_debris_size;
__asm__(".extern D_L02_001DDFB0, 4");
__asm__(".extern D_L02_001DDFB4, 4");
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void crate_debris_spawn(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void vec_scale(void *, void *, f32);
extern void moby_particle_spray(void *, void *, void *, s32, s32, s32, f32, f32, f32, f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove(void *);

/* Update of an explosive breakable: once hit it plays its sound, throws debris and particles,
   spawns an explosion at its position, drops bolts and removes itself. */
void explosive_breakable_update(struct Moby *self) {
    vu0_v4 point, spread;
    f32 inverse_class_scale;

    if (damage_queue_get(self, -1, 0) == 0) return;
    moby_play_sound(0, 0, self);
    crate_debris_spawn(self, 0x1F, zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                      3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
    moby_spawn_at_moby(self, 0x1EA2, 0);
    inverse_class_scale = 1.0f / self->pclass->scale;
    *(vu0_q *)&point = 0;
    vec_scale(&point, &point, inverse_class_scale);
    *(vu0_q *)&spread = 0;
    spread.z = 0.14000002f;
    moby_particle_spray(self, &point, &spread, 0x14, 0, 0, 0.1f, 0.18f, explosive_breakable_debris_size * inverse_class_scale * self->scale, 20.0f, 1.0f);
    vec_scale(&point, &point, self->scale);
    vec_rotate_by_matrix(&point, &point, self->matrix);
    vec_add_ab(&point, &point, &self->position);
    explosion_spawn((u8 *)&point, 0, 0, 0, 0, 2, 5, 0, explosive_breakable_blast_size * inverse_class_scale * self->scale, 0.0f, 0.0f, 0.0f,
                      0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
    bolts_drop_level(self, 1, 0.0f);
    moby_remove(self);
}
/* localdecomp:end func_L02_003BBC98 */
