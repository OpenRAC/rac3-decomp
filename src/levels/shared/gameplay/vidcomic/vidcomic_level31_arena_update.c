#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_level31_arena_update.h"

/* localdecomp:start func_L30_00359058 */
typedef struct {
    u8 pad0[0xC];
    f32 fC;
    u8 pad10[0x10];
} VidcomicCameraWeightEntry;

typedef struct {
    u8 pad0[0x40];
    VidcomicCameraWeightEntry e[16];
} VidcomicCameraWeightVars;

typedef struct {
    u8 pad0[0x20];
    u8 type;
    u8 pad21[0x47];
    VidcomicCameraWeightVars *vars;
    u8 pad6C[0x94];
} VidcomicArenaMoby;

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
    s32 iA8;
    s32 iAC;
} VidcomicArenaEventVars;

extern u8 hero_position[];
typedef struct {
    u8 pad0[0x80];
    f32 x;
    u8 pad84[0x6C];
    f32 fF0;
    u8 padF4[0xC];
    f32 f100;
    u8 pad104[0x1A34];
    s32 f1B38;
} VidcomicArenaHeroView;

extern VidcomicArenaHeroView hero;
extern VidcomicArenaMoby *moby_array;
extern VidcomicArenaMoby *moby_array_00359058;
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
void vidcomic_level31_arena_update(u8 *controller) {
    VidcomicArenaEventVars *vars = *(VidcomicArenaEventVars **)(controller + 0x68);
    f32 view_x[2];

    if (point_in_cuboid(hero_position, vars->trigger_cuboid, 0) && ((hero_position[0x1AB8] ^ 1) & 1) && vars->state == 0) {
        vars->state = 1;
        vars->timer = 0xF0;
        if (vars->start_moby != -1) {
            moby_set_triggered(&moby_array[vars->start_moby], 1);
        }
        moby_array[vars->camera_moby].vars->e[vars->iA8].fC = 1.0f;
        moby_array[vars->camera_moby].vars->e[vars->iAC].fC = 0.0f;
        moby_array[vars->camera_moby].vars->e[8].fC = 0.0f;
        moby_array[vars->camera_moby].vars->e[14].fC = 0.0f;
        vidcomic_hero_view_clamp_enabled = 0;
    }
    if (vars->state == 1) {
        vidcomic_view_bounds(&view_x[0], &view_x[1], 0, 0, 0.9f);
        if (hero.x < view_x[0] || view_x[1] < hero.x) {
            hero.f100 -= hero.fF0;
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
        if (hero.x < view_x[0] || view_x[1] < hero.x) {
            hero.f100 -= hero.fF0;
        }
        if (timer_tick(&vars->timer)) {
            moby_array[vars->camera_moby].vars->e[vars->iA8].fC = 0.0f;
            moby_array[vars->camera_moby].vars->e[vars->iAC].fC = 1.0f;
            moby_array[vars->camera_moby].vars->e[8].fC = 1.0f;
            moby_array[vars->camera_moby].vars->e[14].fC = 1.0f;
            vidcomic_hero_view_clamp_enabled = 1;
            vars->state = 0;
            hero.f1B38 |= 1;
        }
    }
    if (vars->watched_moby != 0 && moby_array_00359058[vars->watched_moby].type == 0x42) {
        if (vars->removed_moby != 0 && moby_array_00359058[vars->removed_moby].type < 0xFD) {
            moby_remove(&moby_array_00359058[vars->removed_moby]);
        }
    }
}
/* localdecomp:end func_L30_00359058 */
