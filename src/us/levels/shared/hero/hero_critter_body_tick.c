#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L02_004B7370 (src/levels/shared/L02_004B7370.c) */
/* localdecomp:start func_L02_004B31E0 */
typedef struct {
    u8 pad0[0x80];
    u8 v80[0x10];
    u8 pad90[0x238 - 0x90];
    s32 w238;
    u8 pad23C[0x25C0 - 0x23C];
    u8 *p25C0;
    u8 pad25C4[0x25E4 - 0x25C4];
    u8 b25E4;
    u8 pad25E5[0x25F8 - 0x25E5];
    s32 w25F8;
    u8 pad25FC[0x2888 - 0x25FC];
    s16 h2888;
    s16 h288A;
    s16 h288C;
} H_004B31E0;

extern H_004B31E0 hero_us;
__asm__(".extern D_001A4BE0, 16");
extern void hero_anim_update_us(void);
extern void hero_update(void);
extern void hero_floor_material_florana_us(void);
extern void hero_transitions_florana(void);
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
    hero_us.w238 = 4;
    hero_transitions_florana();
    func_L01_004E5688_004B31E0();
    if (hero_us.b25E4 != 0) {
        UpdateDelayedSounds();
        hero_joint_springs_update();
        if (hero_us.b25E4 != 0) {
            hero_alt_body_moby_sync();
            camera_pulse_update();
            hero_camera_update_us();
            hero_scale_update();
            map_reveal_around(hero_us.v80);
            if (hero_us.b25E4 == 3) {
                if (hero_us.w25F8 != 0 && hero_us.w25F8 != 0x1E) {
                    if (hero_us.h288C == 0) {
                        hero_us.h2888 = 1;
                        hero_us.h288C = 0x12;
                        hero_us.h288A = 1;
                    }
                } else {
                    hero_us.w25F8 = 0;
                }
            }
            hero_shadow_update();
            moby_env_transition_apply(hero_us.p25C0);
        }
    }
}
/* localdecomp:end func_L02_004B31E0 */
