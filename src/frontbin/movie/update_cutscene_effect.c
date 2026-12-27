#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/movie/update_cutscene_effect.h"
#include "structs/frontbin_records.h"
#include "structs/boot_elf_records.h"
#include "structs/moby.h"
#include "structs/movie_types.h"
#include "structs/cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void update_cutscene_effect(void);
/* --- end of declarations from other files --- */


extern void spawn_particle(s32, struct ParticlePoolSlot4 *);

/* declarations of 3A7FE8.c's earlier functions */
#define QZERO(p) __asm__ __volatile__("sq $0,0x0(%0)" : : "r"(p))
extern void *front_cutscene_effect_local_points_ptr;

/* localdecomp:start func_003A8040 */
#include "vu0.h"

extern CutscenePlayback cutscene_playback;
extern vu0_v4 front_published_camera;
__asm__(".extern D_001D7080, 4");
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);

/* Updates the cutscene's extra effect (slot 0, frames 150 to 1800): places its four points on
   the ship actor, each moved 0.02 units toward the camera, and attaches it to actor 3. After the
   last frame the effect is removed. */
void update_cutscene_effect(void) {
    s32 first_frame = -1;
    s32 last_frame = 9999;
    s32 actor_index = 0;
    CutsceneEffectActor *ship;
    CutsceneEffectActor *actor;
    s32 i;
    s32 j;
    vu0_v4 to_camera;

    if (cutscene_playback.slot == 0) {
        first_frame = 150;
        last_frame = 1800;
        actor_index = 3;
    }
    if (cutscene_playback.frame > last_frame) {
        cutscene_playback.screen = 0;
    }
    if (cutscene_playback.frame < first_frame || cutscene_playback.frame > last_frame) {
        return;
    }
    ship = 0;
    for (i = 0; i < cutscene_playback.actor_count; i++) {
        actor = cutscene_playback.actors[i];
        if (actor->oclass == 0xD54) {
            ship = actor;
            break;
        }
    }
    if (ship != 0) {
        for (j = 0; j < 4; j++) {
            vec_rotate_by_matrix(&cutscene_playback.screen->corners[j], &((vu0_v4 *)front_cutscene_effect_local_points_ptr)[j], ship->unk_C0);
            vec_add_ba(&cutscene_playback.screen->corners[j], &cutscene_playback.screen->corners[j], &ship->unk_10);
            vec_sub_ab(&to_camera, &front_published_camera, &cutscene_playback.screen->corners[j]);
            vec_set_length(&to_camera, &to_camera, 0.02f);
            vec_add_ba(&cutscene_playback.screen->corners[j], &cutscene_playback.screen->corners[j], &to_camera);
        }
    }
    cutscene_playback.screen->mobys[0] = cutscene_playback.actors[actor_index];
}
/* localdecomp:end func_003A8040 */

extern u8 *particle_pool_slots;
extern f32 screen_particle_alpha_scale;
/* localdecomp:start func_003A8220 */
__asm__(".extern D_001D6EEC, 4");
__asm__(".extern D_001D6EF0, 4");
/* Retail forms the address of this 8-byte global with lui/addiu, not $gp: an unsized
   array is never small data. The shared declaration in this file is the sized
   `extern s32 `front_particle_start_velocity`[2];`, so this block uses a per-function alias for it. */
extern s32 front_particle_start_velocity[];
/* Initializes the 512-entry particle pool at pool: marks every entry free, clears the 16 bytes
   at `front_particle_start_velocity` (the velocity new flame particles start with) and sets the global particle alpha
   scale to 1. */
void init_particle_pool(ParticleOwnerEntry *pool) {
    s32 i;
    f32 one;
    particle_pool_slots = (u8 *)pool;
    for (i = 0x1FF; i >= 0; i--) {
        pool[i].unk_48 = 0;
    }
    do { one = 1.0f; } while (0);
    QZERO(front_particle_start_velocity);
    screen_particle_alpha_scale = one;
}
/* localdecomp:end func_003A8220 */

/* localdecomp:start func_003A8268 */
/* Copies the particle template src into the first free entry of the pool and tags it with its
   owner. Does nothing if there is no pool or it is full. */
void spawn_particle(s32 owner, struct ParticlePoolSlot4 *particle_template) {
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
/* localdecomp:end func_003A8268 */
