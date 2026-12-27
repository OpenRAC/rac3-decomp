#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_33.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_exit_wait_hero.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* declared by functions of L33_003BD2E8.c, which this file was cut from */
extern void vidcomic_exit_child_fade(struct Moby *);
extern void vidcomic_exit_wait_hero(struct Moby *);
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 moby_state_entered(void);
extern s32 timer_tick(u8 *);

/* localdecomp:start func_L33_003BD978 */
__asm__(".extern D_L33_001DF16C, 4");
__asm__(".extern D_L33_001DF170, 4");
__asm__(".extern D_L33_001DF15C, 4");
extern f32 vidcomic_exit_start_scale;
extern f32 vidcomic_exit_child_end_scale;
extern f32 vidcomic_exit_child_rise;
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern f32 lerp(f32, f32, f32);
extern void moby_remove(void *);

/* State 4, the child moby: fades out and changes scale over its life while moving along y, then
   removes itself. */
void vidcomic_exit_child_fade(struct Moby *moby) {
    struct Moby *self = (struct Moby *)moby;
    struct VidcomicExitChildVars *pvars = self->pvar;
    f32 one, phase;
    if (((s32 (*)(u8 *))moby_state_entered)(moby)) {
        *(s32 *)&self->anim_speed = 0;
        self->mode_flags |= 8;
    }
    one = 1.0f;
    phase = cycle_phase_curve(1, 0, 0, (f32)pvars->unk_14, (f32)pvars->duration, one);
    self->opacity = (s32)((one - phase) * 128.0f);
    self->scale = lerp(vidcomic_exit_start_scale, vidcomic_exit_child_end_scale, phase) * ((struct MobyClass *)self->pclass)->scale;
    self->position.y += vidcomic_exit_child_rise;
    if (timer_tick(&pvars->unk_14)) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L33_003BD978 */

/* localdecomp:start func_L33_003BDA58 */
__asm__(".extern D_L33_001DF180, 4");
__asm__(".extern D_L33_001DF164_3BDA58, 4");
__asm__(".extern D_L33_001DF168, 4");
__asm__(".extern D_L33_001DF158, 4");
extern s32 frame_counter;
extern s32 vidcomic_exit_child_period;
extern s32 vidcomic_exit_colour;
extern f32 vidcomic_exit_light_size;
extern f32 vidcomic_exit_touch_range;
extern struct Hero hero;
extern u8 *vidcomic_exit_child_spawn(u8 *);
extern void vidcomic_light_update(void *, void *, s32, f32, f32);
extern f32 moby_target_size(void *);
extern f32 vec_distance(void *, void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 hero_change_state_vidcomic(s32, s32);

/* State 5: spawns a child every few ticks and updates the particle emitter. When the hero comes
   close (or enters the cuboid in pvars word 0), changes the hero's state and goes to state 2. */
void vidcomic_exit_wait_hero(struct Moby *moby) {
    struct VidcomicExitWaitVars *pvars;
    vu0_v4 hero_center;
    vu0_v4 *hero_pos;
    struct Hero *ratchet;
    s32 phase;
    phase = frame_counter % vidcomic_exit_child_period;
    pvars = moby->pvar;
    *(s32 *)&moby->anim_speed = 0;
    if (phase == 0) {
        ((void (*)(void))vidcomic_exit_child_spawn)();
    }
    vidcomic_light_update(&moby->position, &pvars->light_handle, vidcomic_exit_colour, vidcomic_exit_light_size, 0.0f);
    hero_pos = &hero.pos;
    ratchet = &hero;
    hero_center = *hero_pos;
    hero_center.z += moby_target_size(ratchet->body_moby);
    if ((vec_distance(&hero_center, &moby->position) < vidcomic_exit_touch_range && ratchet->ground_frames != 0)
        || (pvars->cuboid_index != -1 && point_in_cuboid(hero_pos, pvars->cuboid_index, 0))) {
        hero_change_state_vidcomic(0x74, 1);
        {
            struct Hero *g = &hero;
            g->invulnerable_frames = 0;
            g->body_moby->mode_flags |= 8;
        }
        moby_set_state(moby, 2, -1);
    }
}
/* localdecomp:end func_L33_003BDA58 */
