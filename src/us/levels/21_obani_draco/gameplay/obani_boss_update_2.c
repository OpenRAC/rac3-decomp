#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_21.h"
#include "names/us/levels/shared.h"
#include "pvars/obani_draco.h"

#include "vu0.h"
#include "structs/moby.h"
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 obani_boss_init_us(struct Moby *arg0);

/* localdecomp:start func_L21_003A7D98 */
extern u8 story_flags_us[];
extern void objectives_refresh_all_us(void);
void moby_set_state(void *, s32, s32);

/* On the first frame (state 0) sets up the boss's movement and combat pvars, scales its health by
   the percentage for the current fight phase and enters state 1. Returns 1 if it did so. */
s32 obani_boss_init_us(struct Moby *moby) {
    struct ObaniBossVars *v;
    s32 i;
    u8 *arr;

    if (moby->state != 0) {
        return 0;
    }
    v = moby->pvar;
    v->flags = 0;
    moby->collision = moby->pclass->collision;
    v->state = 0x18;
    v->behavior = 0xFF;
    v->light_hit_sequence = 0x15;
    v->heavy_hit_sequence = 0x17;
    v->death_sequence = 0x18;
    v->repel = 0.15f;
    v->no_flinch = 1;
    v->hit_speed = 0.25f;
    v->hit_up_speed = NTSC_FRAME_TIME;
    v->hit_acceleration = 0.00694444449618f;
    v->hit_fall_acceleration = 0.00972222257406f;
    v->damping = 0.000555555569008f;
    v->finish_frame = 0xFF;
    v->probe_range = 0.5f;
    v->probe_offset = 0.5f;
    v->light_hit_key = 0;
    v->heavy_hit_key = 0;
    v->death_key = 0;
    v->death_stop_frame = 0;
    v->death_end_frame = 0;
    v->minimum_height = moby->position.z - 10.0f;
    v->ground_snap = 1.0f;
    v->walker_radius = 0.1f;
    v->heavy_hit_share = 0.2f;
    v->clearance = 0.2f;
    v->light_hit_share = 0.01f;
    v->special_scale = 0.5f;
    v->step_up = 2.0f;
    v->step_down = 2.0f;
    v->max_slope = DEG_TO_RAD(75.0f);
    v->turn_limit = DEG_TO_RAD(180.0f);
    v->gravity = 0.00272222235799f;
    v->stop_distance = 0.5f;
    v->damage.aim_height = 1.2f;
    v->damage.life_state = 3;
    v->damage.hit_sound = 0;
    v->damage.suckable = 0;
    v->damage.riftable = 0;

    if (story_flags_us[0xD5] == 0) {
        story_flags_us[0xD5] |= 1;
        objectives_refresh_all_us();
    }
    i = 0;
    arr = v->unk_310;
    for (; i < 8; i++) {
        if ((u32)i < 8 && ((story_flags_us[0xD5] >> i) & 1)) {
            v->damage.health = v->damage.health * ((f32)arr[i] * 0.01f);
            v->damage.max_health = v->damage.health;
            break;
        }
    }
    if (v->damage.max_health == 0 || v->damage.health <= 0.0f) {
        v->damage.max_health = 300;
        v->damage.health = 300.0f;
    }
    if (v->damage.damage == 0) {
        v->damage.damage = 2;
    }
    if (v->damage.damage2 == 0) {
        v->damage.damage2 = 3;
    }
    if (v->damage.damage3 == 0) {
        v->damage.damage3 = 5;
    }
    v->damage.look_distance = 0x28;
    v->damage.look_height = 0x60;
    v->unk_300 = 3;
    if (moby->cur_seq != 0) {
        moby_anim_blend_us(moby, 0, 0, 0);
    }
    moby_set_state(moby, 1, 0);
    return 1;
}
/* localdecomp:end func_L21_003A7D98 */
