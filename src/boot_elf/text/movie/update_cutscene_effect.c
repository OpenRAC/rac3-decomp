#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/update_cutscene_effect.h"
#include "structs/boot_elf_records.h"
#include "structs/moby.h"
#include "structs/movie_types.h"
#include "structs/cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void update_cutscene_effect(void);
/* --- end of declarations from other files --- */

extern void spawn_particle(s32, struct ParticlePoolSlot *);

/* declarations of 3A83E8.c's earlier functions */
#define QZERO(p) __asm__ __volatile__("sq $0,0x0(%0)" : : "r"(p))
extern void *cutscene_effect_local_points_ptr;

/* localdecomp:start func_003A8440 */
#include "vu0.h"
__asm__(".extern D_001D7080, 4");
extern CutscenePlayback cutscene_playback;
extern vu0_v4 camera_eye_position[];
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);

/* Updates the cutscene's extra effect (slot 0, frames 150 to 1800): places its four points on
   the ship actor, each pulled 2% toward the camera, and attaches it to actor 3. After the last
   frame the effect is removed. */
void update_cutscene_effect(void) {
    struct Moby *ship;
    vu0_v4 to_camera;
    s32 first_frame = -1, last_frame = 9999, actor_index = 0;
    s32 i;
    s32 j;

    if (cutscene_playback.slot == 0) {
        first_frame = 150;
        last_frame = 1800;
        actor_index = 3;
    }
    if (cutscene_playback.frame > last_frame) {
        cutscene_playback.screen = 0;
    }
    if (cutscene_playback.frame >= first_frame && cutscene_playback.frame <= last_frame) {
        for (ship = 0, i = 0; i < cutscene_playback.actor_count; i++) {
            struct Moby *actor = cutscene_playback.actors[i];
            if (actor->oclass == 0xD54) {
                ship = actor;
                break;
            }
        }
        if (ship) {
            for (j = 0; j < 4; j++) {
                vec_rotate_by_matrix(cutscene_playback.screen->corners + j, (vu0_v4 *)cutscene_effect_local_points_ptr + j, ship->matrix);
                vec_add_ba(cutscene_playback.screen->corners + j, cutscene_playback.screen->corners + j, &ship->position);
                vec_sub_ab(&to_camera, camera_eye_position, cutscene_playback.screen->corners + j);
                vec_set_length(&to_camera, &to_camera, 0.02f);
                vec_add_ba(cutscene_playback.screen->corners + j, cutscene_playback.screen->corners + j, &to_camera);
            }
        }
        cutscene_playback.screen->mobys[0] = cutscene_playback.actors[actor_index];
    }
}
/* localdecomp:end func_003A8440 */

extern u8 *particle_pool_slots;
extern f32 particle_alpha_scale;
/* localdecomp:start func_003A8620 */
__asm__(".extern D_001D6EEC, 4");
__asm__(".extern D_001D6EF0, 4");
extern u8 particle_start_velocity[];
/* Initializes the 512-entry particle pool at pool: marks every entry free, clears the 16 bytes
   at `particle_start_velocity` (the velocity new flame particles start with) and sets the global particle alpha
   scale to 1. */
void init_particle_pool(ParticleOwnerEntry *pool) {
    s32 i;
    f32 one;
    particle_pool_slots = (u8 *)pool;
    for (i = 0x1FF; i >= 0; i--) {
        pool[i].unk_48 = 0;
    }
    do { one = 1.0f; } while (0);
    QZERO(particle_start_velocity);
    particle_alpha_scale = one;
}
/* localdecomp:end func_003A8620 */

/* localdecomp:start func_003A8668 */
/* Copies the particle template src into the first free entry of the pool and tags it with its
   owner. Does nothing if there is no pool or it is full. */
void spawn_particle(s32 owner, struct ParticlePoolSlot *particle_template) {
    struct SpawnParticle *particle;
    s32 i;
    if (particle_pool_slots == 0) return;
    particle = (struct SpawnParticle *)particle_pool_slots;
    i = 0;
    do {
        i++;
        if (particle->owner == 0) {
            particle->unk_38 = particle_template->unk_38;
            particle->unk_3C = particle_template->unk_3C;
            particle->unk_30 = particle_template->unk_30;
            particle->unk_44 = particle_template->unk_44;
            particle->unk_24 = particle_template->unk_24;
            particle->unk_20 = particle_template->unk_20;
            particle->unk_28 = particle_template->unk_28;
            particle->unk_34 = particle_template->unk_34;
            particle->unk_2C = particle_template->unk_2C;
            particle->unk_40 = particle_template->unk_40;
            particle->unk_4C = particle_template->unk_4C;
            particle->unk_00 = particle_template->unk_00;
            particle->unk_10 = particle_template->unk_10;
            particle->owner = owner;
            return;
        }
        particle++;
    } while (i < 0x200);
}
/* localdecomp:end func_003A8668 */
