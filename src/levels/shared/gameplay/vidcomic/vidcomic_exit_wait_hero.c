#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_33.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_exit_wait_hero.h"

/* declared by functions of L33_003BD2E8.c, which this file was cut from */
extern void vidcomic_exit_child_fade(u8 *);
extern void vidcomic_exit_wait_hero(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 moby_state_entered(void);
extern s32 timer_tick(u8 *);

/* localdecomp:start func_L33_003BD978 */
__asm__(".extern D_L33_001DF16C, 4");
__asm__(".extern D_L33_001DF170, 4");
__asm__(".extern D_L33_001DF15C, 4");
typedef struct {
    u8 p0[0x10];
    f32 x, y, z;
    u8 p1c[0x23 - 0x1C];
    u8 alpha;
    u8 *cls;
    u8 p28[4];
    f32 scale;
    u8 p30[4];
    u16 flags;
    u8 p36[0x48 - 0x36];
    s32 f48;
    u8 p4c[0x68 - 0x4C];
    s32 *v;
} VidcomicExitChildMoby;
extern f32 vidcomic_exit_start_scale;
extern f32 vidcomic_exit_child_end_scale;
extern f32 vidcomic_exit_child_rise;
extern s32 moby_state_entered(void);
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern f32 lerp(f32, f32, f32);
extern s32 timer_tick(u8 *);
extern void moby_remove(void *);

/* State 4, the child moby: fades out and changes scale over its life while moving along y, then
   removes itself. */
void vidcomic_exit_child_fade(u8 *moby) {
    VidcomicExitChildMoby *self = (VidcomicExitChildMoby *)moby;
    s32 *pvars = self->v;
    f32 one, phase;
    if (((s32 (*)(u8 *))moby_state_entered)(moby)) {
        self->f48 = 0;
        self->flags |= 8;
    }
    one = 1.0f;
    phase = cycle_phase_curve(1, 0, 0, (f32)pvars[5], (f32)pvars[4], one);
    self->alpha = (s32)((one - phase) * 128.0f);
    self->scale = lerp(vidcomic_exit_start_scale, vidcomic_exit_child_end_scale, phase) * *(f32 *)(self->cls + 0x24);
    self->y += vidcomic_exit_child_rise;
    if (timer_tick((u8 *)(pvars + 5))) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L33_003BD978 */

/* localdecomp:start func_L33_003BDA58 */
__asm__(".extern D_L33_001DF180, 4");
__asm__(".extern D_L33_001DF164_3BDA58, 4");
__asm__(".extern D_L33_001DF168, 4");
__asm__(".extern D_L33_001DF158, 4");
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003BDA58;
extern s32 frame_counter;
extern s32 vidcomic_exit_child_period;
extern s32 vidcomic_exit_colour;
extern f32 vidcomic_exit_light_size;
extern f32 vidcomic_exit_touch_range;
extern u8 hero[];
extern u8 *vidcomic_exit_child_spawn(u8 *);
extern void vidcomic_light_update(void *, void *, s32, f32, f32);
extern f32 moby_target_size(void *);
extern f32 vec_distance(void *, void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 hero_change_state_vidcomic(s32, s32);
extern void moby_set_state(u8 *, s32, s32);

/* State 5: spawns a child every few ticks and updates the particle emitter. When the hero comes
   close (or enters the cuboid in pvars word 0), changes the hero's state and goes to state 2. */
void vidcomic_exit_wait_hero(u8 *moby) {
    s32 *pvars;
    V_003BDA58 hero_center;
    V_003BDA58 *hero_pos;
    u8 *ratchet;
    s32 phase;
    phase = frame_counter % vidcomic_exit_child_period;
    pvars = *(s32 **)(moby + 0x68);
    *(s32 *)(moby + 0x48) = 0;
    if (phase == 0) {
        ((void (*)(void))vidcomic_exit_child_spawn)();
    }
    vidcomic_light_update(moby + 0x10, pvars + 2, vidcomic_exit_colour, vidcomic_exit_light_size, 0.0f);
    hero_pos = (V_003BDA58 *)(hero + 0x80);
    ratchet = hero;
    hero_center = *hero_pos;
    hero_center.z += moby_target_size(*(void **)(ratchet + 0x25C0));
    if ((vec_distance(&hero_center, moby + 0x10) < vidcomic_exit_touch_range && *(s32 *)(ratchet + 0x360) != 0)
        || (pvars[0] != -1 && point_in_cuboid(hero_pos, pvars[0], 0))) {
        hero_change_state_vidcomic(0x74, 1);
        {
            u8 *g = hero;
            *(s16 *)(g + 0x1DC) = 0;
            *(u16 *)(*(u8 **)(g + 0x25C0) + 0x34) |= 8;
        }
        moby_set_state(moby, 2, -1);
    }
}
/* localdecomp:end func_L33_003BDA58 */
