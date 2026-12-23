#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_critter_body_tick.h"

/* localdecomp:start func_L02_004B7370 */
typedef struct {
    u8 p0[0x238]; s32 mode;
    u8 p23C[0x25C0-0x23C]; u8 *moby;
    u8 p25C4[0x25E4-0x25C4]; u8 critter;
    u8 p25E5[0x25F8-0x25E5]; s32 active;
    u8 p25FC[0x2888-0x25FC]; s16 a, b, c;
} Hero_004B7370;
extern Hero_004B7370 hero;
extern void hero_anim_update(void);
extern void hero_update(void);
extern void hero_floor_material_florana(void);
extern void hero_transitions_florana(void);
extern void hero_enemy_roster_swap(void);
extern void UpdateDelayedSounds(void);
extern void hero_joint_springs_update(void);
extern void hero_alt_body_moby_sync(void);
extern void camera_pulse_update(void);
extern void hero_camera_update(void);
extern void hero_scale_update(void);
extern void map_reveal_around(void *);
extern void hero_shadow_update(void);
extern void moby_env_transition_apply(u8 *);
/* Per-frame hero update while he controls another body: runs the usual animation, camera, sound
   and scale updates on it, stopping early if the body is left. */
void hero_critter_body_tick(void) {
    hero_anim_update();
    hero_update();
    hero_floor_material_florana();
    hero.mode = 3;
    hero_transitions_florana();
    hero_enemy_roster_swap();
    if (hero.critter == 0) return;
    UpdateDelayedSounds();
    hero_joint_springs_update();
    if (hero.critter == 0) return;
    hero_alt_body_moby_sync();
    camera_pulse_update();
    hero_camera_update();
    hero_scale_update();
    map_reveal_around((u8 *)&hero + 0x80);
    if (hero.critter == 3) {
        if (hero.active != 0 && hero.active != 30) {
            if (hero.c == 0) {
                hero.a = 1;
                hero.c = 18;
                hero.b = 1;
            }
        } else {
            hero.active = 0;
        }
    }
    hero_shadow_update();
    moby_env_transition_apply(hero.moby);
}
/* localdecomp:end func_L02_004B7370 */
