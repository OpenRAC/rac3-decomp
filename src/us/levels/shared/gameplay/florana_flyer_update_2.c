#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
extern f32 rand_angle_us(void);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 florana_flyer_init_us(void *);
extern s32 level_current_us;

/* localdecomp:start func_L02_003A2DA8 */
extern s32 D_L02_001D67B0_003A2DA8;
__asm__(".extern D_L02_001D67B0_003A2DA8, 4");
extern s32 D_001D545C_003A2DA8;
__asm__(".extern D_001D545C_003A2DA8, 16");
extern f32 raycast_down_height_us(void *, s32, f32, void *);
extern f32 rand_range_signed_us(f32, f32);

/* Sets up the flying enemy's pvars on its first frame: home position, hover height, walker
   speeds, size (four times the class scale) and first state. Returns 1 when the enemy should be
   removed instead (level 2, with +0x2C4 below 1). */
s32 florana_flyer_init_us(void *arg) {
    struct Moby *obj = arg;
    FlyingEnemyInitVars *v = obj->pvar;
    vu0_v4 *pos = &obj->position;

    v->home = obj->position;
    D_L02_001D67B0_003A2DA8 = 0;
    v->angle = rand_angle_us();
    obj->position.z = raycast_down_height_us(pos, 0, 0.5f, 0) + 0.5f;
    if (obj->position.z < 2.0f) {
        obj->position.z = v->home.z;
    }
    if (v->unk_2C4 < 1.0f && level_current_us == 2) {
        return 1;
    }
    v->unk_310 = rand_range_signed_us(15.0f, 35.0f) * DEG_TO_RAD(1.0f);
    v->reaction.state = 6;
    v->reaction.death_sequence = 0;
    v->reaction.keeps_speed = 1;
    v->reaction.hit_acceleration = 0.0069444445f;
    v->reaction.probe_range = 0.5f;
    v->reaction.behavior = 3;
    v->reaction.death_end_frame = 15;
    v->reaction.death_stop_frame = 6;
    v->reaction.hit_speed = 0.25f;
    v->reaction.hit_up_speed = NTSC_FRAME_TIME;
    v->reaction.hit_fall_acceleration = 0.0069444445f;
    v->reaction.damping = 0.00027777778f;
    v->reaction.probe_offset = 0.5f;
    v->reaction.repel = 0.15f;
    v->reaction.no_flinch = 1;
    v->reaction.finish_frame = 255;
    v->reaction.light_hit_key = 0;
    v->reaction.heavy_hit_key = 0;
    v->reaction.death_key = 0;
    if (v->home.z > 310.0f) {
        if (D_001D545C_003A2DA8 == 2) {
            v->reaction.minimum_height = 310.0f;
        }
    } else {
        if (D_001D545C_003A2DA8 == 2) {
            v->reaction.minimum_height = 25.0f;
        }
    }
    if (D_001D545C_003A2DA8 == 5) {
        v->reaction.minimum_height = obj->position.z - 25.0f;
    }
    obj->scale = ((FlyingEnemyScaleClass *)obj->pclass)->scale * 4.0f;
    v->walker.step_down = 1.0f;
    v->walker.flags |= 4;
    v->walker.radius = 0.45f;
    v->walker.clearance = 0.05f;
    v->walker.step_up = 0.5f;
    v->walker.max_slope = DEG_TO_RAD(45.0f);
    v->walker.turn_limit = DEG_TO_RAD(20.0f);
    v->walker.gravity = 0.0027222224f;
    walker_set_params(obj, 0.0044444446f, 0.10000001f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    v->damage.look_distance = 20;
    v->damage.look_height = 14;
    if (v->damage.max_health == 0) {
        v->damage.health = 1.0f;
        v->damage.max_health = 1;
    }
    v->damage.hit_sound = 1;
    v->damage.life_state = 1;
    v->damage.aim_height = 0.3f;
    moby_set_state(obj, 1, 0);
    if (obj->cur_seq != 1) {
        moby_anim_blend_us(obj, 1, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L02_003A2DA8 */
