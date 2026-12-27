#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_level31_arena_update.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_00359058 */
typedef struct {
    u8 pad0[0xC];
    f32 unk_0C;
    u8 pad10[0x10];
} VidcomicCameraWeightEntry;

typedef struct {
    u8 pad0[0x40];
    VidcomicCameraWeightEntry e[16];
} VidcomicCameraWeightVars;


typedef struct {
    s32 start_moby;
    s32 end_moby;
    s32 camera_moby;
    s32 watched_moby;
    s32 removed_moby;
    u8 pad14[0x2C];
    s32 trigger_cuboid;
    u8 pad44[0x5C];
    s32 timer;
    s32 state;
    s32 unk_A8;
    s32 unk_AC;
} VidcomicArenaEventVars;

extern u8 hero_position[];

extern struct Hero hero;
extern struct Moby *moby_array;
extern struct Moby *moby_array_00359058;
extern s32 vidcomic_hero_view_clamp_enabled;
extern s32 point_in_cuboid(void *, s32, s32);
extern void moby_set_triggered(void *, s32);
extern void vidcomic_view_bounds(f32 *, f32 *, f32 *, f32 *, f32);
extern s32 timer_tick(void *);
extern void hero_change_state_vidcomic(s32, s32);
extern void moby_remove(void *);

/* Level 31 event: when the hero enters a cuboid, locks him into the screen for a timed section
   (a warning, then 600 frames) by cancelling movement past the view's edges and re-weighting
   entries in another moby's pvars (probably the camera), then releases him. It also removes one
   moby once another reaches state 0x42. */
void vidcomic_level31_arena_update(struct Moby *controller) {
    VidcomicArenaEventVars *vars = controller->pvar;
    f32 view_x[2];

    if (point_in_cuboid(hero_position, vars->trigger_cuboid, 0) && ((hero_position[0x1AB8] ^ 1) & 1) && vars->state == 0) {
        vars->state = 1;
        vars->timer = 0xF0;
        if (vars->start_moby != -1) {
            moby_set_triggered(&moby_array[vars->start_moby], 1);
        }
        ((VidcomicCameraWeightVars *)moby_array[vars->camera_moby].pvar)->e[vars->unk_A8].unk_0C = 1.0f;
        ((VidcomicCameraWeightVars *)moby_array[vars->camera_moby].pvar)->e[vars->unk_AC].unk_0C = 0.0f;
        ((VidcomicCameraWeightVars *)moby_array[vars->camera_moby].pvar)->e[8].unk_0C = 0.0f;
        ((VidcomicCameraWeightVars *)moby_array[vars->camera_moby].pvar)->e[14].unk_0C = 0.0f;
        vidcomic_hero_view_clamp_enabled = 0;
    }
    if (vars->state == 1) {
        vidcomic_view_bounds(&view_x[0], &view_x[1], 0, 0, 0.9f);
        if (hero.pos.x < view_x[0] || view_x[1] < hero.pos.x) {
            hero.carry_accum.x -= hero.intended_vel.x;
        }
        if (timer_tick(&vars->timer)) {
            vars->state = 2;
            vars->timer = 600;
            if (vars->end_moby != -1) {
                moby_set_triggered(&moby_array[vars->end_moby], 1);
            }
            hero_change_state_vidcomic(0x9A, 1);
        }
    }
    if (vars->state == 2) {
        vidcomic_view_bounds(&view_x[0], &view_x[1], 0, 0, 0.9f);
        if (hero.pos.x < view_x[0] || view_x[1] < hero.pos.x) {
            hero.carry_accum.x -= hero.intended_vel.x;
        }
        if (timer_tick(&vars->timer)) {
            ((VidcomicCameraWeightVars *)moby_array[vars->camera_moby].pvar)->e[vars->unk_A8].unk_0C = 0.0f;
            ((VidcomicCameraWeightVars *)moby_array[vars->camera_moby].pvar)->e[vars->unk_AC].unk_0C = 1.0f;
            ((VidcomicCameraWeightVars *)moby_array[vars->camera_moby].pvar)->e[8].unk_0C = 1.0f;
            ((VidcomicCameraWeightVars *)moby_array[vars->camera_moby].pvar)->e[14].unk_0C = 1.0f;
            vidcomic_hero_view_clamp_enabled = 1;
            vars->state = 0;
            hero.vidcomic_flags |= 1;
        }
    }
    if (vars->watched_moby != 0 && moby_array_00359058[vars->watched_moby].state == 0x42) {
        if (vars->removed_moby != 0 && moby_array_00359058[vars->removed_moby].state < 0xFD) {
            moby_remove(&moby_array_00359058[vars->removed_moby]);
        }
    }
}
/* localdecomp:end func_L30_00359058 */
