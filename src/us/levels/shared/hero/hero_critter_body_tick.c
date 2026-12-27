#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

/* localdecomp:start func_L02_004B31E0 */

extern struct Hero hero_us;
__asm__(".extern D_001A4BE0, 16");
extern void hero_anim_update_us(void);
extern void hero_update(void);
extern void hero_floor_material_florana_us(void);
extern void hero_transitions_florana_us(void);
extern void func_L01_004E5688_004B31E0(void);
extern void UpdateDelayedSounds(void);
extern void hero_joint_springs_update(void);
extern void hero_alt_body_moby_sync(void);
extern void camera_pulse_update(void);
extern void hero_camera_update_us(void);
extern void hero_scale_update(void);
extern void map_reveal_around(void *);
extern void hero_shadow_update(void);
extern void moby_env_transition_apply(void *);

/* Runs one frame of hero updates in order (hero_anim_update, hero_update, sounds, springs, camera
 * and others) while the hero's mode byte allows, and sets a short flag block when it is 3 and field
 * 0x25F8 is set. */
void hero_critter_body_tick_us(void) {
    hero_anim_update_us();
    hero_update();
    hero_floor_material_florana_us();
    hero_us.look_lockout = 4;
    hero_transitions_florana_us();
    func_L01_004E5688_004B31E0();
    if (hero_us.body_kind != 0) {
        UpdateDelayedSounds();
        hero_joint_springs_update();
        if (hero_us.body_kind != 0) {
            hero_alt_body_moby_sync();
            camera_pulse_update();
            hero_camera_update_us();
            hero_scale_update();
            map_reveal_around(&hero_us.pos);
            if (hero_us.body_kind == 3) {
                if (hero_us.pending_item_0 != 0 && hero_us.pending_item_0 != 0x1E) {
                    if (hero_us.guise_timer == 0) {
                        hero_us.unk_2888 = 1;
                        hero_us.guise_timer = 0x12;
                        hero_us.scale_step = 1;
                    }
                } else {
                    hero_us.pending_item_0 = 0;
                }
            }
            hero_shadow_update();
            moby_env_transition_apply(hero_us.body_moby);
        }
    }
}
/* localdecomp:end func_L02_004B31E0 */
