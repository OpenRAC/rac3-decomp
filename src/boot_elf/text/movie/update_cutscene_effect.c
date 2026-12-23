#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/update_cutscene_effect.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
typedef int u128_t __attribute__((mode(TI)));
extern void spawn_particle(s32, u8 *);
extern void update_cutscene_effect(void);
/* --- end of declarations from other files --- */

/* declarations of 3A83E8.c's earlier functions */
#define QZERO(p) __asm__ __volatile__("sq $0,0x0(%0)" : : "r"(p))
extern void *cutscene_effect_local_points_ptr;

/* localdecomp:start func_003A8440 */
#include "vu0.h"
__asm__(".extern D_001D7080, 4");
typedef struct { u8 pad[0xAA]; s16 hAA; } CutsceneActorMoby;
typedef struct { u8 pad[0x20]; vu0_v4 *p20; u8 pad2[0x1C]; CutsceneActorMoby *p40; } CutsceneShipEffectState;
typedef struct {
    u8 pad[0x30]; s32 f30; s32 f34; u8 pad38[0xC]; s16 count;
    u8 pad46[0xA]; CutsceneShipEffectState *state; u8 pad54[0x14C]; CutsceneActorMoby *objects[4];
} CutsceneShipEffectScene;
extern CutsceneShipEffectScene moby_display_holder_003A8440;
extern vu0_v4 camera_eye_position_003A8440[];
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);

/* Updates the cutscene's extra effect (slot 0, frames 150 to 1800): places its four points on
   the ship actor, each pulled 2% toward the camera, and attaches it to actor 3. After the last
   frame the effect is removed. */
void update_cutscene_effect(void) {
    CutsceneActorMoby *ship;
    vu0_v4 to_camera;
    s32 first_frame = -1, last_frame = 9999, actor_index = 0;
    s32 i;
    s32 j;

    if (moby_display_holder_003A8440.f30 == 0) {
        first_frame = 150;
        last_frame = 1800;
        actor_index = 3;
    }
    if (moby_display_holder_003A8440.f34 > last_frame) {
        moby_display_holder_003A8440.state = 0;
    }
    if (moby_display_holder_003A8440.f34 >= first_frame && moby_display_holder_003A8440.f34 <= last_frame) {
        for (ship = 0, i = 0; i < moby_display_holder_003A8440.count; i++) {
            CutsceneActorMoby *actor = moby_display_holder_003A8440.objects[i];
            if (actor->hAA == 0xD54) {
                ship = actor;
                break;
            }
        }
        if (ship) {
            for (j = 0; j < 4; j++) {
                vec_rotate_by_matrix(moby_display_holder_003A8440.state->p20 + j, (vu0_v4 *)cutscene_effect_local_points_ptr + j, (u8 *)ship + 0xC0);
                vec_add_ba(moby_display_holder_003A8440.state->p20 + j, moby_display_holder_003A8440.state->p20 + j, (u8 *)ship + 0x10);
                vec_sub_ab(&to_camera, camera_eye_position_003A8440, moby_display_holder_003A8440.state->p20 + j);
                vec_set_length(&to_camera, &to_camera, 0.02f);
                vec_add_ba(moby_display_holder_003A8440.state->p20 + j, moby_display_holder_003A8440.state->p20 + j, &to_camera);
            }
        }
        moby_display_holder_003A8440.state->p40 = moby_display_holder_003A8440.objects[actor_index];
    }
}
/* localdecomp:end func_003A8440 */

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A2C18;
typedef struct { u8 pad0[0x10]; V4_3A2C18 f10; u8 pad20[0x8A]; s16 hAA; } E_3A2C18;
typedef struct { u8 pad[0x20]; V4_3A2C18 *f20; u8 pad2[0x1C]; s32 f40; } S3_3A2C18;
typedef struct {
    u8 pad[0x30]; s32 f30; s32 f34; u8 pad38[0xC]; s16 h44; u8 pad46[0xA];
    S3_3A2C18 *f50; u8 pad54[0x14C]; E_3A2C18 *tbl[4];
} B_3A2C18;
extern B_3A2C18 moby_display_holder_003A82F8;
extern V4_3A2C18 camera_eye_position_003A82F8[];
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
typedef struct { u8 pad[0x48]; s32 f48; s32 f4C; } ParticleOwnerEntry;
extern u8 *particle_pool_slots;
extern f32 particle_alpha_scale;
extern s32 particle_start_velocity[2];
/* localdecomp:start func_003A8620 */
__asm__(".extern D_001D6EEC, 4");
__asm__(".extern D_001D6EF0, 4");
extern u8 particle_start_velocity_short[];
/* Initializes the 512-entry particle pool at pool: marks every entry free, clears the 16 bytes
   at `particle_start_velocity_short` (the velocity new flame particles start with) and sets the global particle alpha
   scale to 1. */
void init_particle_pool(ParticleOwnerEntry *pool) {
    s32 i;
    f32 one;
    particle_pool_slots = (u8 *)pool;
    for (i = 0x1FF; i >= 0; i--) {
        pool[i].f48 = 0;
    }
    do { one = 1.0f; } while (0);
    QZERO(particle_start_velocity_short);
    particle_alpha_scale = one;
}
/* localdecomp:end func_003A8620 */

/* localdecomp:start func_003A8668 */
extern u8 *particle_pool_slots;
/* Copies the particle template src into the first free entry of the pool and tags it with its
   owner. Does nothing if there is no pool or it is full. */
void spawn_particle(s32 owner, u8 *particle_template) {
    u8 *particle;
    s32 i;
    if (particle_pool_slots == 0) return;
    particle = particle_pool_slots;
    i = 0;
    do {
        i++;
        if (*(s32 *)(particle + 0x48) == 0) {
            *(s32 *)(particle + 0x38) = *(s32 *)(particle_template + 0x38);
            *(s32 *)(particle + 0x3C) = *(s32 *)(particle_template + 0x3C);
            *(s32 *)(particle + 0x30) = *(s32 *)(particle_template + 0x30);
            *(s32 *)(particle + 0x44) = *(s32 *)(particle_template + 0x44);
            *(f32 *)(particle + 0x24) = *(f32 *)(particle_template + 0x24);
            *(f32 *)(particle + 0x20) = *(f32 *)(particle_template + 0x20);
            *(f32 *)(particle + 0x28) = *(f32 *)(particle_template + 0x28);
            *(s32 *)(particle + 0x34) = *(s32 *)(particle_template + 0x34);
            *(s32 *)(particle + 0x2C) = *(s32 *)(particle_template + 0x2C);
            *(s32 *)(particle + 0x40) = *(s32 *)(particle_template + 0x40);
            *(s32 *)(particle + 0x4C) = *(s32 *)(particle_template + 0x4C);
            *(u128_t *)(particle + 0) = *(u128_t *)(particle_template + 0);
            *(u128_t *)(particle + 0x10) = *(u128_t *)(particle_template + 0x10);
            *(s32 *)(particle + 0x48) = owner;
            return;
        }
        particle += 0x50;
    } while (i < 0x200);
}
/* localdecomp:end func_003A8668 */
