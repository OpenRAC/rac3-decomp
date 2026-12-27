#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_35.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_5.h"
#include "structs/moby.h"
#include "structs/vidcomic_5_records.h"
#include "structs/veldin_records.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L35_003A2CA0 */
#include "vu0.h"
extern f32 vidcomic_rocket_shooter_left_yaw_us;
__asm__(".extern D_L35_001DEA28, 4");
extern f32 D_L35_001DEA2C_003A2CA0;
__asm__(".extern D_L35_001DEA2C_003A2CA0, 4");
extern s32 D_L35_001DEA30_003A2CA0;
__asm__(".extern D_L35_001DEA30_003A2CA0, 4");
extern s32 D_L35_001DEA34_003A2CA0;
__asm__(".extern D_L35_001DEA34_003A2CA0, 4");
extern f32 vidcomic_rocket_shooter_facing_tolerance_us;
__asm__(".extern D_L35_001DEA48, 4");
extern f32 vidcomic_rocket_shooter_aim_anim_speed_us;
__asm__(".extern D_L35_001DEA4C, 4");
extern f32 D_L35_001DEA50;
__asm__(".extern D_L35_001DEA50, 4");
extern f32 D_L35_001DEA80;
__asm__(".extern D_L35_001DEA80, 4");
extern f32 D_L35_001DEA8C;
__asm__(".extern D_L35_001DEA8C, 4");
extern f32 D_L35_001DEA98;
__asm__(".extern D_L35_001DEA98, 4");
extern u8 hero_position_us[];
extern s32 vidcomic_rocket_shooter_gravity_us;
__asm__(".extern D_L35_001E1E00, 16");

extern void vidcomic_shooter_set_state(struct Moby *, s32);
extern s32 moby_state_entered(struct Moby *);
extern f32 moby_anim_frame_number(struct Moby *);
extern s32 timer_tick_us(void *);
extern f32 angle_sub_us(f32, f32);
extern void moby_point_position_us(struct Moby *, s32, void *);
extern void moby_play_sound_us(s32, s32, struct Moby *);
extern s32 vidcomic_rocket_spawn(f32 *, f32);
extern void vidcomic_rocket_shooter_pick_attack_us(struct Moby *);
extern s32 vidcomic_is_facing_hero(struct Moby *, f32, f32, f32);
extern s32 point_in_shape_group(void *, s32);
extern s32 anim_frame_reached_us(struct Moby *, f32);
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
extern void sphere_move_collide(struct Moby *, u8 *, u8 *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);

/* Steps a moby that works through a table of rows: counts timers, plays animation 4 and a sound at
 * the step frame, spawns an effect at its point, and switches state through `vidcomic_shooter_set_state` when
 * the row index is invalid or its target is gone. */
void vidcomic_shooter_attack_level_us(struct Moby *obj) {
    struct VidcomicL35Vars *s = obj->pvar;
    struct VidcomicShooterAttackLevelAction *row;
    s32 closer = 1;
    f32 a, b;
    f32 vec[4];

    a = fabs_asm(angle_sub_us(vidcomic_rocket_shooter_left_yaw_us, obj->rotation.z));
    b = fabs_asm(angle_sub_us(D_L35_001DEA2C_003A2CA0, obj->rotation.z));
    closer = a < b;
    if (moby_state_entered(obj)) {
        s->timer_F8 = 0;
    }
    if (s->attack < 0 || s->attack >= s->attack_count) {
        vidcomic_shooter_set_state(obj, 5);
        return;
    }
    row = (u8 *)&s->unk_FC[4] + s->attack * 32;
    if (timer_tick_us(&s->timer_198) && !timer_tick_us(&s->timer_19C)) {
        if (timer_tick_us(&s->timer_F8)) {
            f32 d = moby_anim_frame_number(obj);
            s->timer_F8 = row->unk_10;
            if ((*(long *)&obj->prev_key & 0xFFFF0000) == 0x4040000 && d < D_L35_001DEA50) {
                moby_point_position_us(obj, 0, vec);
                vec[1] = ((struct VeldinEventsHeroPosition *)hero_position_us)->position_y;
                moby_play_sound_us(0, 0, obj);
                vidcomic_rocket_spawn(vec, closer ? 3.14159274f : 0.0f);
            }
            moby_anim_blend_us(obj, 4, 0, D_L35_001DEA34_003A2CA0);
            obj->anim_speed = vidcomic_rocket_shooter_aim_anim_speed_us;
        }
        if ((*(long *)&obj->prev_key & 0xFFFF0000) == 0x4040000) {
            if (anim_frame_reached_us(obj, D_L35_001DEA50)) {
                moby_point_position_us(obj, 0, vec);
                vec[1] = ((struct VeldinEventsHeroPosition *)hero_position_us)->position_y;
                moby_play_sound_us(0, 0, obj);
                vidcomic_rocket_spawn(vec, closer ? 3.14159274f : 0.0f);
            }
        }
    } else if (*(long *)&s->timer_198 == 0) {
        s->timer_198 = row->unk_14;
        vidcomic_rocket_shooter_pick_attack_us(obj);
        if (!vidcomic_is_facing_hero(obj, vidcomic_rocket_shooter_left_yaw_us, D_L35_001DEA2C_003A2CA0, vidcomic_rocket_shooter_facing_tolerance_us)) {
            vidcomic_shooter_set_state(obj, 8);
        } else if (s->zone != -1 && !point_in_shape_group(hero_position_us, s->zone)) {
            vidcomic_shooter_set_state(obj, 2);
        } else if (((VidcomicShooterAttackAimedState *)s)->rows[s->attack].mode == 2) {
            vidcomic_shooter_set_state(obj, 7);
        } else {
            vidcomic_shooter_set_state(obj, 6);
        }
    }
    if (obj->anim_flags & 2) {
        if (obj->cur_seq != 0) {
            moby_anim_blend_us(obj, 0, 0, D_L35_001DEA30_003A2CA0);
        }
        obj->anim_speed = vidcomic_rocket_shooter_aim_anim_speed_us;
    }
    sphere_move_collide(obj, &obj->position, &s->velocity, &vidcomic_rocket_shooter_gravity_us, D_L35_001DEA80, D_L35_001DEA80, D_L35_001DEA8C, 0.0f, 0.0f,
                      D_L35_001DEA98, 1, 1, 1, 0);
}
/* localdecomp:end func_L35_003A2CA0 */
