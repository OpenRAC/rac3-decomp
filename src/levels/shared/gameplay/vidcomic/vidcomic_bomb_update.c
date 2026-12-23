#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_0034EB98 */
typedef struct { u8 pad[0x18]; s32 x18; } VidcomicBombVars;
typedef struct { u8 pad[0x10]; u8 x10[0x10]; u8 x20; u8 pad21[0x68 - 0x21]; VidcomicBombVars *x68; } VidcomicBomb;
__asm__(".extern D_L30_001DD61C, 4");
__asm__(".extern D_L30_001DD634, 4");
__asm__(".extern D_L30_001DD638, 4");
__asm__(".extern D_L30_001DD64C, 4");
__asm__(".extern D_L30_001DD650, 4");
__asm__(".extern D_L30_001DD670, 4");
__asm__(".extern D_L30_001DD674, 4");
__asm__(".extern D_L30_001DD680, 4");
__asm__(".extern D_L30_001DD684, 4");
__asm__(".extern D_L30_001DD694, 4");
__asm__(".extern D_L30_001DD698, 4");
__asm__(".extern D_L30_001DD6A4, 4");
__asm__(".extern D_L30_001DD6A8, 4");
__asm__(".extern D_L30_001DD6CC, 4");
__asm__(".extern D_L30_001DD6D0, 4");
__asm__(".extern D_L30_001DD6DC, 4");
__asm__(".extern D_L30_001DD6E0, 4");
__asm__(".extern D_L30_001DD708, 4");
__asm__(".extern D_L30_001DD70C, 4");
__asm__(".extern D_L30_001DD718, 4");
__asm__(".extern D_L30_001DD71C, 4");
__asm__(".extern D_L30_001DD600, 4");
__asm__(".extern D_L30_001DD60C, 4");
__asm__(".extern D_L30_001DD5F0, 4");
__asm__(".extern D_L30_001DD5F4, 4");
__asm__(".extern D_L30_001DD5EC, 4");
extern s32 vidcomic_bomb_emitters_ready;
extern s32 vidcomic_bomb_ember_max_life;
extern s32 vidcomic_bomb_ember_min_life;
extern f32 vidcomic_bomb_ember_rate;
extern s32 vidcomic_bomb_ember_texture;
extern s32 vidcomic_bomb_arc_max_life;
extern s32 vidcomic_bomb_arc_min_life;
extern f32 vidcomic_bomb_arc_rate;
extern s32 vidcomic_bomb_arc_texture;
extern s32 vidcomic_bomb_spoke_max_life;
extern s32 vidcomic_bomb_spoke_min_life;
extern f32 vidcomic_bomb_spoke_rate;
extern s32 vidcomic_bomb_spoke_texture;
extern s32 vidcomic_bomb_streak_max_life;
extern s32 vidcomic_bomb_streak_min_life;
extern f32 vidcomic_bomb_streak_rate;
extern s32 vidcomic_bomb_streak_texture;
extern s32 vidcomic_bomb_glow_max_life;
extern s32 vidcomic_bomb_glow_min_life;
extern f32 vidcomic_bomb_glow_rate;
extern s32 vidcomic_bomb_glow_texture;
extern s32 D_L30_001DD600;
extern s32 D_L30_001DD60C;
extern s32 vidcomic_bomb_blast_grow_frames;
extern f32 vidcomic_bomb_blast_radius;
extern s32 vidcomic_bomb_blast_damage;
extern s32 vidcomic_bomb_noted_targets[4] __attribute__((section(".sdata")));
extern s32 vidcomic_bomb_noted_target_frames[4] __attribute__((section(".sdata")));
extern u8 vidcomic_bomb_ember_emitter;
extern u8 vidcomic_bomb_arc_emitter;
extern u8 vidcomic_bomb_spoke_emitter;
extern u8 vidcomic_bomb_streak_emitter;
extern u8 vidcomic_bomb_glow_emitter;
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern void vidcomic_bomb_ember_update(u8 *, u8 *);
extern void vidcomic_bomb_arc_update(u8 *, u8 *);
extern void vidcomic_bomb_spoke_update(u8 *, u8 *);
extern void vidcomic_bomb_streak_update(u8 *, u8 *);
extern void vidcomic_attached_glow_update(u8 *, u8 *);
extern void vidcomic_bomb_move(VidcomicBomb *);
extern s32 timer_tick(void *);
extern void moby_set_state(void *, s32, s32);
extern void particle_l03_emitter_update(void *, void *);
extern void particle_emitter_update(void *, void *);
extern s32 moby_state_entered(void *);
extern void vidcomic_explosion_spawn(void *, s32, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_remove(u8 *p);
extern void vidcomic_ball_damage(u8 *, void *, s32, s32, s32, s32, f32, f32);

/* Update of the vid-comic bomb. It sets up five particle emitters once. In flight it moves,
   emits particles and counts down its fuse; when it explodes it plays a sound and deals damage
   whose radius grows over the first frames, then removes itself. */
void vidcomic_bomb_update(VidcomicBomb *moby) {
    VidcomicBombVars *pvars = moby->x68;
    s32 i;
    s32 elapsed;

    if (vidcomic_bomb_emitters_ready == 0) {
        vidcomic_bomb_emitters_ready = 1;
        particle_emitter_init(&vidcomic_bomb_ember_emitter, vidcomic_bomb_ember_max_life, vidcomic_bomb_ember_min_life, vidcomic_bomb_ember_rate, vidcomic_bomb_ember_texture, (void *)vidcomic_bomb_ember_update);
        particle_emitter_init(&vidcomic_bomb_arc_emitter, vidcomic_bomb_arc_max_life, vidcomic_bomb_arc_min_life, vidcomic_bomb_arc_rate, vidcomic_bomb_arc_texture, (void *)vidcomic_bomb_arc_update);
        particle_emitter_init(&vidcomic_bomb_spoke_emitter, vidcomic_bomb_spoke_max_life, vidcomic_bomb_spoke_min_life, vidcomic_bomb_spoke_rate, vidcomic_bomb_spoke_texture, (void *)vidcomic_bomb_spoke_update);
        particle_emitter_init(&vidcomic_bomb_streak_emitter, vidcomic_bomb_streak_max_life, vidcomic_bomb_streak_min_life, vidcomic_bomb_streak_rate, vidcomic_bomb_streak_texture, (void *)vidcomic_bomb_streak_update);
        particle_emitter_init(&vidcomic_bomb_glow_emitter, vidcomic_bomb_glow_max_life, vidcomic_bomb_glow_min_life, vidcomic_bomb_glow_rate, vidcomic_bomb_glow_texture, (void *)vidcomic_attached_glow_update);
        for (i = 0; i < 4; i++) {
            vidcomic_bomb_noted_targets[i] = 0;
            vidcomic_bomb_noted_target_frames[i] = 0;
        }
    }
    switch (moby->x20) {
    case 0:
        vidcomic_bomb_move(moby);
        if (timer_tick(&pvars->x18) != 0) {
            moby_set_state(moby, 1, -1);
        }
        particle_l03_emitter_update(&vidcomic_bomb_arc_emitter, moby);
        particle_emitter_update(&vidcomic_bomb_glow_emitter, moby);
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            vidcomic_explosion_spawn(moby->x10, vidcomic_bomb_spoke_texture, 5.0f);
            elapsed = D_L30_001DD600 + D_L30_001DD60C;
            pvars->x18 = elapsed;
            moby_play_sound(1, 0, moby);
        }
        if (timer_tick(&pvars->x18) != 0) {
            moby_remove((u8 *)moby);
        } else {
            elapsed = D_L30_001DD600 + D_L30_001DD60C - pvars->x18;
            if (elapsed < vidcomic_bomb_blast_grow_frames) {
                vidcomic_ball_damage((u8 *)moby, pvars, 0, -1, 0, 0, (f32)vidcomic_bomb_blast_damage, (f32)elapsed / (f32)vidcomic_bomb_blast_grow_frames * vidcomic_bomb_blast_radius);
            }
        }
        break;
    }
}
/* localdecomp:end func_L30_0034EB98 */
