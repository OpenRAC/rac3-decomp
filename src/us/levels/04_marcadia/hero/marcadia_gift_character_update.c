#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/hero_types.h"
#include "structs/moby.h"
#include "pvars/marcadia.h"

/* localdecomp:start func_L04_003BDDF8 */
extern s32 D_00142C28[];
extern u8 story_flags_us[];
extern u8 cheat_big_clank_us[8];
__asm__(".extern D_001D5470, 16");
extern u8 popup_queue_marcadia_us[];
extern s32 game_mode_current_marcadia_us;
__asm__(".extern D_L04_001D6694, 4");
typedef struct {
    s32 unk_00;
    s32 active;
} SceneFlags;
extern SceneFlags D_L04_001DFBB4;
__asm__(".extern D_L04_001DFBB4, 16");
extern u8 *D_L04_001DFE18[2];
__asm__(".extern D_L04_001DFE18, 16");
extern u8 hero_position_us[];
extern vu0_q hero_pickup_point_us[];
extern u8 camera_transform_marcadia_us[];
extern void moby_remove_us(void *);
extern s32 moby_hero_interact_ready(void *, s32, f32);
extern void pause_menu_open_weapons(void *);
extern s32 popup_queue_push_us(void *, s32);
extern s32 popup_queue_show_next_us(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 game_mode_in_cutscene(void);
extern void progress_flag_set(void *);
extern void help_show(s32, s32);
extern void message_show_from_table_us(s32, s32);
extern void hero_item_grant(s32);
extern void objectives_refresh_all_us(void);
extern void moby_set_triggered(void *, s32);
extern void *class_vtable_get_kind0(s32, s32);
extern void checkpoint_save(void *, void *);
extern s32 timer_tick_us(s32 *);
extern f32 rand_range_us(f32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 vec_length_us(void *);
extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Update of a character who watches the hero. Walking up to him queues a popup; after the
   cutscene he sets a progress flag, shows a help message, hands over item 0x1F (probably) and
   saves. Meanwhile he fidgets, and his upper body and head turn towards the hero when he is near
   and in front, or towards random points. */
void marcadia_gift_character_update_us(struct Moby *m) {
    VectorQuadUnion target, pos, diff;
    struct MarcadiaGiftCharacterVars *v = m->pvar;
    s32 aim;
    f32 speed;
    f32 turn;
    f32 yaw, pitch, yaw2;
    switch (m->state) {
    case 0:
        if (D_00142C28[0] & 0x200) {
            moby_remove_us(m);
            return;
        }
        moby_set_state(m, 1, -1);
        break;
    case 1:
        if (moby_hero_interact_ready(m, 10, 2.5f)) {
            pause_menu_open_weapons(m);
            if (popup_queue_push_us(popup_queue_marcadia_us, 0x89)) {
                story_flags_us[17] = 1;
                story_flags_us[10] = 1;
                popup_queue_show_next_us(popup_queue_marcadia_us);
                moby_set_state(m, 2, -1);
            }
        }
        break;
    case 2:
        if (game_mode_current_marcadia_us == 2) {
            m->in_view = 0;
            m->mode_flags |= 1;
        }
        D_L04_001DFBB4.active = 1;
        if (!game_mode_in_cutscene()) {
            progress_flag_set(v->progress_flag);
            help_show(0xC9B, 0x5E);
            message_show_from_table_us(0x1F, 0);
            hero_item_grant(0x1F);
            objectives_refresh_all_us();
            moby_set_triggered(D_L04_001DFE18[1] + (v->trigger_moby << 8), 1);
            ((s32 (*)(s32))((struct Moby *)class_vtable_get_kind0(0x19E1, 0x6C))->pvar)(10);
            checkpoint_save(hero_position_us, hero_position_us + 0x10);
            D_L04_001DFBB4.active = 0;
            m->in_view = 1;
            m->mode_flags &= 0xFFFE;
            moby_set_state(m, 3, -1);
        }
        break;
    }
    if (m->state != 0) {
        if (m->cur_seq == 5 && timer_tick_us(&v->idle_timer)) {
            v->idle_timer = rand_range_us(1200.0f, 2400.0f);
            if (m->cur_seq != 5) moby_anim_blend_us(m, 5, 0, 10);
        } else if ((m->anim_flags & 2) && m->cur_seq != 5) {
            moby_anim_blend_us(m, 5, 0, 10);
        }
    }
    speed = 0.02f;
    turn = 0.3f;
    aim = 0;
    if (m->cur_seq == 0) {
        aim = 1;
        if (vec_distance_xy_us(&*(vu0_q *)&m->position, hero_position_us) < 8.0f &&
            angle_between_us(m->rotation.z, fast_atan2_us(((struct Moby *)(hero_position_us - 0x80))->matrix[2].x - m->position.x, ((struct Moby *)(hero_position_us - 0x80))->matrix[2].y - m->position.y)) < DEG_TO_RAD(90.0f)) {
            if (vec_length_us(hero_position_us + 0x90) > 0.01f) v->hero_look_timer = 120;
            else timer_tick_us(&v->hero_look_timer);
        } else if (v->hero_look_timer) {
            v->hero_look_timer = 0;
            v->look_point = hero_pickup_point_us[0];
        }
        if (timer_tick_us(&v->look_timer)) {
            v->look_timer = rand_range_us(180.0f, 300.0f);
            yaw = angle_add_us(m->rotation.z, rand_range_us(-90.0f, 90.0f) * DEG_TO_RAD(1.0f));
            pitch = rand_range_us(0.0f, 30.0f);
            dir_from_angles_us(&v->look_point, 6.0f, yaw, pitch * DEG_TO_RAD(1.0f));
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                    : "=m"(v->look_point) : "m"(v->look_point), "m"(*(vu0_q *)&m->position) : "vf1", "vf2");
        }
        if (v->hero_look_timer) {
            speed = 0.04f;
            turn = 0.3f;
            target.q = hero_pickup_point_us[0];
        } else target.q = v->look_point;
    }
    if (aim) {
        pos.q = *(vu0_q *)&m->position;
        pos.f[2] += 2.0f;
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "=m"(diff) : "m"(target), "m"(pos) : "vf1", "vf2");
        yaw2 = angle_sub_us(fast_atan2_us(diff.f[0], diff.f[1]), m->rotation.z);
        pitch = -fast_atan2_us(vec_length_xy_us(&diff), diff.f[2]);
        if (yaw2 > DEG_TO_RAD(90.0f)) yaw2 = DEG_TO_RAD(90.0f);
        else if (yaw2 < -DEG_TO_RAD(90.0f)) yaw2 = -DEG_TO_RAD(90.0f);
        if (pitch > DEG_TO_RAD(30.0f)) pitch = DEG_TO_RAD(30.0f);
        else if (pitch < -DEG_TO_RAD(30.0f)) pitch = -DEG_TO_RAD(30.0f);
        v->head.target.y = pitch;
        v->head.target.z = yaw2 * 0.6f;
        v->body.target.z = yaw2 * 0.4f;
    }
    if (m->in_view && vec_distance_squared(camera_transform_marcadia_us, &*(vu0_q *)&m->position) < 576.0f) {
        moby_ground_probe(m);
        m->shadow_range = 22;
    }
    if (cheat_big_clank_us[1]) v->head.factor = 2.75f;
    joint_layer_drive(m, &v->head, 0, speed, turn);
    joint_layer_drive(m, &v->body, 1, speed, turn);
}
/* localdecomp:end func_L04_003BDDF8 */
