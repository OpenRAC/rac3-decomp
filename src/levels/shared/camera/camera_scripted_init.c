#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "names/levels/single/d_l01_00237800.h"
#include "names/variants/levels/shared/camera/camera_scripted_init.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_camera_records.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/camera.h"
#include "structs/shared_vehicles_records.h"
#include "structs/sound.h"
#include "structs/globals_camera.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_ui.h"
#include "structs/camera_types.h"
#include "structs/weapon.h"
#include "structs/globals_save.h"
#include "structs/weapons_types.h"
#include "structs/globals_render.h"
#include "structs/gameplay_types.h"
#include "structs/render_types.h"

typedef struct {
    /* 0x00 */ u8 pad[28];
    /* 0x1C */ u8 *p;
} E_3EAB98;
typedef struct {
    u8 pad0[56];
    u8 started;
    u8 finished;
    u8 pad3A[8];
    s8 state;
    s8 state_type;
} CameraScriptedInitInfo;
typedef struct {
    u8 pad0[28];
    CameraScriptedInitInfo *info;
} Ent;
typedef struct {
    u8 pad0[124];
    u8 priority;
    u8 pad7D;
    s16 ending;
    u8 pad80[4];
    s16 record_index;
    s16 mode;
} Obj;
typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_q unk_30;
    /* 0x40 */ u8 unk_40[0x54];
    /* 0x94 */ s32 camera_transform_index;
} M_3EC828;
typedef struct {
    s32 sound_index;
    s32 sound_slot;
} H_003ED620;
extern vu0_q camera_position[];
extern Snd80 sound_slots_base[];

typedef struct {
    u8 pad0[0x7D];
    u8 unk_7D;
    s16 ending;
    u8 pad80[0x86 - 0x80];
    s16 mode;
    u8 pad88[0x94 - 0x88];
    s32 unk_94;
} Obj_003EC990;
typedef struct {
    u8 pad0[0xFC];
    s32 unk_FC;
    s32 unk_100;
} Sub;

typedef struct {
    u8 wave, sustained, motor, scales;
    s16 delay, frames_left, elapsed, rise_frames, fall_frames;
    u8 range, base_level;
} RumbleStep;
typedef struct {
    u8 pad[0x54C];
    u8 unk_54C;
    u8 pad54D[0x557 - 0x54D];
    u8 unk_557;
} Ctx;
typedef struct {
    RumbleStep r[8];
} RumblePadSteps;

/* localdecomp:start func_L01_003EB9C8 */
extern void matrix_from_angles(void *, void *);
extern void copy_matrix_rows3(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0xC0];
    /* 0xC0 */ s32 unk_C0;
} CameraScriptedCameraUnk70;

/* Init for the scripted camera (mode 5): sets the default spring settings for position and
   angles, sets the camera's matrix from its angles and clears its ending state. */
void camera_scripted_init(struct CameraScriptedCamera *camera) {
    u8 rotation[64] __attribute__((aligned(16)));
    struct ClassL01_003eb9c8Record *vars;
    struct ClassL01_003eb9c8SwingSpring *swing_spring;
    ((CameraScriptedCameraUnk70 *)camera->unk_70)->unk_C0 = 4;
    swing_spring = ((u8 *)camera->unk_70) + 48;
    swing_spring->unk_20 = 0.05f;
    swing_spring->unk_24 = 0.3f;
    swing_spring->unk_28 = 1.0f;
    swing_spring->unk_2C = 1;
    qzero(swing_spring);
    vars = camera->unk_70;
    qzero(vars);
    vars->unk_18 = 1.0f;
    vars->unk_1C = 1;
    vars->unk_10 = 0.3f;
    vars->unk_14 = 0.3f;
    matrix_from_angles(rotation, camera->unk_40);
    copy_matrix_rows3(camera, rotation);
    camera->unk_7E = 0;
}
/* localdecomp:end func_L01_003EB9C8 */

/* localdecomp:start func_L01_003EBA68 */
extern char *camera_instance_table_003EBA68;
extern u8 camera_hero_copies[];
extern s32 timer_tick_003EBA68(void *);
extern void vec_lerp_cosine_eased(void *, void *, void *, f32);
extern void angles_lerp_cosine_eased(void *, void *, void *, f32);
extern void position_to_spherical(void *, void *, void *);
extern f32 angle_sub_003EBA68(f32, f32);
extern f32 cosine_ease_003EBA68(f32, f32, f32);
extern f32 interpolate_wrapped_angle_cosine_eased(f32, f32, f32);
extern f32 scalar_cubic(f32, f32, f32, f32, f32);
extern void spherical_to_position(void *, void *, void *);
extern f32 camera_spring(void *, f32, f32, f32, f32, f32);
extern f32 camera_angle_spring_003EBA68(void *, f32, f32, f32, f32, f32);
extern void matrix_from_angles_003EBA68(void *, void *);
extern void copy_matrix_rows3_003EBA68(void *, void *);
extern void frame_draw_callback_add_003EBA68(void *, void *);
extern void draw_screen_overlay(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ u8 *unk_1C;
} CameraScriptedInitCameraInstanceTableView;


/* Moves the scripted camera towards its goal position and angles according to its kind: 1 and 4
   snap, 2 blends over a timer, 3 swings around the hero in polar coordinates, and any other
   springs towards it. It then rebuilds the camera's matrix and, if the record asks, queues the
   screen warp. */
void camera_scripted_move(struct CameraScriptedRecord *camera) {
    f32 mtx[16] __attribute__((aligned(16)));
    struct CameraScriptedRecord2 *vars = camera->camera_data;
    u8 *record = ((CameraScriptedInitCameraInstanceTableView *)(camera_instance_table_003EBA68 + camera->unk_84 * 32))->unk_1C;
    struct CameraScriptedSwingSpring *swing_spring = &vars->unk_1E[18];
    struct CameraScriptedPoint *goal = &vars->position.x;
    s32 *timer = (s32 *)(vars->unk_E0);
    u8 kind = camera->mode;

    if (kind == 1 || kind == 4) {
        camera->position = vars->position;
        camera->from = vars->unk_90;
    } else if (kind == 2) {
        f32 n, t;
        timer_tick_003EBA68(timer);
        n = timer[1];
        t = (f32)(timer[1] - timer[0]) / n;
        vec_lerp_cosine_eased(&camera->position, &camera->position, goal, t);
        angles_lerp_cosine_eased(&camera->from, &camera->from, &vars->unk_90, t);
    } else if (kind == 3) {
        f32 goal_turn, hero_turn, t, n;
        struct CameraScriptedOrbit *orbit;
        u8 *hero_data;
        u8 *ratchet;

        if (timer_tick_003EBA68(timer) != 0) {
            camera->position = vars->position;
            camera->from = vars->unk_90;
        } else {
            orbit = (struct CameraScriptedOrbit *)timer;
            n = timer[1];
            t = (f32)(timer[1] - timer[0]) / n;
            hero_data = camera_hero_copies + camera->player * 0x460;
            position_to_spherical(vars->unk_E8, goal, hero_data + 0x40);
            goal_turn = angle_sub_003EBA68(orbit->unk_08, orbit->spherical);
            hero_turn = angle_sub_003EBA68(goal->angle, *(f32 *)(camera_hero_copies + camera->player * 0x460 - 0x138));
            /* When the two turns go opposite ways by more than 20 degrees, probably to avoid
               swinging round the wrong side. */
            if ((goal_turn > DEG_TO_RAD(20.0f) && hero_turn < -DEG_TO_RAD(20.0f)) || (goal_turn < -DEG_TO_RAD(20.0f) && hero_turn > DEG_TO_RAD(20.0f))) {
                f32 d = orbit->unk_08 - orbit->spherical;
                if ((d < 0.0f && 0.0f < hero_turn) || (0.0f < d && hero_turn < 0.0f)) {
                    d = -d;
                }
                orbit->spherical += cosine_ease_003EBA68(0.0f, d, t);
            } else {
                orbit->spherical = interpolate_wrapped_angle_cosine_eased(orbit->spherical, orbit->unk_08, t);
            }
            orbit->unk_24 += (orbit->unk_10 - orbit->unk_24) * scalar_cubic(orbit->unk_44, 0.0f, 1.0f, orbit->unk_48, t);
            orbit->from_angle = interpolate_wrapped_angle_cosine_eased(orbit->from_angle, orbit->to_angle, t);
            ratchet = camera_hero_copies + camera->player * 0x460;
            vec_lerp_cosine_eased(&orbit->from.x, &orbit->from.x, ratchet + 0x40, t);
            spherical_to_position(&camera->position, &orbit->spherical, &orbit->from.x);
            angles_lerp_cosine_eased(&camera->from, &camera->from, &goal->unk_10, t);
        }
    } else {
        if (vars->unk_1C == 1) {
            camera->position.x = camera_spring(vars, camera->position.x, goal->unk_00.x, vars->accel, vars->damping, vars->max_speed);
            camera->position.y = camera_spring(vars->velocity, camera->position.y, goal->unk_00.y, vars->accel, vars->damping, vars->max_speed);
            camera->position.z = camera_spring(vars->velocity2, camera->position.z, goal->unk_00.z, vars->accel, vars->damping, vars->max_speed);
        }
        if (swing_spring->unk_2C == 1) {
            camera->from.x = camera_angle_spring_003EBA68(swing_spring, camera->from.x, goal->unk_10, swing_spring->unk_20, swing_spring->unk_24, swing_spring->unk_28);
            camera->from.y = camera_angle_spring_003EBA68(vars->unk_34, camera->from.y, goal->unk_14, swing_spring->unk_20, swing_spring->unk_24, swing_spring->unk_28);
            camera->from.z = camera_angle_spring_003EBA68(vars->unk_38, camera->from.z, goal->angle, swing_spring->unk_20, swing_spring->unk_24, swing_spring->unk_28);
        }
    }
    matrix_from_angles_003EBA68(mtx, &camera->from);
    copy_matrix_rows3_003EBA68(camera, mtx);
    if (record[0x20] != 0) {
        frame_draw_callback_add_003EBA68(draw_screen_overlay, 0);
    }
}
/* localdecomp:end func_L01_003EBA68 */

/* localdecomp:start func_L01_003EBED0 */
/* Activation condition of the scripted camera (mode 5): always 0, so the mode never switches
   itself on. */
s32 camera_scripted_cond(void) {
    return 0;
}
/* localdecomp:end func_L01_003EBED0 */

/* localdecomp:start func_L01_003EBED8 */
extern s32 no_look_timer[];
extern void camera_scripted_move(struct CameraScriptedRecord *a0);
extern void camera_move_collide(void *a0, u8 *a1, f32 f12);

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ s32 unk_40;
} CameraScriptedInitTimer;

/* Per-frame update of the scripted camera (mode 5): keeps the no-look timer at 2 and moves the
   camera; if the flag at pvars+0x120 is set it also clears camera byte +0x89 and resolves the
   position against camera collision with radius 0.5. */
void camera_scripted_update(struct CameraScriptedRecord *camera) {
    CameraScriptedInitTimer *timer = (u8 *)camera->camera_data + 224;
    no_look_timer[0] = 2;
    camera_scripted_move(camera);
    if (timer->unk_40 != 0) {
        camera->unk_89 = 0;
        camera_move_collide((void *)camera->player, &camera->position, 0.5f);
    }
}
/* localdecomp:end func_L01_003EBED8 */

/* localdecomp:start func_L01_003EBF38 */
/* Per-frame check slot of the scripted camera (mode 5); does nothing. */
void camera_scripted_check(void) {

}
/* localdecomp:end func_L01_003EBF38 */

/* localdecomp:start func_L01_003EBF40 */
typedef struct {
    u8 pad0[0x54];
    CameraSwingInitView *unk_54;
    u8 pad58[0x150 - 0x58];
    CameraSwingHeroData b;
    u8 pad290[0x2A0 - 0x290];
    s16 unk_2A0;
    u8 pad2A2;
    u8 unk_2A3;
    u8 pad2A4[0x324 - 0x2A4];
    s32 unk_324;
} E_3EBF40;
extern struct CameraTransform camera_transform_003EBF40[];
extern f32 fast_cos_003EBF40(f32);
extern f32 fast_sin_003EBF40(f32);
extern void vec_set_length_003EBF40(void *, void *, f32);
extern f32 fast_atan2_003EBF40(f32, f32);

/* Init for the swing and grapple camera (mode 7): sets spring and follow settings, takes over
   the current game camera's position and matrix, and aims the yaw along the hero's swing (states
   43 and 44) or towards the anchor. */
void camera_swing_init(struct CameraSwingRecord *camera_object) {
    CameraSwingCamera *camera = (CameraSwingCamera *)camera_object;
    E_3EBF40 *player_camera = (E_3EBF40 *)&camera_transform_003EBF40[camera->unk_94];
    CameraSwingVars *vars = camera->pv;
    CameraSwingAim *swing = &vars->swing;
    CameraSwingHeroData *hero_data = &player_camera->b;
    CameraSwingVars *pv2;
    CameraSwingAnchor *t;
    CameraSwingFollow *follow;
    CameraSwingPositionSpring *position_spring;
    CameraSwingAngleSpring *swing_spring;
    CameraSwingVars *pb;

    swing->unk_4C = 1.5f;
    swing->unk_48 = 0.20943952f;
    swing->unk_58 = 0.0017453292f;
    swing->unk_5C = -0.004363323f;
    swing->unk_40 = 0;
    swing->unk_44 = hero_data->unk_F0;
    follow = &camera->pv->a;
    follow->unk_00 = 4.64f;
    follow->unk_04 = 0.5f;
    follow->unk_10 = 2.0f;
    follow->unk_14 = 0.05f;
    position_spring = &camera->pv->position_spring;
    qzero(&position_spring->unk_00);
    position_spring->unk_10 = 0.01f;
    position_spring->unk_14 = 0.3f;
    position_spring->unk_1E = 100;
    position_spring->unk_1C = 0;
    position_spring->unk_18 = 0;
    pb = camera->pv;
    swing_spring = &pb->position_spring.swing_spring;
    swing_spring->unk_04 = 0.02f;
    swing_spring->unk_08 = 0.2f;
    swing_spring->unk_0C = 0;
    pb->position_spring.swing_spring.unk_00 = 0;
    pv2 = camera->pv;
    t = &pv2->t;
    t->unk_04 = 0;
    camera->unk_30 = player_camera->unk_54->unk_30;
    camera->unk_00 = player_camera->unk_54->unk_00;
    camera->unk_10 = player_camera->unk_54->unk_10;
    camera->unk_20 = player_camera->unk_54->unk_20;
    camera->unk_40 = camera->unk_00;
    camera->unk_7E = 0;
    if ((u32)(hero_data->unk_100 - 0x2B) < 2) {
        pv2->t.angle = hero_data->angle;
        t->unk_08 = hero_data->unk_138;
        swing->unk_30 = fast_cos_003EBF40(pv2->t.angle);
        swing->unk_34 = fast_sin_003EBF40(pv2->t.angle);
        swing->unk_38 = 0;
    } else {
        vec_sub_ba(&swing->unk_30, hero_data->unk_138 + 0x10, &camera->unk_30);
        swing->unk_38 = 0;
        swing->unk_3C = 0;
        vec_set_length_003EBF40(&swing->unk_30, &swing->unk_30, 1.0f);
        pv2->t.angle = fast_atan2_003EBF40(swing->unk_30, swing->unk_34);
        t->unk_08 = hero_data->unk_138;
    }
    player_camera->unk_2A3 = 2;
    player_camera->unk_2A0 = 1;
    ((E_3EBF40 *)&camera_transform_003EBF40[camera->unk_94])->unk_324 = 50;
}
/* localdecomp:end func_L01_003EBF40 */

/* localdecomp:start func_L01_003EC1A0 */
extern u8 camera_transform_003EC1A0[];
extern u16 *moby_groups[];
extern u8 *moby_array_003EC1A0;
extern s32 level_current_veldin_003EC1A0;
extern f32 approach_float(void *, f32, f32);
extern f32 camera_angle_spring_003EC1A0(f32, f32, f32 *, f32, f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 fast_atan2(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 timer_tick_short(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ u8 *unk_44;
    /* 0x48 */ u8 pad_48[0xB0];
    /* 0xF8 */ f32 unk_F8;
} CameraScriptedInitSwing;

typedef struct {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ u8 *unk_70;
} CameraFixedInsidePlayerCameraFollowCamera;

typedef struct {
    /* 0x00 */ u8 pad_00[0xF8];
    /* 0xF8 */ f32 unk_F8;
} CameraScriptedInitSwingUnk44;


/* Places the swing and grapple camera. While swinging (hero state 43) it turns the yaw towards
   the next swing target in the anchor's moby group (in some levels only), otherwise along the
   hero's facing; then it puts the camera behind the hero at the follow distance and height. */
void camera_swing_follow(struct CameraSwingRecord *camera)
{
    vu0_v4 position;
    vu0_v4 to_node;
    vu0_v4 direction;
    vu0_v4 facing;
    u8 *vars;
    struct CameraSwingFollowRecord *swing;
    struct CameraFixedInsidePlayerCamera *player_camera;
    struct CameraSwingFollowHeroData *hero_data;
    f32 *yaw;
    f32 *follow;
    struct CameraSwingFollowRecord2 *anchor;
    struct CameraSwingFollowRecord2 *t0;
    u8 *next_node;
    struct Moby *node;
    u16 *node_list;
    f32 d;
    f32 lim;
    f32 distance;
    f32 height;
    f32 best_score;
    f32 ahead;
    f32 score;

    vars = camera->unk_70;
    player_camera = (struct CameraFixedInsidePlayerCamera *)(camera_transform_003EC1A0 + camera->player * 0x460);
    swing = vars + 0x40;
    hero_data = player_camera->unk_150;
    follow = (f32 *)(vars + 0xA0);
    yaw = (f32 *)(vars + 0xB8);
    t0 = hero_data->anchor;
    if (t0 != 0 && hero_data->unk_100 == 0x2B) {
        d = t0->unk_10.z - hero_data->unk_40.z;
        lim = hero_data->lim;
        if (lim < d) {
            d = hero_data->lim;
        } else if (d < 0.0f) {
            d = 0.0f;
        }
        d /= hero_data->lim;
        height = d + d;
        distance = d + 3.65f;
    } else {
        distance = 4.64f;
        height = 2.0f;
    }
    approach_float(((CameraFixedInsidePlayerCameraFollowCamera *)player_camera->follow_camera)->unk_70 + 0xA0, distance, 0.16000001f);
    approach_float(((CameraFixedInsidePlayerCameraFollowCamera *)player_camera->follow_camera)->unk_70 + 0xB0, height, 0.080000006f);
    approach_float(((CameraFixedInsidePlayerCameraFollowCamera *)player_camera->follow_camera)->unk_70 + 0x8C, height - 0.5f, 0.16000001f);
    if (hero_data->unk_100 == 0x2B) {
        if ((level_current_veldin_003EC1A0 != 0xE && level_current_veldin_003EC1A0 != 7 && level_current_veldin_003EC1A0 != 9)
            || ((anchor = hero_data->anchor) != 0 && anchor->moby_group_index == 0xFF)) {
            *yaw = camera_angle_spring_003EC1A0(*yaw, hero_data->angle, yaw + 1, 0.00125f, 0.175f, 0.0f);
        } else {
            next_node = 0;
            best_score = 1000.0f;
            node_list = moby_groups[anchor->moby_group_index];
            if (node_list != 0) {
                do {
                    node = (struct Moby *)(moby_array_003EC1A0 + ((*node_list & 0x7FFF) << 8));
                    if (node != anchor) {
                        /* Only these moby classes count as further swing targets. */
                        if (node->oclass == 0x323 || node->oclass == 0x2F6 || node->oclass == 0x19C4) {
                            vec_sub_ab(&to_node, &node->position, &anchor->unk_10);
                            vec_set_length(&direction, &to_node, 1.0f);
                            facing.x = fast_cos(hero_data->angle);
                            facing.y = fast_sin(hero_data->angle);
                            facing.z = 0.0f;
                            ahead = vec3_dot(&direction, &facing);
                            if (0.0f < ahead) {
                                score = vec_length(&to_node) - ahead * 10.0f;
                                if (score < best_score) {
                                    next_node = (u8 *)node;
                                    best_score = score;
                                }
                            }
                        }
                    }
                } while (*(s16 *)node_list++ >= 0);
            }
            if (next_node != 0) {
                vec_sub_ab(&to_node, next_node + 0x10, &anchor->unk_10);
                *yaw = camera_angle_spring_003EC1A0(*yaw, fast_atan2(to_node.x, to_node.y), yaw + 1, 0.00125f, 0.175f, 0.0f);
            } else if (swing->unk_40 == 1) {
                *yaw = camera_angle_spring_003EC1A0(*yaw, ((CameraScriptedInitSwingUnk44 *)((CameraScriptedInitSwing *)swing)->unk_44)->unk_F8, yaw + 1, 0.00125f, 0.175f, 0.0f);
            } else {
                *yaw = camera_angle_spring_003EC1A0(*yaw, hero_data->angle, yaw + 1, 0.00125f, 0.175f, 0.0f);
            }
        }
    } else if (hero_data->unk_100 == 0x24) {
        if (swing->unk_40 == 1) {
            *yaw = camera_angle_spring_003EC1A0(*yaw, ((CameraScriptedInitSwingUnk44 *)((CameraScriptedInitSwing *)swing)->unk_44)->unk_F8, yaw + 1, 0.00125f, 0.175f, 0.0f);
        } else {
            *yaw = camera_angle_spring_003EC1A0(*yaw, hero_data->angle, yaw + 1, 0.00125f, 0.175f, 0.0f);
        }
    }
    swing->unk_30.x = fast_cos(*yaw);
    swing->unk_30.y = fast_sin(*yaw);
    *(s32 *)&swing->unk_30.z = 0;
    swing->unk_30.w = swing->unk_30.z;
    vec_set_length(&position, &swing->unk_30, -*follow);
    position.z = position.z + follow[4];
    vec_add_ba(&position, &position, &hero_data->unk_40);
    /* BUG: both branches do the same. */
    if (timer_tick_short(vars + 0x1E) != 0) {
        camera->position = position;
    } else {
        camera->position = position;
    }
}
/* localdecomp:end func_L01_003EC1A0 */

/* localdecomp:start func_L01_003EC650 */
extern struct CameraTransform camera_transform_003EC650[];
extern f32 fast_asin(f32);
extern f32 camera_angle_spring(void *, f32, f32, f32, f32, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_rotate_axis(void *, void *, void *, f32);

/* Turns the swing camera's matrix so that it pitches towards a point above the hero (eased in
   while he is in state 36), then re-squares the matrix against the player's up axis. */
void camera_swing_aim(struct CameraSwingRecord *camera)
{
    struct CameraSwingAimPlayerCamera *player_camera = (struct CameraSwingAimPlayerCamera *)&camera_transform_003EC650[camera->player];
    struct CameraScriptedRecord2 *vars = camera->unk_70;
    f32 *pitch_blend = (f32 *)(vars->unk_30);
    vu0_v4 target;
    vu0_v4 to_target;
    vu0_v4 axis;
    f32 angle;
    f32 turn;

    target = player_camera->target;
    player_camera = (struct CameraSwingAimPlayerCamera *)(player_camera->unk_150);
    target.z += vars->position.w;
    vec_sub_ba(&to_target, &target, &camera->position);
    vec_set_length(&to_target, &to_target, 1.0f);
    angle = 1.5707964f - fast_asin(vec3_dot(&to_target, camera));
    if (player_camera->unk_100 == 0x24) {
        *pitch_blend += 0.017f;
        if (1.0f < *pitch_blend) {
            *pitch_blend = 1.0f;
        }
        turn = angle * *pitch_blend;
    } else {
        turn = camera_angle_spring(pitch_blend, 0.0f, angle, 0.02f, 0.175f, 0.0f);
    }
    vec3_cross(&axis, &to_target, &camera->camera2);
    vec_rotate_axis(camera, &camera->camera2, &axis, turn);
    vec_set_length(&camera->camera2, camera, 1.0f);
    camera->camera = camera->camera2;
    vec3_cross(&camera->unk_10, camera, &camera_transform_003EC650[camera->player].unk_60 + 0x20);
    vec_set_length(&camera->unk_10, &camera->unk_10, 1.0f);
    vec3_cross(&camera->unk_20, &camera->unk_10, camera);
}
/* localdecomp:end func_L01_003EC650 */

/* localdecomp:start func_L01_003EC848 */
extern void camera_swing_aim_003EC848(void *);
extern void camera_swing_place_and_aim(void *);

extern void camera_swing_follow_003EC848();
/* Runs the two halves of the swing and grapple camera: placing it, then aiming it. */
void camera_swing_place_and_aim(void *camera) {
    camera_swing_follow_003EC848(camera);
    camera_swing_aim_003EC848(camera);
}
/* localdecomp:end func_L01_003EC848 */

LINKER_REMNANT("asm/levels", func_L01_003EC878);

/* localdecomp:start func_L01_003EC898 */
/* Activation condition of the swing and grapple camera (mode 7): always 0. */
s32 camera_swing_cond(void) {
    return 0;
}
/* localdecomp:end func_L01_003EC898 */

/* localdecomp:start func_L01_003EC8A0 */
extern u8 camera_transform_003EC8A0[];
extern void camera_swing_init(struct CameraSwingRecord *);
extern void camera_swing_place_and_aim_003EC8A0(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 unk_08;
} CameraScriptedInitSwingState;

typedef struct {
    /* 0x00 */ u8 pad_00[0x80];
    /* 0x80 */ s32 unk_80;
} CameraSwingRecordUnk70;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ vu0_q unk_20;
    /* 0x30 */ vu0_q unk_30;
} CameraFixedInsidePlayerCameraUnk54;



/* Per-frame update of the swing and grapple camera (mode 7): re-initializes it when the hero
   swings to a different anchor, then places and aims it and resolves camera collision. */
void camera_swing_update(struct CameraSwingRecord *camera) {
    struct CameraFixedInsidePlayerCamera *player_camera;
    struct CameraSwingHeroData2 *hero_data;
    CameraScriptedInitSwingState *swing_state;
    s32 ratchet_state;
    player_camera = (struct CameraFixedInsidePlayerCamera *)(camera_transform_003EC8A0 + camera->player * 1120);
    hero_data = player_camera->unk_150;
    swing_state = (u8 *)camera->unk_70 + 184;
    ratchet_state = hero_data->ratchet_state;
    if (ratchet_state == 43 || (u32)(ratchet_state - 35) < 3) {
        if (swing_state->unk_08 != hero_data->unk_138) {
            ((CameraFixedInsidePlayerCameraUnk54 *)player_camera->unk_54)->unk_30 = *(vu0_q *)&camera->position;
            *(vu0_q *)player_camera->unk_54 = *(vu0_q *)&camera->camera;
            ((CameraFixedInsidePlayerCameraUnk54 *)player_camera->unk_54)->unk_10 = *(vu0_q *)&camera->unk_10;
            ((CameraFixedInsidePlayerCameraUnk54 *)player_camera->unk_54)->unk_20 = *(vu0_q *)&camera->unk_20;
            camera_swing_init(camera);
            ((struct CameraTransform *)camera_transform_003EC8A0)[camera->player].unk_324 = 37;
        }
    }
    camera_swing_place_and_aim_003EC8A0(camera);
    camera_move_collide((void *)camera->player, &camera->position, 0.5f);
    ((CameraSwingRecordUnk70 *)camera->unk_70)->unk_80 = 0;
}
/* localdecomp:end func_L01_003EC8A0 */

/* localdecomp:start func_L01_003EC990 */
extern struct CameraTransform camera_transform[];

/* Per-frame check of the swing and grapple camera: when the requested camera mode is no longer
   this one (and the hero state is not 6), marks the camera as ending with state 3. */
void camera_swing_check(Obj_003EC990 *camera) {
    u8 *player_camera = (u8 *)camera_transform + camera->unk_94 * 0x460;
    Sub *hero_data = (Sub *)(player_camera + 0x150);
    if (hero_data->unk_FC != camera->mode && hero_data->unk_100 != 6) {
        camera->unk_7D = 0;
        camera->ending = 3;
    }
}
/* localdecomp:end func_L01_003EC990 */

/* localdecomp:start func_L01_003EC9E0 */
extern char * camera_instance_table __attribute__((section(".sdata")));
extern char *camera_instance_table __attribute__((section(".sdata")));

/* from rac2-decomp's func_L00_00429020, renamed */
void camera_flythrough_start(int record_index) {
    unsigned char *record;
    record = ((CameraScriptedInitCameraInstanceTableView *)(camera_instance_table + record_index * 0x20))->unk_1C;
    record[0x38] = 1;
    record[0x39] = 0;
}
/* localdecomp:end func_L01_003EC9E0 */

/* localdecomp:start func_L01_003ECA10 */
extern char *camera_instance_table;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ u8 *unk_1C;
} CameraScriptedInitCameraInstanceTable;

/* Returns 1 when a path camera's record has been initialized and is marked finished. */
int camera_flythrough_finished(int record_index) {
    unsigned char *record = ((CameraScriptedInitCameraInstanceTable *)(camera_instance_table + record_index * 32))->unk_1C;
    int result = 0;
    if (record[68]) {
        result = record[57] != 0;
    }
    return result;
}
/* localdecomp:end func_L01_003ECA10 */

LINKER_REMNANT("asm/levels", func_L01_003ECA40);

/* localdecomp:start func_L01_003ECA48 */
extern s32 level_current;
extern u8 progress_flags[][16];
extern u8 hero_position[];
extern u8 *map_path_table[];
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 point_in_cylinder(void *, s32);
extern s32 point_in_sphere(void *, s32);
extern s32 point_in_polygon_xy(void *, u8 *, s32);

/* Returns whether a path camera's trigger holds: never once its progress flag is set; otherwise
   the hero is inside its cuboid, cylinder, sphere or polygon, or (with none of these) the record
   was started and not finished. */
s32 camera_flythrough_trigger(struct CameraUpdate *camera) {
    struct CameraFlythroughTriggerRecord *record = (*(E_3EAB98 * *)&camera_instance_table)[camera->record_index].p;
    u8 *polygon;

    if (record->unk_A0 != -1) {
        if (progress_flags[level_current][record->unk_A0] & 0x80) {
            return 0;
        }
    }
    if (record->cuboid_index >= 0) {
        if (point_in_cuboid(hero_position, record->cuboid_index, 0)) {
            return 1;
        }
    } else if (record->unk_10 >= 0) {
        if (point_in_cylinder(hero_position, record->unk_10)) {
            return 1;
        }
    } else if (record->unk_08 >= 0) {
        if (point_in_sphere(hero_position, record->unk_08)) {
            return 1;
        }
    } else if (record->map_path_index >= 0) {
        polygon = map_path_table[record->map_path_index];
        if (point_in_polygon_xy(hero_position, polygon + 16, *(s32 *)polygon)) {
            return 1;
        }
    } else {
        if (record->unk_38 != 0 && record->unk_39 == 0) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003ECA48 */

/* localdecomp:start func_L01_003ECB58 */
extern s32 video_wide_buffer;
extern struct ScreenState screen_state;
__asm__(".extern D_L01_001DF71C, 4");
__asm__(".extern D_L01_001DF720, 4");
__asm__(".extern D_L01_001DF724, 4");
extern s32 D_L01_001DF71C;
extern s32 D_L01_001DF720;
extern s32 D_L01_001DF724;
extern void gs_alpha_blend_state_add(void);
extern void packet_set_gs_register(s32, unsigned long);
extern long fx_tex0(s32);
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
/* Draws the screen warp used by the cameras: the frame redrawn in four mirrored quarters, then
   an effect texture blended over the whole screen. */
void camera_screen_warp_draw(void) {
    long colour;
    long frame_tex;

    gs_alpha_blend_state_add();
    if (video_wide_buffer) {
        D_L01_001DF724 = -1;
        D_L01_001DF71C = 0xEC;
        D_L01_001DF720 = 0xF0;
    }
    packet_set_gs_register(0x47, 0x513F1);
    packet_set_gs_register(0x42, 0x800000006A);
    frame_tex = fx_tex0(0x42);
    colour = 0x6E7F7F7F;
    fx_screen_rect_textured(0, 0, (s32)(screen_state.width * 0.5f), (s32)(screen_state.height * 0.5f), 0, 0, 0xFF, 0xFF, colour, frame_tex);
    fx_screen_rect_textured(screen_state.width, 0, -(s32)(screen_state.width * 0.5f), (s32)(screen_state.height * 0.5f), 0, 0, 0xFF, 0xFF, colour, frame_tex);
    fx_screen_rect_textured(0, screen_state.height, (s32)(screen_state.width * 0.5f), -(s32)(screen_state.height * 0.5f), 0, 0, 0xFF, 0xFF, colour, frame_tex);
    fx_screen_rect_textured(screen_state.width, screen_state.height, -(s32)(screen_state.width * 0.5f), -(s32)(screen_state.height * 0.5f), 0, 0, 0xFF, 0xFF, colour, frame_tex);
    packet_set_gs_register(0x42, 0x800000006A);
    packet_set_gs_register(0x42, 0x8000000054);
    fx_screen_rect_textured(0, 0, screen_state.width, screen_state.height, 10, 8, D_L01_001DF71C, D_L01_001DF720, 0x7F6F6F6F, fx_tex0(D_L01_001DF724));
}
/* localdecomp:end func_L01_003ECB58 */

/* localdecomp:start func_L01_003ECDD0 */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 d;
} CameraSplinePoint;
typedef struct {
    u8 pad0[0x20];
    s32 path_index;
    s32 path_index2;
    u8 pad28[0x38 - 0x28];
    u8 unk_38;
    u8 pad39;
    s16 duration;
    f32 unk_3C;
    u8 pad40[1];
    u8 unk_41;
    u8 pad42[2];
    u8 unk_44;
    u8 pad45;
    s16 unk_46;
    s32 unk_48;
    u8 pad4C[0x60 - 0x4C];
    f32 fov_keys[8];
    s32 fov_key_points[8];
} CameraFlythroughRecord;
typedef struct {
    u8 pad0[0x70];
    u8 *unk_70;
    u8 pad74[0x84 - 0x74];
    s16 unk_84;
    u8 pad86[0x94 - 0x86];
    s32 camera_transform_index;
} CameraFlythroughCamera;

extern struct MapPathTable *map_path_table_003ECDD0[];
extern struct CameraTransform camera_transform_003ECDD0[];
extern struct FogFlashViewSettings fog_flash_view_settings;
extern u8 camera_flythrough_active_003ECDD0;
extern f32 vec_distance(void *, void *);
extern void hero_change_state(s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ f32 unk_30;
} CameraScriptedInitData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ vu0_q unk_20;
    /* 0x30 */ vu0_q position;
} CameraScriptedInitCamera;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ f32 unk_1C;
} CameraScriptedInitLookPath;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ f32 unk_1C;
} CameraScriptedInitCameraPath;


/* Init for the path flythrough camera (mode 0x13): collects field-of-view keys from the camera
   path's points, stores each segment's length in the point's fourth word, works out the speed
   from the duration, copies the game camera's pose and puts the hero into state 0x74 unless the
   record says not to. */
void camera_flythrough_init(CameraFlythroughCamera *camera)
{
    CameraFlythroughRecord *record;
    CameraFlythroughMotion *motion;
    struct MapPathTable *camera_path;
    struct MapPathTable *look_path;
    s32 i;
    s32 j;
    s32 k;
    s32 key_count;
    s32 duration;
    s32 x;
    f32 d;
    f32 f;
    CameraScriptedInitData *b;

    record = ((CameraFlythroughRecord *)((CameraScriptedInitCameraInstanceTable *)(camera_instance_table + camera->unk_84 * 32))->unk_1C);
    record->unk_38 = 1;
    motion = (CameraFlythroughMotion *)(camera->unk_70 + 0x40);
    motion->unk_00 = 0;
    motion->unk_04 = 0;
    motion->unk_08 = 0;
    motion->unk_0C = 0;
    motion->unk_10 = 0;
    motion->unk_14 = 0;
    if (record->unk_48 != 0 || record->unk_46 != -1) {
        x = record->unk_46;
        motion->unk_16 = (((x == -1 || record->unk_48 < x) ? record->unk_48 : x) * 5 + 2) / 6;
    } else {
        motion->unk_16 = (record->duration * 5 + 2) / 6;
    }
    b = camera->unk_70 + 0x58;
    for (j = 0; j < 8; j++) {
        record->fov_keys[j] = 0;
        record->fov_key_points[j] = -1;
    }
    key_count = 0;
    f = fast_atan2(1.0f, fog_flash_view_settings.unk_B0);
    b->unk_30 = f + f;
    if (record->unk_44 == 0) {
        if (record->path_index >= 0) {
            camera_path = map_path_table_003ECDD0[record->path_index];
            for (i = 0; i < camera_path->count; i++) {
                f = ((CameraScriptedInitCameraPath *)((u8 *)camera_path + (i << 4)))->unk_1C;
                if (f > 0.0f) {
                    record->fov_keys[key_count] = f;
                    /* A key above 180 degrees means the field of view in use now. */
                    if (f > 180.0f) {
                        record->fov_keys[key_count] = b->unk_30 * 57.295776f;
                    }
                    record->fov_key_points[key_count] = i;
                    key_count++;
                }
                d = vec_distance(&((CameraSplinePoint *)&camera_path->pts)[i], &((CameraSplinePoint *)&camera_path->pts)[(i + 1) % camera_path->count]);
                ((CameraScriptedInitCameraPath *)((u8 *)camera_path + (i << 4)))->unk_1C = d;
                if (i < camera_path->count - 1) {
                    motion->unk_08 += d;
                }
            }
        }
        camera_flythrough_active_003ECDD0 = 1;
    }
    duration = record->duration;
    if (duration > 0) {
        record->unk_3C = motion->unk_08 / (f32)((duration * 5 + 2) / 6) * 60.0f;
    }
    if (record->path_index2 >= 0) {
        look_path = map_path_table_003ECDD0[record->path_index2];
        for (k = 0; k < look_path->count; k++) {
            d = vec_distance(&((CameraSplinePoint *)&look_path->pts)[k], &((CameraSplinePoint *)&look_path->pts)[(k + 1) % look_path->count]);
            ((CameraScriptedInitLookPath *)((u8 *)look_path + (k << 4)))->unk_1C = d;
            if (k < look_path->count - 1) {
                motion->unk_0C += d;
            }
        }
    }
    {
        struct ClassL01_003eaf20Record *s = camera->unk_70;

        qzero(&s->unk_10);
        s->unk_00 = 0.03f;
        s->unk_04 = 0.2f;
    }
    {
        struct ClassL01_003eaf20Record *s = camera->unk_70;

        qzero(&s->unk_30);
        s->unk_24 = 0.2f;
        s->unk_20 = 0.03f;
    }
    {
        struct CameraTransform *e = &camera_transform_003ECDD0[camera->camera_transform_index];

        ((CameraScriptedInitCamera *)camera)->position = e->unk_54->position;
        *(vu0_q *)camera->pad0 = *(vu0_q *)&e->unk_54->pos;
        ((CameraScriptedInitCamera *)camera)->unk_10 = e->unk_54->unk_10;
        ((CameraScriptedInitCamera *)camera)->unk_20 = e->unk_54->unk_20;
    }
    if (record->unk_41 == 0) {
        hero_change_state(0x74, 1);
    }
    record->unk_44 = 1;
}
/* localdecomp:end func_L01_003ECDD0 */

/* localdecomp:start func_L01_003ED1F8 */
extern s32 D_L01_001DFD38;
extern f32 screen_fade_level;
__asm__(".extern D_L01_001DF950, 16");
extern s32 D_L01_001DF95C;
extern char *moby_array;
extern u8 camera_matrix[];
extern f32 camera_half_fov_tangent[];
extern u8 hero_gravity_down[];
extern void view_projection_setup();
extern void camera_screen_warp_draw(void);
extern void vec_scale(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 cosine_ease(f32, f32, f32);
extern s32 game_mode_push(s32, s32, s32, s32, s32);
extern void camera_flythrough_start(s32);
extern void screen_fade_in_start(s32, f32);
extern void camera_timed_effect_start(s32, s32, f32, f32);
extern void frame_draw_callback_add(void *, void *);
extern s32 (**class_vtable_get(s32, s32, s32))(void *);
extern s32 spline_advance(void *, void *, s32 *, f32 *, s32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ f32 unk_1C;
} CameraScriptedInitPath;


/* Per-frame update of the path flythrough camera (mode 0x13): fades in, moves along the camera
   path while aiming at a moby or a second path and blending the field of view between keys, then
   fades out and restores the view. Motion states: 0 fade in, 1 following, 2 fade out, 3 done, 5
   and 6 timed waits. */
void camera_flythrough_update(struct CameraUpdate *camera) {
    f32 va[4] __attribute__((aligned(16)));
    f32 v1[4] __attribute__((aligned(16)));
    f32 v2[4] __attribute__((aligned(16)));
    f32 v3[4] __attribute__((aligned(16)));
    s32 ia;
    f32 ib;
    char *camera_vars;
    struct CameraFlythroughMotion2 *motion;
    CamK *saved;
    struct CameraFlythroughRecord3 *record;
    char *path;

    camera_vars = camera->follow_block;
    motion = (struct CameraFlythroughMotion2 *)(camera_vars + 0x40);
    saved = (CamK *)(camera_vars + 0x58);
    record = (struct CameraFlythroughRecord3 *)((CameraScriptedInitCameraInstanceTable *)(camera_instance_table + camera->record_index * 0x20))->unk_1C;
    D_L01_001DFD38 = 1;

    if (*(s16 *)&motion->unk_14 == 0) {
        char *start_point;
        char *look_point;
        char *position;
        char *target_moby;
        f32 *look_offset;
        if (record->unk_50[4] == 0) {
            screen_fade_level += 0.05f;
        }
        if (1.0f <= screen_fade_level || record->unk_50[4] != 0) {
            start_point = map_path_table[record->map_path_index];
            look_point = map_path_table[record->map_path_index2];
            position = &camera->position;
            screen_fade_level = 1.0f;
            start_point = start_point + 0x10;
            D_L01_001DF95C = record->unk_50[6] == 0;
            motion->unk_14 = 1;
            *(vu0_q *)position = *(vu0_q *)start_point;
            if (record->moby_index >= 0) {
                target_moby = moby_array + (record->moby_index << 8);
                look_offset = (f32 *)(record->unk_2C);
                v1[0] = look_offset[0];
                v1[1] = look_offset[1];
                v1[2] = look_offset[2];
                v1[3] = 0.0f;
                vec_rotate_by_matrix(v1, v1, camera_matrix + camera->player * 0x460);
                vec_add_ba(v2, target_moby + 0x10, v1);
                vec_sub_ab(va, v2, position);
            } else {
                vec_sub_ab(va, look_point + 0x10, position);
            }
            vec_scale(v1, hero_gravity_down, -1.0f);
            vec_set_length(camera, va, 1.0f);
            vec3_cross(camera->unk_10, camera, v1);
            vec_set_length(camera->unk_10, camera->unk_10, 1.0f);
            vec3_cross(camera->unk_20, camera->unk_10, camera);
        }
        return;
    }
    if (motion->unk_14 == 2) {
        f32 x;
        f32 sine;
        f32 cosine;
        if (record->unk_50[5] == 0) {
            screen_fade_level += 0.05f;
        }
        if (1.0f <= screen_fade_level || record->unk_50[5] != 0) {
            if (record->unk_50[5] == 0) {
                screen_fade_level = 1.0f;
            }
            motion->unk_14 = 3;
            x = saved->vals[8] * 0.5f;
            sine = fast_sin(x);
            cosine = fast_cos(x);
            camera_half_fov_tangent[0] = sine / cosine;
            view_projection_setup();
            record->unk_2C[13] = 1;
            *(s16 *)&camera->ending = 4;
            if (record->unk_40[1] == 0) {
                hero_change_state(0, 1);
            }
            if (record->unk_46 != -1) {
                game_mode_push(0, 2, 0, 0, 0);
            }
            camera_flythrough_active_003ECDD0 = 0;
            if (record->record_index != -1) {
                camera_flythrough_start(record->record_index);
            } else {
                if (record->unk_50[5] == 0) {
                    screen_fade_in_start(0, 12.0f);
                }
                D_L01_001DF95C = 0;
            }
            if (record->unk_50[5] != 0 && record->unk_58 != 0) {
                camera_timed_effect_start(0, 1, 3.0f, 10.0f);
            }
        }
        if (record->unk_40[5] != 0) {
            frame_draw_callback_add(camera_screen_warp_draw, 0);
        }
        if (record->unk_40[0] == 0) {
            return;
        }
    } else if (motion->unk_14 == 3) {
        return;
    } else if (motion->unk_14 == 1) {
        if (record->unk_50[4] == 0) {
            screen_fade_level -= 0.05f;
        }
        if (screen_fade_level < 0.0f) {
            screen_fade_level = 0.0f;
        }
        if (record->unk_48 != 0 || record->unk_46 != -1) {
            motion->unk_14 = (record->unk_46 == -1 || record->unk_48 < record->unk_46) ? 5 : 6;
        }
    } else if (motion->unk_14 == 5) {
        if (record->unk_50[4] == 0) {
            screen_fade_level -= 0.05f;
        }
        if (screen_fade_level < 0.0f) {
            screen_fade_level = 0.0f;
        }
        if (timer_tick_short(&motion->timer) != 0) {
            if (record->unk_46 == -1 || record->unk_46 < record->unk_48) {
                motion->unk_14 = 4;
                motion->timer = (record->timer * 5 + 2) / 6;
            } else {
                motion->unk_14 = 6;
                motion->timer = ((record->unk_46 - record->unk_48) * 5 + 2) / 6;
            }
        }
        if (record->unk_40[5] != 0) {
            frame_draw_callback_add(camera_screen_warp_draw, 0);
        }
        if (record->moby_index2 != -1) {
            struct Moby *target = (struct Moby *)(moby_array + (record->moby_index2 << 8));
            s32 (**cb)(void *) = class_vtable_get(target->oclass, 0, 4);
            if (cb != 0) {
                (*cb)(target);
            }
        }
        return;
    } else if (motion->unk_14 == 6) {
        if (record->unk_50[4] == 0) {
            screen_fade_level -= 0.05f;
        }
        if (screen_fade_level < 0.0f) {
            screen_fade_level = 0.0f;
        }
        if (timer_tick_short(&motion->timer) != 0) {
            camera_timed_effect_start(0, 1, 3.0f, 10.0f);
            game_mode_push(4, 2, 0xC, 0, 0);
            if (record->unk_48 < record->unk_46) {
                motion->unk_14 = 4;
                motion->timer = (record->timer * 5 + 2) / 6;
            } else {
                motion->unk_14 = 5;
                motion->timer = ((record->unk_48 - record->unk_46) * 5 + 2) / 6;
            }
        }
        if (record->unk_40[5] != 0) {
            frame_draw_callback_add(camera_screen_warp_draw, 0);
        }
        if (record->unk_46 < record->unk_48) {
            if (record->moby_index2 != -1) {
                struct Moby *target = (struct Moby *)(moby_array + (record->moby_index2 << 8));
                s32 (**cb)(void *) = class_vtable_get(target->oclass, 0, 4);
                if (cb != 0) {
                    (*cb)(target);
                }
            }
            return;
        }
    }

    {
        f32 d;
        f32 travelled;
        s32 finished;
        s32 i;
        CameraFlythroughFovKeys *keys;

        path = map_path_table[record->map_path_index];
        *(vu0_q *)va = *(vu0_q *)&camera->position;
        finished = spline_advance(path, &camera->position, (s32 *)motion, (f32 *)&motion->offset, 0, record->unk_3C * 0.020000001f);
        if (motion->timer != 0) {
            if (timer_tick_short(&motion->timer) != 0) {
                finished = 1;
            } else if (record->unk_40[0] != 0) {
                s16 s = motion->timer;
                if (s < (20 * 5 + 2) / 6) {
                    finished = 1;
                }
            }
        }
        if (record->unk_2C[13] != 0) {
            finished = 1;
        }
        if (finished != 0) {
            motion->unk_14 = 2;
            if (record->unk_40[0] == 0) {
                return;
            }
        }
        keys = (CameraFlythroughFovKeys *)record;
        i = 0;
        while (i < 7 && keys->ids[i] >= 0 && keys->ids[i + 1] >= 0) {
            if (*(s32 *)motion >= keys->ids[i] && *(s32 *)motion < keys->ids[i + 1]) {
                f32 sum = 0.0f;
                f32 fv = motion->offset;
                f32 total;
                f32 r;
                f32 m;
                f32 sine;
                f32 cosine;
                s32 j;
                s32 j2;
                for (j = keys->ids[i]; j < *(s32 *)motion; j++) {
                    sum = sum + ((CameraScriptedInitPath *)(path + j * 16))->unk_1C;
                }
                total = sum;
                sum = sum + fv;
                for (j2 = *(s32 *)motion; j2 < keys->ids[i + 1]; j2++) {
                    total = total + ((CameraScriptedInitPath *)(path + j2 * 16))->unk_1C;
                }
                r = cosine_ease(keys->vals[i], keys->vals[i + 1], sum / total);
                m = r * 0.017453292f;
                m = m * 0.5f;
                sine = fast_sin(m);
                cosine = fast_cos(m);
                fog_flash_view_settings.unk_B0 = sine / cosine;
                view_projection_setup();
            }
            i++;
        }
        d = vec_distance(va, &camera->position);
        travelled = motion->travelled + d;
        motion->travelled = travelled;
        if (record->moby_index >= 0) {
            char *target_moby = moby_array + (record->moby_index << 8);
            f32 *look_offset = (f32 *)(record->unk_2C);
            v2[0] = look_offset[0];
            v2[1] = look_offset[1];
            v2[2] = look_offset[2];
            v2[3] = 0.0f;
            vec_rotate_by_matrix(v2, v2, camera_matrix + camera->player * 0x460);
            vec_add_ba(v3, target_moby + 0x10, v2);
            vec_sub_ab(v1, v3, &camera->position);
        } else {
            char *h;
            d = (travelled / motion->unk_08) * motion->unk_0C;
            h = map_path_table[record->map_path_index2];
            ia = 0;
            ib = 0.0f;
            spline_advance(h, v2, &ia, &ib, 0, d);
            vec_sub_ab(v1, v2, &camera->position);
        }
        vec_scale(v2, hero_gravity_down, -1.0f);
        vec_set_length(camera, v1, 1.0f);
        vec3_cross(camera->unk_10, camera, v2);
        vec_set_length(camera->unk_10, camera->unk_10, 1.0f);
        vec3_cross(camera->unk_20, camera->unk_10, camera);
    }
    if (record->unk_40[5] != 0) {
        frame_draw_callback_add(camera_screen_warp_draw, 0);
    }
    if (record->moby_index2 != -1) {
        struct Moby *target = (struct Moby *)(moby_array + (record->moby_index2 << 8));
        s32 (**cb)(void *) = class_vtable_get(target->oclass, 0, 4);
        if (cb != 0) {
            (*cb)(target);
        }
    }
}
/* localdecomp:end func_L01_003ED1F8 */

/* localdecomp:start func_L01_003EDC90 */
extern s32 camera_flythrough_trigger(struct CameraUpdate *m);
extern s32 hero_state_type[];
extern s32 hero_state[];
/* Activation condition of the path flythrough camera: -1 once finished, 1 while already started
   and not yet current, otherwise 1 only if it does not lose to the current camera's priority,
   its trigger holds and the hero's state and state type match the record. */
s32 camera_flythrough_cond(Obj *camera, Obj *current_camera) {
    CameraScriptedInitInfo *record;
    record = (*(Ent * *)&camera_instance_table)[camera->record_index].info;
    if (record->finished != 0) {
        return -1;
    }
    if (record->started != 0 && current_camera->mode != 19) {
        return 1;
    }
    if (current_camera != 0 && current_camera->ending == 0) {
        if (current_camera->priority >= camera->priority || current_camera->mode == 32) {
            if (current_camera->mode != 32) {
                return 0;
            }
        }
    }
    if (((s32 (*)(Obj *))camera_flythrough_trigger)(camera) == 0) {
        return 0;
    }
    if (record->state_type >= 0 && hero_state_type[0] != record->state_type) {
        return 0;
    }
    if (record->state >= 0 && hero_state[0] != record->state) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L01_003EDC90 */

/* localdecomp:start func_L01_003EDD80 */
/* from rac2-decomp's func_001203C0, renamed */
void camera_flythrough_check(void) {
}
/* localdecomp:end func_L01_003EDD80 */

/* localdecomp:start func_L01_003EDD88 */
extern char *level_cuboids_l01;
extern f32 vec_distance_xy(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
} CameraScriptedInitRot;

typedef struct {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ f32 unk_34;
} CameraScriptedInitMove;


/*
 * Returns 1 when the fixed-point camera should hold: the follow camera is current, the hero and
 * the other conditions in the record allow it and he is inside its cuboid, cylinder or sphere.
 * When he is outside all of them it sets the record's flag.
 */
s32 camera_fixed_inside(struct Moby *camera) {
    struct CameraFixedInsidePlayerCamera *player_camera = (struct CameraFixedInsidePlayerCamera *)&camera_transform[*(s32 *)&camera->prev_state];
    struct CameraFixedInsideHeroData *hero_data = player_camera->unk_150;
    struct CameraUpdate *follow_camera = player_camera->follow_camera;
    u8 *follow_vars = follow_camera->follow_block;
    CameraScriptedInitMove *move = follow_vars + 0x180;
    CameraScriptedInitRot *rot = follow_vars + 0x1E0;
    struct CameraFixedInsideRecord *record;
    u32 mode;
    s32 result;

    record = ((CameraScriptedInitCameraInstanceTable *)(camera_instance_table + *(s16 *)&camera->bsphere_class.y * 32))->unk_1C;
    if (follow_camera->class != 0) {
        goto out;
    }
    mode = hero_data->unk_12B == 1 || hero_data->unk_12B == 2;
    if (record->unk_4A && !mode) goto out;
    if (record->unk_48 && mode) goto out;
    if (record->unk_34) {
        if (fabs_asm(move->unk_34) > 0.01f) goto out;
        if (fabs_asm(rot->unk_08) > 0.01f) goto out;
    }
    if ((u32)(hero_data->unk_100 - 0x66) >= 2 && hero_data->unk_110 > 0.020000001f) {
    out:
        return 0;
    }
    {
        if (record->cuboid_index >= 0) {
            if (hero_data->unk_100 == 0x66 && vec_distance_xy(&hero_data->point,level_cuboids_l01 + record->cuboid_index * 128 + 0x30) < 3.0f) return 1;
            if (point_in_cuboid(&hero_data->point,record->cuboid_index, 0)) return 1;
        }
        if (record->cuboid_index3 >= 0) {
            if (hero_data->unk_100 == 0x66 && vec_distance_xy(&hero_data->point,level_cuboids_l01 + record->cuboid_index3 * 128 + 0x30) < 3.0f) return 1;
            if (point_in_cylinder(&hero_data->point,record->cuboid_index3)) return 1;
        }
        if (record->cuboid_index2 >= 0) {
            if (hero_data->unk_100 == 0x66 && vec_distance_xy(&hero_data->point,level_cuboids_l01 + record->cuboid_index2 * 128 + 0x30) < 3.0f) return 1;
            if (point_in_sphere(&hero_data->point,record->cuboid_index2)) return 1;
        }
        result = 0;
        record->unk_26 = 1;
        return result;
    }
}
/* localdecomp:end func_L01_003EDD88 */

/* localdecomp:start func_L01_003EDFF0 */
#include "vu0.h"


extern struct CameraTransform camera_transform_003EDFF0[];
extern struct CameraInstanceTable *camera_instance_table_003EDFF0;


__asm__(".extern D_001D52FC, 16");
extern struct Pad *hero_pad;
extern s32 game_mode_frames_003EDFF0;
extern CameraFixedTrackView *camera_instance_table_003EDFF0_gp __attribute__((section(".sdata")));
extern struct Hero hero_003EDFF0;
extern u8 D_001A4C00_003EDFF0[];
extern u8 fps_cam[];
extern void fps_cam_reset(void *, void *, f32, f32);
extern s32 camera_fixed_inside(struct Moby *);
extern s32 camera_follow_claim(struct Moby *);
extern s32 camera_follow_release(struct Moby *);
extern s32 pad_button_for(s32, s32);
extern f32 angle_between(f32, f32);
extern f32 angle_sub(f32, f32);
extern void camera_set_distance(s32, s32, f32, f32);
extern void camera_no_push_back(s32);
extern void camera_set_height(s32, f32, f32);
extern void camera_set_look_height(s32, s32, f32, f32);
extern void camera_set_tilt(s32, f32);
extern void camera_set_arm_drag(s32, s32);
extern void camera_set_extra_yaw(s32, f32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xD0];
    /* 0xD0 */ f32 height;
} CameraScriptedInitS60;


/* Holds the camera at the fixed point of its record and sets the follow camera's distance,
   height, look height and yaw from the hero's position. It lets go when the hero leaves the
   volume or asks for the first-person view. */
void camera_fixed_track(struct Moby *camera)
{
    struct CameraFixedInsidePlayerCamera *player_camera = (struct CameraFixedInsidePlayerCamera *)((s32)camera_transform_003EDFF0 + *(s32 *)&camera->prev_state * 0x460);
    CameraFixedRecord *record = (CameraFixedRecord *)camera_instance_table_003EDFF0[*(s16 *)&camera->bsphere_class.y].params;
    struct ClassL01_003edff0HeroData *hero_data = player_camera->unk_150;
    s32 frames_held;
    vu0_v4 v0;
    vu0_v4 to_point;
    vu0_v4 along_up;
    vu0_v4 across_up;
    vu0_q q1, q2, q3;

    if (!camera_fixed_inside(camera)) {
        u8 *p;
        struct ClassL01_003ec0b0Record2 *c;

        if (record->unk_20 != 0) {
            record->unk_26 = 1;
        }
        record->unk_20 = 0;
        camera_follow_release(camera);
        p = D_001A4C00_003EDFF0;
        c = p - 0x20;
        vec_set_length(&v0, p, c->unk_16CC);
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(v0));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&c->unk_80));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
        __asm__("sqc2 %1, %0" : "=m"(v0) : "j"(q2));
        fps_cam_reset(p + 0x1520, &v0, c->yaw, 0.0f);
        return;
    }
    if (camera_follow_claim(camera) <= 0) {
        if (record->unk_20 != 0) {
            record->unk_26 = 1;
        }
        record->unk_20 = 0;
        return;
    }
    if ((hero_pad->held & pad_button_for(4, 0)) && game_mode_frames_003EDFF0 >= 11) {
        u8 *q;

        if (record->unk_20 != 0) {
            record->unk_26 = 1;
        }
        record->unk_20 = 0;
        camera_follow_release(camera);
        q = fps_cam;
        fps_cam_reset(q, q - 0x14C0, *(f32 *)(q - 0x14A8), 0.0f);
        return;
    }

    if (record->unk_20 < 2) {
        f32 bearing;
        f32 height_along_up;
        f32 t;
        struct CameraUpdate *follow_camera;
        struct ClassL01_003ec0b0FollowVars *follow_vars;
        struct CameraFixedTrackS180 *s180;
        struct ClassL01_003ec0b0Record *s20;
        CameraScriptedInitS60 *s60;
        struct CameraFixedTrackS180 *s210;

        if (record->unk_2C == 0.0f && record->angle == 0.0f) {
            CameraFixedTrackView *tbl = camera_instance_table_003EDFF0_gp;
            record->unk_2C = tbl[*(s16 *)&camera->bsphere_class.y].unk_14;
            record->angle = tbl[*(s16 *)&camera->bsphere_class.y].angle;
        }
        bearing = fast_atan2(hero_data->unk_40.x - ((CameraFixedTrackView *)camera_instance_table_003EDFF0)[*(s16 *)&camera->bsphere_class.y].unk_00,
                            hero_data->unk_40.y - ((CameraFixedTrackView *)camera_instance_table_003EDFF0)[*(s16 *)&camera->bsphere_class.y].unk_04);
        if (angle_between(record->angle, bearing) > 0.034906585f) {
            record->angle2 = angle_sub(record->angle, bearing);
        }
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&hero_data->unk_40));
        v0.x = ((CameraFixedTrackView *)camera_instance_table_003EDFF0)[*(s16 *)&camera->bsphere_class.y].unk_00;
        v0.y = ((CameraFixedTrackView *)camera_instance_table_003EDFF0)[*(s16 *)&camera->bsphere_class.y].unk_04;
        v0.z = ((CameraFixedTrackView *)camera_instance_table_003EDFF0)[*(s16 *)&camera->bsphere_class.y].unk_08;
        v0.w = 0.0f;
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(v0));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(to_point) : "j"(q3));
        height_along_up = vec3_dot(&to_point, (&hero_data->unk_80));
        vec_scale(&along_up, (&hero_data->unk_80), height_along_up);
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(to_point));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(along_up));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(across_up) : "j"(q3));
        record->unk_38 = vec_length(&across_up);
        record->height = -height_along_up;
        t = record->unk_2C;
        if (__builtin_fabsf(t) == 1.5707964f) {
            record->height2 = 0.0f;
        } else {
            f32 tn = fast_sin(t) / fast_cos(t);
            record->height2 = record->height - record->unk_38 * tn;
        }

        follow_camera = player_camera->follow_camera;
        *(vu0_v4 *)&follow_camera->position = v0;
        follow_vars = follow_camera->follow_block;
        s180 = (struct CameraFixedTrackS180 *)&follow_vars->unk_180;
        s20 = &follow_vars->unk_10[16];
        s60 = &follow_vars->unk_60;
        s210 = (struct CameraFixedTrackS180 *)&follow_vars->unk_1A0[112];
        s180->unk_2C = record->unk_38;
        s180->height = record->height;
        s20->angle = record->angle2;
        s60->height = record->height2;
        vec_scale(&along_up, (&hero_data->unk_80), -s180->height);
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(along_up));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&hero_data->unk_40));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&follow_vars->unk_B0) : "j"(q3));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&follow_vars->unk_B0));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(v0));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&follow_vars->unk_180) : "j"(q3));
        *(vu0_v4 *)&follow_vars->unk_190 = *(vu0_v4 *)&follow_vars->unk_180;
        vec_scale(&along_up, (&hero_data->unk_80), -s60->height);
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&hero_data->unk_40));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(along_up));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&follow_vars->unk_A0) : "j"(q3));
        *(vu0_v4 *)&follow_vars->unk_110 = *(vu0_v4 *)&follow_vars->unk_A0;
        *(vu0_v4 *)&follow_vars->unk_C0 = *(vu0_v4 *)&follow_vars->unk_60 = *(vu0_v4 *)&hero_data->unk_40;
        *(vu0_v4 *)&follow_vars->unk_00 = *(vu0_v4 *)&follow_camera->position;
        *(vu0_v4 *)&follow_vars->unk_230 = *(vu0_v4 *)&follow_camera->position;
        s210->height = 0.0f;
        s20->unk_14 = 0.0f;
        s20->height = s60->height;
        s20->height2 = s180->height;
        s20->unk_02 = 0;
        s20->unk_18 = s20->unk_14;
        s20->unk_10 = s20->unk_14;
        s20->unk_0C = s20->unk_14;
    }

    frames_held = record->unk_20 + 1;
    record->unk_20 = frames_held;
    if (frames_held >= 0xA8) {
        record->unk_20 = 0xA7;
    }
    if (record->unk_38 != 0.0f) {
        camera_set_distance(*(s32 *)&camera->prev_state, 0, record->unk_38, 0.003f);
        camera_no_push_back(*(s32 *)&camera->prev_state);
    }
    if (record->height != 0.0f) {
        camera_set_height(*(s32 *)&camera->prev_state, record->height, 0.003f);
    }
    if (record->height2 != 0.0f) {
        camera_set_look_height(*(s32 *)&camera->prev_state, 0, record->height2, 0.005f);
    }
    if (record->unk_28 != 0.0f) {
        camera_set_tilt(*(s32 *)&camera->prev_state, record->unk_28 * 0.017453292f);
    }
    if (record->unk_24 == 0) {
        camera_set_arm_drag(*(s32 *)&camera->prev_state, 0);
    }
    if (record->angle2 != 0.0f) {
        camera_set_extra_yaw(*(s32 *)&camera->prev_state, record->angle2, 60.0f, 60.0f);
    }
    hero_003EDFF0.look_lockout = 10;
}
/* localdecomp:end func_L01_003EDFF0 */

/* localdecomp:start func_L01_003EE568 */
extern s32 level_current_veldin;
extern s32 game_mode_current;
extern s32 game_mode_in_cutscene(void);
extern void camera_fixed_track(struct Moby *);
/* Activation condition slot of the fixed-point camera (mode 0x17): runs the fixed camera while
   its record allows and always returns 0, so the mode never takes over. */
s32 camera_fixed_update(struct CameraUpdate *camera) {
    struct CameraFixedRecord2 *record;
    record = ((CameraScriptedInitCameraInstanceTable *)(camera_instance_table + camera->record_index * 32))->unk_1C;
    if (record->unk_26 != 0) {
        if (level_current_veldin != 28)
            return 0;
        if (game_mode_in_cutscene() != 0)
            record->unk_26 = 0;
        return 0;
    }
    if (game_mode_current != 0) {
        if (camera_fixed_inside(camera) != 0) {
            record->unk_26 = 0;
            record->unk_20 = 0;
            return 0;
        }
    }
    if (level_current_veldin == 28 && game_mode_in_cutscene() != 0)
        return 0;
    camera_fixed_track(camera);
    return 0;
}
/* localdecomp:end func_L01_003EE568 */

/* localdecomp:start func_L01_003EE638 */
/* from rac2-decomp's func_001203C0, renamed */
void camera_fixed_init(void) {
}
/* localdecomp:end func_L01_003EE638 */

/* localdecomp:start func_L01_003EE640 */
/* from rac2-decomp's func_001203C0, renamed */
void camera_fixed_update_noop(void) {
}
/* localdecomp:end func_L01_003EE640 */

/* localdecomp:start func_L01_003EE648 */
/* from rac2-decomp's func_001203C0, renamed */
void camera_fixed_check(void) {
}
/* localdecomp:end func_L01_003EE648 */

/* localdecomp:start func_L01_003EE650 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ u8 *unk_1C;
} CameraInstanceTableEntry;


/* from rac2-decomp's func_L00_0042A500, renamed */
void camera_fixed_reset(int record_index)
{
    struct CameraFixedResetRecord *record = ((CameraInstanceTableEntry *)camera_instance_table)[record_index].unk_1C;
    record->unk_26 = 0;
    record->unk_20 = 0;
}
/* localdecomp:end func_L01_003EE650 */

/* localdecomp:start func_L01_003EE670 */


extern void copy_memory_aligned(struct CameraHeroViewRecord *, void *, s32);

/* Init for the hero view camera (mode 0x20): takes the free-look camera's position and matrix
   and sets both blend rates to 0.075. */
void camera_hero_view_init(struct CameraHeroViewRecord *camera)
{
    struct CameraTransform *player_camera = &camera_transform[camera->camera_transform_index];

    *(vu0_q *)&camera->unk_30 = player_camera->look_position;
    copy_memory_aligned(camera, player_camera->look_matrix, 48);
    camera->unk_7E = 0;
    player_camera->unk_2A3 = 0;
    camera_transform[camera->camera_transform_index].unk_2C8 = 0.075f;
    camera_transform[camera->camera_transform_index].unk_2B8 = 0.075f;
}
/* localdecomp:end func_L01_003EE670 */

/* localdecomp:start func_L01_003EE708 */
extern u8 camera_transform_003EE708[];

typedef struct {
    /* 0x00 */ u8 pad_00[0xFC];
    /* 0xFC */ s32 unk_FC;
} CameraScriptedInitHeroData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x86];
    /* 0x86 */ s16 unk_86;
} CameraScriptedInitCurrentCamera;


/* Activation condition of the hero view camera (mode 0x20): 1 when that mode is requested, the
   current camera is the follow camera, the game is in normal play and the no-look timer has run
   out. */
s32 camera_hero_view_cond(struct CameraUpdate *camera, CameraScriptedInitCurrentCamera *current_camera) {
    u8 *player_camera;
    CameraScriptedInitHeroData *hero_data;
    player_camera = camera_transform_003EE708 + camera->player * 1120;
    hero_data = player_camera + 336;
    if (game_mode_current == 0 && hero_data->unk_FC == 32 && current_camera->unk_86 == 0 && no_look_timer[0] <= 0)
        return 1;
    return 0;
}
/* localdecomp:end func_L01_003EE708 */

/* localdecomp:start func_L01_003EE768 */

/* Per-frame update of the hero view camera (mode 0x20): copies the free-look camera's position
   and matrix. */
void camera_hero_view_update(M_3EC828 *camera) {
    struct CameraTransform *player_camera = &((struct CameraTransform *)&camera_transform)[camera->camera_transform_index];
    camera->unk_30 = player_camera->look_position;
    ((void (*)(M_3EC828 *, u8 *, s32))copy_memory_aligned)(camera, player_camera->look_matrix, 48);
}
/* localdecomp:end func_L01_003EE768 */

/* localdecomp:start func_L01_003EE7B0 */
__asm__(".extern D_L01_001DF728, 4");
__asm__(".extern D_L01_001DF72C, 4");
typedef struct {
    u8 pad0[0x7E];
    s16 ending;
    u8 pad80[0x86 - 0x80];
    s16 mode;
    u8 pad88[0x94 - 0x88];
    s32 unk_94;
} Obj_003EE7B0;
typedef struct {
    u8 pad0[0xFC];
    s32 unk_FC;
} Sub_003EE7B0;
extern struct CameraTransform camera_transform_003EE7B0[];
extern s32 game_mode_current_003EE7B0;
extern s32 game_mode_requested_003EE7B0;
extern f32 D_L01_001DF728;
extern f32 D_L01_001DF72C;
/* Per-frame check of the hero view camera: once the request or game mode changes it ends the
   camera, restoring the blend rates, or for requests 4 and 0x51 handing over with ending state
   4. */
void camera_hero_view_check(Obj_003EE7B0 *camera) {
    struct CameraTransform *player_camera;
    Sub_003EE7B0 *hero_data;
    player_camera = &camera_transform_003EE7B0[camera->unk_94];
    hero_data = (Sub_003EE7B0 *)(player_camera->hero_data);
    if (hero_data->unk_FC == camera->mode && game_mode_current_003EE7B0 == 0 && (game_mode_requested_003EE7B0 == 0 || game_mode_requested_003EE7B0 == -2))
        return;
    if (hero_data->unk_FC != 4 && hero_data->unk_FC != 81) {
        player_camera->unk_2A3 = 0;
        camera->ending = 2;
        ((struct CameraTransform *)((u8 *)camera_transform_003EE7B0 + camera->unk_94 * 0x460))->unk_2C8 = D_L01_001DF72C;
        ((struct CameraTransform *)((u8 *)camera_transform_003EE7B0 + camera->unk_94 * 0x460))->unk_2B8 = D_L01_001DF728;
    } else {
        player_camera->unk_458 = 2;
        camera->ending = 4;
    }
}
/* localdecomp:end func_L01_003EE7B0 */

/* localdecomp:start func_L01_003EE880 */
extern u8 *sound_definition_table;
extern s32 timer_tick(void *);
extern s32 rand_below(s32);
extern s32 level_sound_play_at_object(s32, s32, void *, s32);
extern void sound_stop(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 pad_19[0x7];
} SoundDefinitionTableEntry;


/* Update of a spherical ambient sound: while the listener is within the radius (self+0xC) it
   plays the level sound, replaying it after a random delay; more than 1 unit outside, it stops
   it. */
void ambient_sphere_update(struct AmbientSphereRecord *self) {
    struct AmbientSphereVars *pvars = self->pvars;
    unsigned int flags;
    float distance;
    if (pvars->unk_14 == 0) return;
    if (pvars->sound_index < 0) return;
    distance = vec_distance(camera_position, &self->unk_40);
    if (distance < self->unk_0C) {
        struct SoundSlot *slot;
        flags = 0;
        if (((SoundDefinitionTableEntry *)sound_definition_table)[pvars->sound_index].unk_18) flags |= 4;
        slot = (struct SoundSlot *)((char *)sound_slots_base + pvars->sound * 0x80);
        if (slot->unk_100 == self && slot->state) return;
        if (timer_tick(&pvars->timer)) {
            pvars->sound = level_sound_play_at_object(pvars->sound_index, flags, self, 0x400);
            if (pvars->unk_08 > 0) pvars->timer = (int)((pvars->unk_04 + rand_below(pvars->unk_08 - pvars->unk_04)) * 50.0f);
        }
    } else if (self->unk_0C + 1.0f < distance) {
        struct SoundSlot *slot;
        int index = pvars->sound;
        if (index != -1) {
            slot = (struct SoundSlot *)((char *)sound_slots_base + index * 0x80);
            if (slot->unk_100 == self && slot->state) sound_stop(index);
        }
        pvars->sound = -1;
    }
}
/* localdecomp:end func_L01_003EE880 */

LINKER_REMNANT("asm/levels", func_L01_003EEA00);

/* localdecomp:start func_L01_003EEA08 */

extern s32 sound_definition_table_003EEA08;
extern u8 sound_slots_base_003EEA08[];
extern u8 sound_slot_positions_003EEA08[];
extern s32 sound_set_volume(u32, s32);


/* Update of a box-shaped ambient sound. Inside the box it plays the sound without position;
   outside, it plays it from the nearest point of the box, fading with distance, and near the
   walls it cross-fades between the two. */
void ambient_box_update(struct AmbientBoxRecord *self) {
    struct AmbientBoxVars *pvars = self->pvars;
    vu0_v4 to_listener;
    vu0_v4 local;
    vu0_v4 from_nearest;
    AmbientBoxUpdateView *sound;
    s32 inside;
    s32 flags;
    f32 distance_ratio;
    f32 distance;
    s32 outer_volume;
    s32 inner_volume;

    if (pvars->unk_18 == 0) return;
    if (pvars->sound_index == -1) return;
    vec_sub_ba(&to_listener, camera_position, &self->unk_40);
    to_listener.w = 0;
    inside = 1;
    vec_rotate_by_matrix(&local, &to_listener, &self->unk_50);
    if (local.x > 1.0f) {
        local.x = 1.0f;
        inside = 0;
    }
    if (local.x < -1.0f) {
        local.x = -1.0f;
        inside = 0;
    }
    if (local.y > 1.0f) {
        local.y = 1.0f;
        inside = 0;
    } else if (local.y < -1.0f) {
        local.y = -1.0f;
        inside = 0;
    }
    if (local.z > 1.0f) {
        local.z = 1.0f;
        inside = 0;
    } else if (local.z < -1.0f) {
        local.z = -1.0f;
        inside = 0;
    }
    sound = (AmbientBoxUpdateView *)(pvars->sound_index * 32 + sound_definition_table_003EEA08);
    flags = 0;
    if (sound->flags) flags |= 4;
    if (inside == 1) {
        {
            s32 idx = pvars->sound;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(sound_slots_base_003EEA08 + (idx << 7));
                if (slot->unk_100 == self && slot->state) sound_stop(idx);
            }
        }
        pvars->sound = -1;
        {
            s32 idx = pvars->sound2;
            struct SoundSlot *slot;

            if (idx == -1 || (slot = (struct SoundSlot *)(sound_slots_base_003EEA08 + (idx << 7)), slot->unk_100 != self) || slot->state == 0) {
                if (timer_tick(&pvars->timer)) {
                    pvars->sound2 = level_sound_play_at_object(pvars->sound_index, flags | 0x110, self, 0x400);
                    if (pvars->unk_08 > 0) {
                        pvars->timer = (s32)((pvars->unk_04 + rand_below(pvars->unk_08 - pvars->unk_04)) * 50.0f);
                    }
                }
            } else {
                sound_set_volume(idx, sound->volume);
            }
        }
        return;
    }
    distance_ratio = 1.0f;
    vec_rotate_by_matrix(&local, &local, &self->unk_10);
    vec_add_ba(&local, &local, &self->unk_40);
    vec_sub_ab(&from_nearest, camera_position, &local);
    distance = vec_length(&from_nearest);
    if (sound->far_distance < distance) {
        {
            s32 idx = pvars->sound;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(sound_slots_base_003EEA08 + (idx << 7));
                if (slot->unk_100 == self && slot->state) sound_stop(idx);
            }
        }
        pvars->sound = -1;
        {
            s32 idx = pvars->sound2;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(sound_slots_base_003EEA08 + (idx << 7));
                if (slot->unk_100 == self && slot->state) sound_stop(idx);
            }
        }
        pvars->sound2 = -1;
    } else {
        distance_ratio = distance * (distance_ratio / (sound->far_distance - sound->near_distance));
    }
    if (distance_ratio < 0.2f) {
        f32 t = (0.2f - distance_ratio) * 5.0f;
        f32 u = 1.0f - t;
        f32 k = sound->volume / sqrt_asm(t * t + u * u);

        inner_volume = t * k;
        outer_volume = u * k;
        {
            s32 idx = pvars->sound2;
            struct SoundSlot *slot;

            if (idx == -1 || (slot = (struct SoundSlot *)(sound_slots_base_003EEA08 + (idx << 7)), slot->unk_100 != self) || slot->state == 0) {
                pvars->sound2 = level_sound_play_at_object(pvars->sound_index, flags | 0x110, self, 0x400);
            }
        }
        sound_set_volume(pvars->sound2, inner_volume);
    } else {
        {
            s32 idx = pvars->sound2;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(sound_slots_base_003EEA08 + (idx << 7));
                if (slot->unk_100 == self && slot->state) {
                    sound_stop(idx);
                    pvars->sound2 = -1;
                }
            }
        }
        outer_volume = sound->volume * (1.0f - distance_ratio);
    }
    {
        s32 idx = pvars->sound;
        struct SoundSlot *slot;

        if (idx == -1 || (slot = (struct SoundSlot *)(sound_slots_base_003EEA08 + (idx << 7)), slot->unk_100 != self) || slot->state == 0) {
            if (outer_volume > 0) pvars->sound = level_sound_play_at_object(pvars->sound_index, flags | 0x10, self, 0x400);
        }
    }
    if (pvars->sound != -1) {
        ((SoundSlotPositionEntry *)sound_slot_positions_003EEA08)[pvars->sound].unk_00 = *(vu0_q *)&local;
    }
    sound_set_volume(pvars->sound, outer_volume);
}
/* localdecomp:end func_L01_003EEA08 */

/* localdecomp:start func_L01_003EEF30 */


extern u8 sound_slots_base_003EEF30[];
extern f32 rand_range(f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xE0];
    /* 0xE0 */ vu0_q unk_E0;
} CameraScriptedInitSoundSlotsBase;


/* Update of a box that plays one-shot sounds: while the listener is inside and the slot is free,
   each time the timer runs out it plays the sound at a random point of the box. */
void ambient_box_random_update(struct AmbientBoxRandomRecord *self) {
    CameraScriptedInitView to_listener;
    CameraScriptedInitView extent;
    CameraScriptedInitView local_listener;
    CameraScriptedInitView local_extent;
    CameraScriptedInitView point;
    vu0_q qa, listener_q, qv, qp;
    AmbientBoxRandomVars *pvars;
    f32 radius;
    struct SoundSlot *slot;
    s32 sound_slot;

    { __asm__("lqc2 %0, %1" : "=j"(listener_q) : "m"(*(vu0_v4 *)camera_position)); }
    pvars = self->pvars;
    radius = self->radius;
    extent.x = radius;
    extent.y = radius;
    extent.z = radius;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(self->unk_40));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(listener_q) : "j"(listener_q), "j"(qa));
    __asm__("sqc2 %1, %0" : "=m"(to_listener) : "j"(listener_q));
    to_listener.w = 0;
    vec_rotate_by_matrix(&local_listener, &to_listener, &self->unk_50);
    vec_rotate_by_matrix(&local_extent, &extent, &self->unk_50);
    if (fabs_asm(local_extent.x) + 1.0f >= fabs_asm(local_listener.x)
        && fabs_asm(local_extent.y) + 1.0f >= fabs_asm(local_listener.y)
        && fabs_asm(local_extent.z) + 1.0f >= fabs_asm(local_listener.z)) {
        slot = (struct SoundSlot *)(sound_slots_base_003EEF30 + (pvars->sound_slot << 7));
        if (slot->unk_100 == self && *(&slot->state) != 0) {
            return;
        }
        if (timer_tick(&pvars->timer) != 0) {
            sound_slot = level_sound_play_at_object(pvars->sound_index, 0, self, 0x400);
            pvars->sound_slot = sound_slot;
            if (sound_slot != -1) {
                point.x = rand_range(-1.0f, 1.0f);
                point.y = rand_range(-1.0f, 1.0f);
                point.z = rand_range(-1.0f, 1.0f);
                vec_rotate_by_matrix(&point, &point, &self->unk_10);
                __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(self->unk_40));
                __asm__("lqc2 %0, %1" : "=j"(qv) : "m"(point));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(qv) : "j"(qv), "j"(qp));
                __asm__("sqc2 %1, %0" : "=m"(point) : "j"(qv));
                *(vu0_q *)&((CameraScriptedInitSoundSlotsBase *)(sound_slots_base_003EEF30 + (pvars->sound_slot << 7)))->unk_E0 = *(vu0_q *)&point;
            }
            if (pvars->unk_08 > 0) {
                pvars->timer = (s32)((f32)(pvars->unk_04 + rand_below(pvars->unk_08 - pvars->unk_04)) * 50.0f);
            }
        } else {
            pvars->sound_slot = -1;
        }
    }
}
/* localdecomp:end func_L01_003EEF30 */

/* localdecomp:start func_L01_003EF140 */
#include "vu0.h"
extern void sound_reverb_request_level(s32, s32, s32, s32, s32);
/* Update of a box that sets sound effect settings (probably reverb): inside it the depth ramps
   up across the box's first axis; on leaving it keeps full depth on the positive side and clears
   the settings on the other. Levels 0x15 and 0x30 apply them everywhere. */
void reverb_box_update(struct ReverbBoxRecord *self) {
    f32 to_hero[4] __attribute__((aligned(16)));
    f32 local[4] __attribute__((aligned(16)));
    f32 ratchet_position[4] __attribute__((aligned(16)));
    struct ReverbBoxVars *pvars = self->pvars;
    s32 scaled_depth, depth;
    f32 t;

    if (level_current == 0x30 || level_current == 0x15) {
        sound_reverb_request_level(0, pvars->reverb_type, pvars->depth, pvars->delay, pvars->feedback);
        return;
    }
    *(vu0_q *)ratchet_position = *(vu0_q *)hero_position;
    vec_sub_ab(to_hero, ratchet_position, &self->unk_40);
    to_hero[3] = 0.0f;
    vec_rotate_by_matrix(local, to_hero, &self->unk_50);
    if (fabs_asm(local[0]) <= 1.0f && fabs_asm(local[1]) <= 1.0f && fabs_asm(local[2]) <= 1.0f) {
        depth = pvars->depth;
        t = (local[0] + 1.0f) * 0.5f;
        scaled_depth = (s32)((f32)depth * t);
        if (depth < scaled_depth) scaled_depth = depth;
        sound_reverb_request_level((s32)self, pvars->reverb_type, scaled_depth, pvars->delay, pvars->feedback);
        pvars->unk_03 = 1;
    } else if (pvars->unk_03 != 0) {
        if (0.0f < local[0]) {
            sound_reverb_request_level(0, pvars->reverb_type, pvars->depth, pvars->delay, pvars->feedback);
        } else {
            sound_reverb_request_level((s32)self, 0, 0, 0, 0);
        }
        pvars->unk_03 = 0;
    }
}
/* localdecomp:end func_L01_003EF140 */

/* localdecomp:start func_L01_003EF2D0 */
#include "vu0.h"

typedef struct {
    s32 sound_index;
    f32 unk_04;
    s32 unk_08;
} AmbientCoverageVars;


extern u8 camera_position_003EF2D0[];
extern u8 sound_slots_base_003EF2D0[];
__asm__(".extern D_L01_001DF730, 4");
__asm__(".extern D_001D5324, 4");
extern f32 D_L01_001DF730 __attribute__((section(".sdata")));
extern f32 frame_time_step;
extern struct GameCamera game_camera;
extern f32 height_map_at(vu0_v4 *);

/* Update of a looping ambience: samples 20 points on a circle of radius 4 around the listener,
   sets the loop's volume from a smoothed share of the samples lying below a height at
   `game_camera`+0x148, and keeps the sound at the listener. */
void ambient_coverage_update(struct AmbientBoxRecord *self) {
    vu0_v4 sample;
    vu0_v4 offset;
    vu0_v4 axis;
    AmbientCoverageVars *pvars;
    SoundSlotView *slot;
    SoundSlotView *cur;
    vu0_v4 *pos;
    vu0_q qp, qc;
    f32 coverage;
    f32 angle;

    pvars = self->pvars;
    coverage = 0.0f;
    offset.x = 4.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    offset.w = 1.0f;
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    angle = 0.0f;
    do {
        pos = (vu0_v4 *)camera_position_003EF2D0;
        vec_rotate_axis(&sample, &offset, &axis, angle);
        __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(sample));
        __asm__("lqc2 %0, %1" : "=j"(qc) : "m"(*pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qc) : "j"(qc), "j"(qp));
        __asm__("sqc2 %1, %0" : "=m"(sample) : "j"(qc));
        if (height_map_at(&sample) < game_camera.unk_140_z) {
            coverage += 0.05f;
        }
        angle += 0.31415927f;
    } while (angle < 6.2831855f);
    if (D_L01_001DF730 < coverage) {
        D_L01_001DF730 = D_L01_001DF730 + frame_time_step * 0.2f;
    } else {
        D_L01_001DF730 = D_L01_001DF730 - frame_time_step * 0.75f;
    }
    if (1.0f < D_L01_001DF730) {
        D_L01_001DF730 = 1.0f;
    } else if (D_L01_001DF730 < 0.0f) {
        D_L01_001DF730 = 0.0f;
    }
    slot = (SoundSlotView *)(sound_slots_base_003EF2D0 + (pvars->unk_08 << 7));
    if (slot->unk_100 == self && slot->unk_D0 != 0) {
        sound_set_volume(pvars->unk_08, (s32)((pvars->unk_04 + D_L01_001DF730) / (pvars->unk_04 + 1.0f) * 1024.0f));
    }
    pos = &((SoundSlotView *)(sound_slots_base_003EF2D0 + (pvars->unk_08 << 7)))->posE0;
    *(vu0_q *)pos = *(vu0_q *)camera_position_003EF2D0;
    cur = (SoundSlotView *)(sound_slots_base_003EF2D0 + (pvars->unk_08 << 7));
    if (cur->unk_100 != self || cur->unk_D0 == 0) {
        pvars->unk_08 = level_sound_play_at_object(pvars->sound_index, 0x15, self, 0x400);
    }
}
/* localdecomp:end func_L01_003EF2D0 */

/* localdecomp:start func_L01_003EF560 */


extern u8 sound_slot_positions[];
extern s32 underwater_loop_sound_on[];

/* Keeps a looping sound at the listener's position while the flag at `underwater_loop_sound_on` is set, and
   stops it when the flag clears. */
void listener_loop_update(struct Moby *self) {
    H_003ED620 *pvars = *(H_003ED620 **)&self->bsphere.z;
    struct SoundSlot *slot;
    s32 playing;

    if (pvars->sound_slot != -1) {
        *(vu0_q *)(sound_slot_positions + (pvars->sound_slot << 7)) = camera_position[0];
    }
    slot = (u8 *)&sound_slots_base[pvars->sound_slot];
    playing = 0;
    if (slot->unk_100 == self) {
        playing = slot->state != 0;
    }
    if (underwater_loop_sound_on[0] != 0) {
        if (!playing) {
            pvars->sound_slot = level_sound_play_at_object(pvars->sound_index, 21, self, 1024);
        }
    } else if (playing) {
        sound_stop(pvars->sound_slot);
        pvars->sound_slot = -1;
    }
}
/* localdecomp:end func_L01_003EF560 */

/* localdecomp:start func_L01_003EF628 */
extern void music_request_track(s32, s32);
/* Update of a music trigger box: when the hero leaves it, requests one of two music tracks
   depending on the side of the first axis he left by. */
void music_box_trigger_update(struct MusicBoxTriggerRecord *self) {
    vu0_v4 to_hero;
    vu0_v4 local;
    struct MusicBoxTriggerVars *pvars;
    pvars = self->pvars;
    vec_sub_ab(&to_hero, hero_position, &self->unk_40);
    to_hero.w = 0;
    vec_rotate_by_matrix(&local, &to_hero, &self->unk_50);
    if (fabs_asm(local.x) <= 1.0f && fabs_asm(local.y) <= 1.0f && fabs_asm(local.z) <= 1.0f) {
        pvars->unk_08 = 1;
    } else if (pvars->unk_08 != 0) {
        if (local.x < 0.0f)
            music_request_track(pvars->track_4, pvars->argument_10);
        else
            music_request_track(pvars->track_0, pvars->argument_C);
        pvars->unk_08 = 0;
    }
}
/* localdecomp:end func_L01_003EF628 */

/* localdecomp:start func_L01_003EF708 */
#include "vu0.h"


extern s32 sound_definition_table_003EF708;
extern u8 camera_position_003EF708[];
extern u8 sound_slots_base_003EF708[];
extern u8 sound_slot_positions_003EF708[];
extern s32 sound_volume(void *, s32, f32, f32, f32);

/* Update of a box sound whose volume follows distance: full inside the box, falling off with the
   distance from the box outside it, and stopped beyond the box's bounding radius. */
void ambient_box_distance_update(struct AmbientBoxDistanceRecord *self) {
    struct AmbientBoxDistanceVars *pvars = self->pvars;
    vu0_v4 to_listener;
    vu0_v4 extent;
    vu0_v4 local;
    vu0_v4 local_extent;
    f32 extent_length;
    f32 listener_length;
    f32 nearest_length;
    s32 flags;
    s32 volume;
    struct SoundSlot *slot;
    vu0_q qa, qb;

    extent.z = extent.y = extent.x = self->unk_0C;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)camera_position_003EF708));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(self->unk_40));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(to_listener) : "j"(qa));
    to_listener.w = 0;
    vec_rotate_by_matrix(&local, &to_listener, &self->unk_50);
    vec_rotate_by_matrix(&local_extent, &extent, &self->unk_50);
    extent_length = vec_length(&local_extent);
    listener_length = vec_length(&local);
    if (listener_length < extent_length) {
        flags = 0x10;
        if (fabs_asm(local.x) <= 1.0f && fabs_asm(local.y) <= 1.0f && fabs_asm(local.z) <= 1.0f) {
            volume = ((AmbientBoxDistanceUpdateView *)sound_definition_table_003EF708)[pvars->sound_index].volume;
        } else {
            if (local.x > 1.0f) {
                local.x = 1.0f;
            } else if (local.x < -1.0f) {
                local.x = -1.0f;
            }
            if (local.y > 1.0f) {
                local.y = 1.0f;
            } else if (local.y < -1.0f) {
                local.y = -1.0f;
            }
            if (local.z > 1.0f) {
                local.z = 1.0f;
            } else if (local.z < -1.0f) {
                local.z = -1.0f;
            }
            nearest_length = vec_length(&local);
            volume = sound_volume(&((AmbientBoxDistanceUpdateView *)sound_definition_table_003EF708)[pvars->sound_index], 0, listener_length, nearest_length, extent_length);
        }
        if (((AmbientBoxDistanceUpdateView *)sound_definition_table_003EF708)[pvars->sound_index].unk_18) {
            flags = 0x14;
        }
        slot = sound_slots_base_003EF708 + (pvars->sound << 7);
        if (slot->unk_100 != self || slot->state == 0) {
            if (timer_tick(&pvars->timer)) {
                pvars->sound = level_sound_play_at_object(pvars->sound_index, flags, self, volume);
                if (pvars->unk_08 > 0) {
                    pvars->timer = (s32)((pvars->unk_04 + rand_below(pvars->unk_08 - pvars->unk_04)) * 50.0f);
                }
            } else {
                pvars->sound = -1;
            }
        }
        if (pvars->sound != -1) {
            sound_set_volume(pvars->sound, volume);
            vec_rotate_by_matrix(&to_listener, &local, &self->unk_10);
            {
                vu0_q pa, pb, pr;

                __asm__("lqc2 %0, %1" : "=j"(pb) : "m"(self->unk_40));
                __asm__("lqc2 %0, %1" : "=j"(pa) : "m"(to_listener));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(pr) : "j"(pa), "j"(pb));
                __asm__("sqc2 %1, %0" : "=m"(to_listener) : "j"(pr));
            }
            ((SoundSlotPositionEntry *)sound_slot_positions_003EF708)[pvars->sound].unk_00 = *(vu0_q *)&to_listener;
        }
    } else {
        s32 index = pvars->sound;
        if (index != -1) {
            struct SoundSlot *old_slot = sound_slots_base_003EF708 + (index << 7);
            if (old_slot->unk_100 == self && old_slot->state) {
                sound_stop(index);
            }
        }
        pvars->sound = -1;
    }
}
/* localdecomp:end func_L01_003EF708 */

/* localdecomp:start func_L01_003EFA80 */
/* Linear interpolation from a to b by t. */
f32 lerp_float(f32 from, f32 to, f32 t) {
    return from * (1.0f - t) + to * t;
}
/* localdecomp:end func_L01_003EFA80 */

ASM_FUNC("asm/levels", func_L01_003EFAA0);

/* localdecomp:start func_L01_003EFB38 */
typedef struct {
    u32 x : 10;
    u32 y : 10;
    u32 z : 10;
} AmbientGridDims;

typedef struct {
    AmbientGridDims d;
    u8 *data;
    u8 pad8[8];
} AmbientVolumeGrid;

typedef struct {
    u8 pad0[0x18];
    u8 unk_18;
    u8 pad19[7];
} Ent_003EFB38;

extern u8 sound_slots_base_003EFB38[];
extern Ent_003EFB38 *sound_definition_table_003EFB38;
extern AmbientVolumeGrid *ambient_grid_table;
extern vu0_v4 D_L01_001DF750 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DF750, 4");
extern f32 D_L01_001DF740;
__asm__(".extern D_L01_001DF740, 4");
extern f32 lerp_float(f32, f32, f32);
extern f32 bilerp_corners(f32 *, f32, f32);

/* Update of a sound whose volume comes from a 3D grid of bytes spanning a box: while the
   listener is inside, it interpolates the eight surrounding cells and sets the volume, capped at
   0x400. */
void ambient_grid_update(struct AmbientGridRecord *self) {
    vu0_v4 to_listener;
    vu0_v4 local;
    f32 corners[4];
    vu0_v4 t;
    struct AmbientGridVars *pvars;
    AmbientVolumeGrid *grid;
    s32 flags;
    struct SoundSlot *slot;
    s32 x, y, z;
    s32 x1, y1, z1;
    f32 fx, fy, fz;
    f32 near_layer, far_layer;
    s32 volume;

    pvars = self->pvars;
    vec_sub_ab(&to_listener, camera_position, &self->unk_40);
    to_listener.w = 0.0f;
    vec_rotate_by_matrix(&local, &to_listener, &self->unk_50);
    flags = 0x19;
    if (fabs_asm(local.x) <= 1.0f && fabs_asm(local.y) <= 1.0f && fabs_asm(local.z) <= 1.0f) {
        if (sound_definition_table_003EFB38[pvars->sound_index].unk_18) flags = 0x1D;
        slot = sound_slots_base_003EFB38 + (pvars->unk_14 << 7);
        if (slot->unk_100 != self || slot->state == 0) {
            pvars->unk_14 = level_sound_play_at_object(pvars->sound_index, flags, self, 0x400);
        }
        grid = &ambient_grid_table[pvars->ambient_grid_index];
        vec_scale(&t, &local, 0.5f);
        vec_add_ab(&t, &t, &D_L01_001DF750);
        vec_scale(&local, &t, (f32)grid->d.x);
        fz = local.z;
        z = fz;
        fy = local.y;
        y = fy;
        fx = local.x;
        x = fx;
        fx -= (f32)x;
        fy -= (f32)y;
        fz -= (f32)z;
        {
            s32 px = x;
            s32 py = y;
            s32 pz = z;
            if (px == grid->d.x) px--;
            if (py == grid->d.y) py--;
            if (pz == grid->d.z) pz--;
            corners[0] = grid->data[px + py * grid->d.x + pz * grid->d.x * grid->d.y];
        }
        x1 = x + 1;
        {
            s32 px = x1;
            s32 py = y;
            s32 pz = z;
            if (px == grid->d.x) px--;
            if (py == grid->d.y) py--;
            if (pz == grid->d.z) pz--;
            corners[1] = grid->data[px + py * grid->d.x + pz * grid->d.x * grid->d.y];
        }
        y1 = y + 1;
        {
            s32 px = x;
            s32 py = y1;
            s32 pz = z;
            if (px == grid->d.x) px--;
            if (py == grid->d.y) py--;
            if (pz == grid->d.z) pz--;
            corners[2] = grid->data[px + py * grid->d.x + pz * grid->d.x * grid->d.y];
        }
        {
            s32 px = x1;
            s32 py = y1;
            s32 pz = z;
            if (px == grid->d.x) px--;
            if (py == grid->d.y) py--;
            if (pz == grid->d.z) pz--;
            corners[3] = grid->data[px + py * grid->d.x + pz * grid->d.x * grid->d.y];
        }
        near_layer = bilerp_corners(corners, fx, fy);
        z1 = z + 1;
        {
            s32 px = x;
            s32 py = y;
            s32 pz = z1;
            if (px == grid->d.x) px--;
            if (py == grid->d.y) py--;
            if (pz == grid->d.z) pz--;
            corners[0] = grid->data[px + py * grid->d.x + pz * grid->d.x * grid->d.y];
        }
        {
            s32 px = x1;
            s32 py = y;
            s32 pz = z1;
            if (px == grid->d.x) px--;
            if (py == grid->d.y) py--;
            if (pz == grid->d.z) pz--;
            corners[1] = grid->data[px + py * grid->d.x + pz * grid->d.x * grid->d.y];
        }
        {
            s32 px = x;
            s32 py = y1;
            s32 pz = z1;
            if (px == grid->d.x) px--;
            if (py == grid->d.y) py--;
            if (pz == grid->d.z) pz--;
            corners[2] = grid->data[px + py * grid->d.x + pz * grid->d.x * grid->d.y];
        }
        {
            s32 px = x1;
            s32 py = y1;
            s32 pz = z1;
            if (px == grid->d.x) px--;
            if (py == grid->d.y) py--;
            if (pz == grid->d.z) pz--;
            corners[3] = grid->data[px + py * grid->d.x + pz * grid->d.x * grid->d.y];
        }
        far_layer = bilerp_corners(corners, fx, fy);
        volume = (s32)(lerp_float(near_layer, far_layer, fz) * D_L01_001DF740);
        sound_set_volume(pvars->unk_14, volume > 0x400 ? 0x400 : volume);
    }
}
/* localdecomp:end func_L01_003EFB38 */

/* localdecomp:start func_L01_003F0140 */
extern u8 sound_slots_base_003F0140[];

/* Update of a box-shaped looping sound: plays it while the listener is inside, retrying after a
   random delay, and stops it outside. */
void ambient_box_loop_update(struct AmbientBoxLoopRecord2 *self) {
    struct AmbientBoxLoopVars *pvars = self->pvars;
    vu0_v4 to_listener;
    vu0_v4 local;
    s32 flags = 0x19;
    struct AmbientBoxLoopRecord *slot;

    vec_sub_ab(&to_listener, camera_position, &self->unk_40);
    to_listener.w = 0.0f;
    vec_rotate_by_matrix(&local, &to_listener, &self->unk_50);
    if (fabs_asm(local.x) <= 1.0f && fabs_asm(local.y) <= 1.0f && fabs_asm(local.z) <= 1.0f) {
        if (((SoundDefinitionTableEntry *)sound_definition_table)[pvars->sound_index].unk_18) flags |= 4;
        slot = sound_slots_base_003F0140 + (pvars->sound << 7);
        if ((u8 *)slot->unk_100 != self || !slot->unk_D0) {
            if (timer_tick(&pvars->timer)) {
                pvars->sound = level_sound_play_at_object(pvars->sound_index, flags, self, 0x400);
                if (pvars->unk_08 > 0) {
                    pvars->timer = (s32)((pvars->unk_04 + rand_below(pvars->unk_08 - pvars->unk_04)) * 50.0f);
                }
            } else {
                pvars->sound = -1;
            }
        } else {
            slot->flags = flags;
        }
    } else {
        s32 index = pvars->sound;
        if (index != -1) {
            struct SoundSlot *slot2 = sound_slots_base_003F0140 + (index << 7);
            if (slot2->unk_100 == self && slot2->state) sound_stop(index);
        }
        pvars->sound = -1;
    }
}
/* localdecomp:end func_L01_003F0140 */

/* localdecomp:start func_L01_003F02D8 */


extern s32 sound_definition_table_003F02D8;
extern u8 sound_slots_base_003F02D8[];
extern u8 sound_slot_positions_003F02D8[];

/* Like the box ambient sound, but with four selectable sounds: when a switch is pending
   (pvars+0x2C) it stops both slots and changes to the new one before updating. */
void ambient_box_switch_update(struct AmbientBoxSwitchRecord *self)
{
    AmbientBoxSwitchVars *pvars = self->pvars;
    vu0_v4 to_listener;
    vu0_v4 local;
    vu0_v4 from_nearest;
    AmbientBoxUpdateView *sound;
    s32 inside;
    s32 flags;
    f32 distance_ratio;
    f32 distance;
    s32 outer_volume;
    s32 inner_volume;

    if (pvars->id_index2 != -1) {
        {
            s32 idx = pvars->sound;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(sound_slots_base_003F02D8 + (idx << 7));
                if (slot->unk_100 == self && slot->state) sound_stop(idx);
            }
        }
        pvars->sound = -1;
        {
            s32 idx = pvars->sound2;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(sound_slots_base_003F02D8 + (idx << 7));
                if (slot->unk_100 == self && slot->state) sound_stop(idx);
            }
        }
        pvars->id_index = pvars->id_index2;
        pvars->sound2 = -1;
        pvars->id_index2 = -1;
    }
    vec_sub_ba(&to_listener, camera_position, &self->unk_40);
    to_listener.w = 0;
    inside = 1;
    vec_rotate_by_matrix(&local, &to_listener, &self->unk_50);
    if (local.x > 1.0f) {
        local.x = 1.0f;
        inside = 0;
    }
    if (local.x < -1.0f) {
        local.x = -1.0f;
        inside = 0;
    }
    if (local.y > 1.0f) {
        local.y = 1.0f;
        inside = 0;
    } else if (local.y < -1.0f) {
        local.y = -1.0f;
        inside = 0;
    }
    if (local.z > 1.0f) {
        local.z = 1.0f;
        inside = 0;
    } else if (local.z < -1.0f) {
        local.z = -1.0f;
        inside = 0;
    }
    sound = (AmbientBoxUpdateView *)(pvars->ids[pvars->id_index] * 32 + sound_definition_table_003F02D8);
    flags = 0;
    if (sound->flags) flags |= 4;
    if (inside == 1) {
        {
            s32 idx = pvars->sound;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(sound_slots_base_003F02D8 + (idx << 7));
                if (slot->unk_100 == self && slot->state) sound_stop(idx);
            }
        }
        pvars->sound = -1;
        {
            s32 idx = pvars->sound2;
            struct SoundSlot *slot;

            if (idx == -1 || (slot = (struct SoundSlot *)(sound_slots_base_003F02D8 + (idx << 7)), slot->unk_100 != self) || slot->state == 0) {
                if (timer_tick(&pvars->delay_timer)) {
                    pvars->sound2 = level_sound_play_at_object(pvars->ids[pvars->id_index], flags | 0x110, self, 0x400);
                    if (pvars->max_delay > 0) {
                        pvars->delay_timer = (s32)((pvars->min_delay + rand_below(pvars->max_delay - pvars->min_delay)) * 50.0f);
                    }
                }
            }
        }
        return;
    }
    distance_ratio = 1.0f;
    vec_rotate_by_matrix(&local, &local, &self->unk_10);
    vec_add_ba(&local, &local, &self->unk_40);
    vec_sub_ab(&from_nearest, camera_position, &local);
    distance = vec_length(&from_nearest);
    if (sound->far_distance < distance) {
        {
            s32 idx = pvars->sound;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(sound_slots_base_003F02D8 + (idx << 7));
                if (slot->unk_100 == self && slot->state) sound_stop(idx);
            }
        }
        pvars->sound = -1;
        {
            s32 idx = pvars->sound2;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(sound_slots_base_003F02D8 + (idx << 7));
                if (slot->unk_100 == self && slot->state) sound_stop(idx);
            }
        }
        pvars->sound2 = -1;
    } else {
        distance_ratio = distance * (distance_ratio / (sound->far_distance - sound->near_distance));
    }
    if (distance_ratio < 0.2f) {
        f32 t = (0.2f - distance_ratio) * 5.0f;
        f32 u = 1.0f - t;
        f32 k = sound->volume / sqrt_asm(t * t + u * u);

        inner_volume = t * k;
        outer_volume = u * k;
        {
            s32 idx = pvars->sound2;
            struct SoundSlot *slot;

            if (idx == -1 || (slot = (struct SoundSlot *)(sound_slots_base_003F02D8 + (idx << 7)), slot->unk_100 != self) || slot->state == 0) {
                pvars->sound2 = level_sound_play_at_object(pvars->ids[pvars->id_index], flags | 0x110, self, 0x400);
            }
        }
        sound_set_volume(pvars->sound2, inner_volume);
    } else {
        {
            s32 idx = pvars->sound2;
            struct SoundSlot *slot;

            if (idx != -1) {
                slot = (struct SoundSlot *)(sound_slots_base_003F02D8 + (idx << 7));
                if (slot->unk_100 == self && slot->state) {
                    sound_stop(idx);
                    pvars->sound2 = -1;
                }
            }
        }
        outer_volume = sound->volume * (1.0f - distance_ratio);
    }
    {
        s32 idx = pvars->sound;
        struct SoundSlot *slot;

        if (idx == -1 || (slot = (struct SoundSlot *)(sound_slots_base_003F02D8 + (idx << 7)), slot->unk_100 != self) || slot->state == 0) {
            if (outer_volume > 0) pvars->sound = level_sound_play_at_object(pvars->ids[pvars->id_index], flags | 0x10, self, 0x400);
        }
    }
    if (pvars->sound != -1) {
        ((SoundSlotPositionEntry *)sound_slot_positions_003F02D8)[pvars->sound].unk_00 = *(vu0_q *)&local;
    }
    sound_set_volume(pvars->sound, outer_volume);
}
/* localdecomp:end func_L01_003F02D8 */

/* localdecomp:start func_L01_003F08C0 */
extern s32 D_L01_001D56C0;
/* Returns the word at D_L01_001D56C0. */
s32 func_L01_003F08C0(void) {
    return D_L01_001D56C0;
}
/* localdecomp:end func_L01_003F08C0 */

/* localdecomp:start func_L01_003F08C8 */
extern s32 D_001D4B60;
extern s32 wrench_current_look;
extern s32 clank_texture_state;
extern s32 equipped_gun;
extern u8 cheat_big_clank[8];
extern u16 ship_paint_config;
extern s32 ship_config;
extern s32 D_001D4CF0_sda;
__asm__(".extern D_001D4CF0_sda, 4");
extern u8 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 1");
extern u8 level_visited[8];
extern struct Hero hero;
extern CameraScriptedInitObj16C580 D_0016C580;
extern struct PlayerBolts player_bolts;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern s32 display_is_50hz[];
extern u8 map_record_buffers[];
extern u8 D_00142724[];
extern unsigned long frame_timer_total;
extern s32 game_mode_current_003F08C8;
__asm__(".extern D_L01_001D6694_003F08C8, 4");
extern s32 game_mode_requested;
extern s32 game_mode_previous_l01;
extern s32 split_screen_extra_views;
extern s32 travel_destination_level;
extern f32 frame_load_ratio_l01;
extern s32 D_L01_001DFB54;
extern s32 D_L01_001DFB54_003F08C8;
__asm__(".extern D_L01_001DFB54_003F08C8, 4");
extern s32 game_mode_frames;
extern s32 level_exit_requested;
extern s32 frame_flip_count;
extern s32 frame_flip_count_003F08C8;
__asm__(".extern D_L01_001DF948_003F08C8, 4");
extern u8 pause_menu_idle_timed_out;
__asm__(".extern D_L01_001D672E, 1");
extern s32 D_001D56C0_sda;
__asm__(".extern D_001D56C0_sda, 4");
extern s32 D_001D56C4_sda;
__asm__(".extern D_001D56C4_sda, 4");
extern s32 D_001D52E8_sda;
__asm__(".extern D_001D52E8_sda, 4");
extern s32 D_001D52F0_sda;
__asm__(".extern D_001D52F0_sda, 4");
extern s32 D_001D52F4_sda;
__asm__(".extern D_001D52F4_sda, 4");
extern s32 sce_gs_sync_v(s32);
extern void snd_Pump(void);
extern void func_0013CA20();
extern void level_bss_clear_003F08C8();
extern void memory_card_icon_update_003F08C8();
extern void frame_end_paced_003F08C8();
extern void frame_end_scripted_scene_003F08C8();
extern void level_restart_003F08C8();
extern void split_screen_loop_003F08C8();
extern void moby_update_step_003F08C8();
extern void rumble_clear_all_003F08C8();
extern void pad_rumble_update_mp_l01_003F08C8();
extern void camera_manager_update();
extern void set_display_registers();
extern void draw_frame_layers_100ff();
extern void draw_frame_layers_50();
extern void draw_frame_layers_7f_cleared();
extern void overlay_screen_draw_frame();
extern void draw_frame_blacked_out();
extern void draw_frame_fixed_chain();
extern void fade_to_black();
extern void update_letterbox();
extern void pixel_queries_read_back_003F08C8();
extern void gfx_put_draw_env_003F08C8();
extern void gfx_queue_second_draw_env_003F08C8();
extern void gfx_queue_display_copy_003F08C8();
extern void overlay_update();
extern s32 item_9_level_tier();
extern void hud_widgets_init_003F08C8();
extern void level_state_reset();
extern void text_screen_update_callback();
extern void text_screen_draw_callback();
extern void armor_load();
extern void wrench_load(s32);
extern void ship_load();
extern void texture_slot_load();
extern void clank_texture_load();
extern void level_load_core_003F08C8();
extern void gadget_prefetch();
extern void map_init();
extern void map_mask_store();
extern void save_card_run_state();
extern void memcard_update();
extern void gui_update_hooks();
extern void hud_create();
extern void objectives_refresh_all();
extern void hero_item_request();
extern void message_show();
extern void game_mode_apply_003F08C8();
extern void game_mode_cooldown_tick_003F08C8();
extern void game_mode_push_003F08C8();
extern void music_restart_track_003F08C8();
extern void music_Pause();
extern void stream_resume();
extern s32 disc_read_update();
extern void pads_update_all_003F08C8();
extern void play_time_tick();
extern void gui_setup_003F08C8();
extern void card_screen_update();
extern void pause_menu_frame_update();
extern void ship_sequence_update();
extern void ship_sequence_draw();
extern void level_change();
extern void reset_buffer_upload();
extern void run_movie_session();
extern void level_frame_count_update();
extern void gameplay_update_003F08C8();
extern void game_mode_7_update();
extern void scripted_scene_update_003F08C8();
extern void vendor_frame();
extern void vendor_render();
extern void packet_buffers_reset_003F08C8();
extern void packet_buffer_swap_003F08C8();
extern void packet_buffer_kick_003F08C8();
extern void packet_wait_flags_003F08C8();
extern void upgrade_backdrop_draw();
extern void weapon_upgrade_frame();
/* The game loop for a loaded level: loads anything the player's equipment changed, resets the
   level's systems, then runs one frame per iteration according to the game mode until a level
   change is asked for, and shuts the level down. */
void main_loop(void) {
    s32 a;
    s32 b;
    s32 previous_mode;
    s32 level;
    s32 flag;
    s32 v;
    level_bss_clear_003F08C8();
    reset_buffer_upload();
    game_mode_current = 0;
    game_mode_requested = -2;
    game_mode_previous_l01 = 0;
    game_mode_frames = 0;
    level_state_reset();
    if (D_001D4B60 != player_bolts.worn_armor) {
        armor_load(player_bolts.worn_armor);
    }
    {
        s32 status = item_9_level_tier();
        if (wrench_current_look != status) {
            wrench_load(status);
        }
    }
    if (clank_texture_state != cheat_big_clank[5]) {
        clank_texture_load(cheat_big_clank[5]);
    }
    v = ship_paint_config;
    if (D_0016C580.unk_30 != (v & 0x1F)) {
        texture_slot_load(v & 0x1F);
    }
    level = ship_config & 3;
    if (D_0016C580.unk_18 != level) {
        ship_load(level);
    }
    if (weapon_table_l01[item_weapon_rows[((struct Hero *)&hero)->item_slots[0].item]].is_weapon == 0) {
        hero_item_request(9);
    }
    level_load_core_003F08C8(1, 0);
    map_init();
    hud_widgets_init_003F08C8();
    hud_create();
    gui_setup_003F08C8();
    rumble_clear_all_003F08C8();
    if (D_0016C580.unk_2C != 0) {
        fade_to_black(8);
        D_0016C580.unk_2C = 0;
    }
    moby_update_step_003F08C8();
    D_0016C580.unk_2A = 1;
    if (D_0016C580.unk_28 != 0) {
        D_0016C580.unk_28 = 0;
    }
    level = level_current;
    flag = 1;
    if (level == 1 || level >= 0x17 || level == 0xC || level == 0x12 || level == 0x14) {
        flag = 0;
    }
    if (level_visited[level] == 0) {
        if (level == 9 || level == 0xD) {
            flag = 0;
        }
    }
    if (level == 3) {
        if (level_visited[3] == 0 || (u32)(D_001D4CF0_sda - 0x1F) < 5) {
            flag = 0;
        }
    }
    if (flag != 0) {
        game_mode_push_003F08C8(6, 1, 6, 0, 0);
    }
    D_0016C580.unk_26 = 0;
    D_001D52E8_sda = 0;
    if (level_current < 0x25) {
        if (level_visited[level_current] == 0) {
            level_visited[level_current] = 1;
            objectives_refresh_all();
        }
    }
    fade_to_black(4);
    frame_flip_count_003F08C8 = 0;
    music_restart_track_003F08C8(0, 1, 0x400);
    music_Pause(0);
    func_0013CA20();
    disc_read_update(1);
    {
        struct WeaponRow *r = &weapon_table_l01[item_weapon_rows[equipped_gun]];
        gadget_prefetch(r->moby_class[0]);
    }
    disc_read_update(1);
    {
        struct WeaponRow *r = &weapon_table_l01[item_weapon_rows[player_bolts.item_weapon_row_index]];
        gadget_prefetch(r->moby_class[0]);
    }
    disc_read_update(1);
    game_mode_apply_003F08C8();
    if (game_mode_current == 0) {
        stream_resume();
    }
    while (level_exit_requested == 0) {
        frame_timer_total += *(volatile u32 *)0x10000800;
        *(volatile u32 *)0x10000800 = 0;
        D_L01_001DFB54 = 0;
        a = 0;
        b = 0;
        previous_mode = game_mode_current_003F08C8;
        pixel_queries_read_back_003F08C8();
        packet_buffer_kick_003F08C8();
        packet_buffer_swap_003F08C8();
        gfx_queue_second_draw_env_003F08C8();
        if (game_mode_current == 0 || game_mode_current == 2) {
            gfx_queue_display_copy_003F08C8(1);
        } else {
            gfx_queue_display_copy_003F08C8(1);
        }
        gfx_put_draw_env_003F08C8();
        snd_Pump();
        v = game_mode_current;
        switch (v) {
        case -1:
        case 0:
            switch (split_screen_extra_views) {
            case 0:
                D_001D52F4_sda = 0;
                D_001D52F0_sda = 0;
                pads_update_all_003F08C8();
                gameplay_update_003F08C8();
                if (D_001D56C0_sda == 1) {
                    frame_timer_total += *(volatile u32 *)0x10000800;
                    *(volatile u32 *)0x10000800 = 0;
                    pads_update_all_003F08C8();
                    gameplay_update_003F08C8();
                }
                draw_frame_layers_100ff();
                break;
            case 1:
            case 2:
            case 3:
                split_screen_loop_003F08C8();
                break;
            }
            game_mode_frames = game_mode_frames + 1;
            break;
        case 8:
            pads_update_all_003F08C8();
            weapon_upgrade_frame();
            upgrade_backdrop_draw();
            game_mode_frames = game_mode_frames + 1;
            break;
        case 14:
            pads_update_all_003F08C8();
            gameplay_update_003F08C8();
            draw_frame_layers_50();
            game_mode_frames = game_mode_frames + 1;
            break;
        case 18:
            card_screen_update();
            game_mode_frames = game_mode_frames + 1;
            break;
        case 10:
        case 11:
        case 12:
        case 16:
            pads_update_all_003F08C8();
            game_mode_push_003F08C8(0, 2, 0, 0, 0);
            game_mode_frames = game_mode_frames + 1;
            break;
        case 7:
            pads_update_all_003F08C8();
            game_mode_7_update();
            draw_frame_blacked_out();
            game_mode_frames = game_mode_frames + 1;
            break;
        case 17:
            if (game_mode_frames >= 0x1A2) {
                message_show(0x1DB2, 2, 0);
            }
            gui_update_hooks();
            level_frame_count_update();
            camera_manager_update();
            draw_frame_layers_100ff();
            game_mode_frames = game_mode_frames + 1;
            break;
        case 1:
            run_movie_session();
            game_mode_frames = game_mode_frames + 1;
            break;
        case 2:
            pads_update_all_003F08C8();
            scripted_scene_update_003F08C8();
            draw_frame_layers_7f_cleared();
            update_letterbox();
            game_mode_frames = game_mode_frames + 1;
            break;
        case 3:
            pads_update_all_003F08C8();
            pause_menu_frame_update();
            draw_frame_fixed_chain();
            game_mode_frames = game_mode_frames + 1;
            break;
        case 4:
            pads_update_all_003F08C8();
            overlay_update();
            overlay_screen_draw_frame();
            game_mode_frames = game_mode_frames + 1;
            break;
        case 5:
            pads_update_all_003F08C8();
            vendor_frame();
            vendor_render();
            game_mode_frames = game_mode_frames + 1;
            break;
        case 6:
            pads_update_all_003F08C8();
            ship_sequence_update();
            ship_sequence_draw();
            game_mode_frames = game_mode_frames + 1;
            break;
        case 9:
            pads_update_all_003F08C8();
            text_screen_update_callback();
            text_screen_draw_callback();
            game_mode_frames = game_mode_frames + 1;
            break;
        case -2:
        case 13:
        case 15:
        case 19:
            game_mode_frames = game_mode_frames + 1;
            break;
        default:
            game_mode_frames = game_mode_frames + 1;
            break;
        }
        game_mode_cooldown_tick_003F08C8();
        if (game_mode_current == 0) {
            pad_rumble_update_mp_l01_003F08C8();
        }
        memcard_update();
        save_card_run_state();
        memory_card_icon_update_003F08C8();
        packet_wait_flags_003F08C8(1);
        frame_load_ratio_l01 = (f32)*(volatile u32 *)0x10000800 / (display_is_50hz[0] != 0 ? 11520.0f : 9600.0f);
        if (hero.fall_fade_pending == 0 && D_L01_001DFB54_003F08C8 == 0) {
            if (game_mode_current_003F08C8 == 0) {
                frame_end_paced_003F08C8();
                play_time_tick();
            } else if (game_mode_current_003F08C8 == 2) {
                frame_end_scripted_scene_003F08C8();
                play_time_tick();
            } else {
                sce_gs_sync_v(0);
                D_001D56C0_sda = 0;
                D_001D56C4_sda = 0;
                frame_flip_count_003F08C8 = frame_flip_count + 1;
                play_time_tick();
            }
            if (game_mode_current != 3) {
                pause_menu_idle_timed_out = 0;
            }
        }
        set_display_registers();
        if (game_mode_current == 0 && hero.fall_fade_pending != 0) {
            a = 1;
            if (hero.fall_fade_pending != 2) {
                b = a;
            }
        }
        if (a != 0) {
            level_restart_003F08C8(b);
        } else {
            game_mode_apply_003F08C8();
            if (game_mode_current != previous_mode) {
                game_mode_frames = 0;
            }
            if (D_L01_001DFB54 != 0) {
                packet_buffers_reset_003F08C8();
            }
        }
    }
    map_mask_store(map_record_buffers + (level_current << 11));
    if (travel_destination_level != level_current) {
        D_00142724[0] = D_001D545C_sda;
    }
    level_change();
}
/* localdecomp:end func_L01_003F08C8 */

/* localdecomp:start func_L01_003F1188 */
extern u8 level_bss_end[];
extern u8 D_L01_001DF780[];
extern void zero_qwords(void *, s32);
/* Zeroes the memory from D_L01_001DF780 up to `level_bss_end`, with the fast routine when both
   ends allow it. */
void level_bss_clear(void) {
    s32 length = level_bss_end - D_L01_001DF780;
    if ((length & 0xF) == 0 && ((u32)D_L01_001DF780 & 0xF) == 0) {
        zero_qwords(D_L01_001DF780, length);
    } else {
        s32 i;
        for (i = 0; i < level_bss_end - D_L01_001DF780; i++) {
            D_L01_001DF780[i] = 0;
        }
    }
}
/* localdecomp:end func_L01_003F1188 */

/* localdecomp:start func_L01_003F1218 */
typedef struct {
    u8 pad0[0x120];
    u16 unk_120;
} T_003F1218;
extern struct MemoryCardState memory_card_state;
extern T_003F1218 help_slots;
extern s32 save_card_step;
extern s32 save_screen_flags;
extern s32 game_mode_current_003F1218;
extern s32 frame_flip_count_003F1218;
extern s32 D_L01_001DF780_003F1218;
extern void begin_dma_section(s32);
extern s32 hud_get_texture(s32, s32);
extern void hud_draw_sprite(s32, s32, s32, s32, s32, s32);
extern unsigned long hud_texture_tex0(s32);
extern void draw_rotated_quad(f32, f32, f32, f32, f32, s32, s32, unsigned long);
extern void dma_close_draw_section(void);

/* While a request in `memory_card_state` (states 15 and 16, probably a memory card save) is active, shows
   help message 12 once and draws a rotating icon; confirming or cancelling it changes the game
   mode. */
void memory_card_icon_update(void) {
    s32 previous_state;
    s32 steps_per_turn;
    f32 angle;

    if (!((u32)(memory_card_state.state - 15) < 2 || memory_card_state.timer == 15 || D_L01_001DF780_003F1218 != 0)) {
        return;
    }
    if (memory_card_state.message != 0 || memory_card_state.unk_10 != 0) {
        memory_card_state.unk_17C = 0;
        save_card_step = 0x18;
        save_screen_flags = 0x40;
        D_L01_001DF780_003F1218 = 0;
        if (game_mode_current_003F1218 == 0) {
            game_mode_push(4, 1, 1, 0, 0);
        } else {
            game_mode_push(4, 2, 1, 0, 0);
        }
        return;
    }
    previous_state = D_L01_001DF780_003F1218;
    if (previous_state == -1) {
        if (game_mode_current_003F1218 != 0) {
            return;
        }
        if (help_slots.unk_120 == 0) {
            help_slots.unk_120 = 1;
        }
        D_L01_001DF780_003F1218 = 0;
        return;
    }
    if (game_mode_current_003F1218 == 0 && help_slots.unk_120 == 0) {
        game_mode_push(4, 1, 2, 0, 0);
        D_L01_001DF780_003F1218 = -1;
        return;
    }
    if ((u32)(memory_card_state.state - 15) < 2 || memory_card_state.timer == 15) {
        D_L01_001DF780_003F1218 = 25;
    } else {
        D_L01_001DF780_003F1218 = previous_state - 1;
    }
    begin_dma_section(0);
    steps_per_turn = 55;
    packet_set_gs_register(0x47, 0x2004B);
    hud_draw_sprite(hud_get_texture(0x755D, 0), 0x1A9, 0xFA, 0x40, 0x40, 0x80);
    angle = (f32)(frame_flip_count_003F1218 % steps_per_turn) * -6.28318548f / (f32)steps_per_turn;
    draw_rotated_quad(7312.0f, 4512.0f, 272.0f, 272.0f, angle, 0x40, 0x40, hud_texture_tex0(hud_get_texture(0x755D, 1)));
    dma_close_draw_section();
    if (save_card_step == 3) {
        D_L01_001DF780_003F1218 = 0;
    }
}
/* localdecomp:end func_L01_003F1218 */

/* localdecomp:start func_L01_003F1478 */
/* Timer count read as a volatile hardware register. */
__asm__(".extern D_001D56C0_sda, 4");
__asm__(".extern D_001D56C4_sda, 4");
extern s8 D_L01_001E6DE1[];
extern void pads_update_all(void);
extern void gameplay_update(void);
extern void scripted_scene_update(void);
extern void pad_rumble_update_mp_l01(void);

/* Ends a frame of normal play with frame pacing: watches the EE timer for overruns and moves
   through four pacing states that decide whether to wait for vertical sync and whether to draw
   an extra frame. */
void frame_end_paced(void) {
    s32 timer = *(volatile s32 *)0x10000800;
    s32 limit = 0x2580;
    if (display_is_50hz[0] != 0) {
        limit = 0x2D00;
    }
    if (D_001D56C0_sda == 0) {
        if (limit < timer) {
            D_001D56C4_sda = 0;
            D_001D56C0_sda = 1;
        }
    } else if (D_001D56C0_sda == 1) {
        if (D_001D56C4_sda >= 2) {
            D_001D56C4_sda = 0;
            D_001D56C0_sda = 2;
        }
    } else if (D_001D56C0_sda == 2) {
        if (D_001D56C4_sda >= 4 && !(limit < timer)) {
            D_001D56C4_sda = 0;
            D_001D56C0_sda = 3;
        }
    } else if (D_001D56C0_sda == 3) {
        D_001D56C0_sda = 0;
        D_001D56C4_sda = 0;
    }
    D_001D56C4_sda++;
    if (D_001D56C0_sda == 0) {
        sce_gs_sync_v(0);
        frame_flip_count++;
    } else if (D_001D56C0_sda == 1) {
        frame_flip_count++;
    } else if (D_001D56C0_sda == 2) {
        if (limit < timer) {
            D_001D56C4_sda = 0;
        }
        if (game_mode_current == 0) {
            pads_update_all();
            gameplay_update();
        } else if (game_mode_current == 2) {
            if (D_L01_001E6DE1[0] == 0) {
                pads_update_all();
                scripted_scene_update();
            }
        }
        pad_rumble_update_mp_l01();
        sce_gs_sync_v(0);
        frame_flip_count++;
    } else if (D_001D56C0_sda == 3) {
        sce_gs_sync_v(0);
        sce_gs_sync_v(0);
        frame_flip_count++;
    }
}
/* localdecomp:end func_L01_003F1478 */

/* localdecomp:start func_L01_003F1600 */

/* Ends a frame in game mode 2: draws an extra frame if the frame ran over its time budget, then
   waits for vertical sync. */
s32 frame_end_scripted_scene(void) {
    s32 limit = 9600;
    s32 result;

    if (display_is_50hz[0] != 0) {
        limit = 11520;
    }
    if (limit < *(volatile s32 *)0x10000800 && D_L01_001E6DE1[0] == 0) {
        pads_update_all();
        scripted_scene_update();
    }
    pad_rumble_update_mp_l01();
    result = sce_gs_sync_v(0);
    frame_flip_count++;
    return result;
}
/* localdecomp:end func_L01_003F1600 */

/* localdecomp:start func_L01_003F1680 */
extern void moby_update_step(void *a, s32 b, void *c);
extern struct CheckpointSavedRecord checkpoint_saved_record;
extern s16 music_primary_track[];
extern u8 camera_flythrough_active;
extern void packet_buffers_reset(void);
extern void func_0013CA28(void);
extern void sound_reset(void);
extern void stream_stop_all(void);
extern void help_reset(void);
extern void level_load_core(s32, s32);
extern void map_reveal_set_disabled(s32);
extern void game_mode_reset(s32);
extern void music_restart_track(s32, s32, s32);
extern void hud_widgets_init(void);
extern void gui_setup(void);
/* Reloads the level's core data and restarts, restoring from the checkpoint record when it is
   valid. */
void level_restart(s32 option) {
    s32 n;
    packet_buffers_reset();
    func_0013CA28();
    snd_Pump();
    sound_reset();
    stream_stop_all();
    n = music_primary_track[0];
    if (checkpoint_saved_record.valid != 0) {
        n = checkpoint_saved_record.unk_C64;
    }
    help_reset();
    level_load_core(0, option);
    map_reveal_set_disabled(0);
    game_mode_reset(0);
    music_restart_track(n, 1, 1024);
    hud_widgets_init();
    gui_setup();
    ((void (*)(void))moby_update_step)();
    camera_flythrough_active = 0;
}
/* localdecomp:end func_L01_003F1680 */

/* localdecomp:start func_L01_003F1740 */
extern void camera_publish_view_l01(s32);

/* Split-screen setup callback for view 0: calls `camera_publish_view_l01`(0), which probably selects
   that player's camera. */
void split_screen_setup_view0(void) {
    camera_publish_view_l01(0);
}
/* localdecomp:end func_L01_003F1740 */

/* localdecomp:start func_L01_003F1760 */
extern void camera_publish_view_003F1760(s32);

/* Split-screen setup callback for view 1: calls `camera_publish_view_l01`(1), which probably selects
   that player's camera. */
void split_screen_setup_view1(void) {
    camera_publish_view_003F1760(1);
}
/* localdecomp:end func_L01_003F1760 */

/* localdecomp:start func_L01_003F1780 */
extern void camera_publish_view();
/* Split-screen setup callback for view 2: makes player 2's camera the view. */
void split_screen_setup_view2(void) {
    ((s32 * (*)(s32))camera_publish_view)(2);
}
/* localdecomp:end func_L01_003F1780 */

/* localdecomp:start func_L01_003F17A0 */
/* Split-screen setup callback for view 3: makes player 3's camera the view. */
void split_screen_setup_view3(void) {
    camera_publish_view(3);
}
/* localdecomp:end func_L01_003F17A0 */

/* localdecomp:start func_L01_003F17C0 */
extern f32 split_screen_view_time_left[2];

/* Writes the indices of the four values at `split_screen_view_time_left` to out in ascending order, overwriting
   each value with 1000000 as it is taken. */
void split_screen_view_order(void *a0, s32 *order) {
    s32 i;
    f32 big = 1000000.0f;
    for (i = 0; i < 4; i++) {
        f32 best = big;
        s32 best_index = -1;
        s32 j;
        for (j = 0; j < 4; j++) {
            if (split_screen_view_time_left[j] < best) {
                best = split_screen_view_time_left[j];
                best_index = j;
            }
        }
        order[i] = best_index;
        split_screen_view_time_left[best_index] = big;
    }
}
/* localdecomp:end func_L01_003F17C0 */

/* localdecomp:start func_L01_003F1850 */
extern s32 current_view_index;
extern void (*D_L01_001DF9C0_003F1850[])(void);
extern void (*D_L01_001DF9D0_003F1850[])(void);
extern s32 D_L01_001E0054_003F1850;
extern f32 frame_load;
extern f32 split_screen_view_time_left_003F1850[2];
extern void view_layout_apply_003F1850(s32);
extern void draw_frame(s32);
extern void packet_wait_flags_003F1850(s32);
extern void packet_buffer_kick_003F1850(void);
extern void packet_buffer_swap_003F1850(void);

/* Draws one split-screen view: runs its setup callback, sets its screen area, renders it,
   records how much of the frame's time budget is left for it and runs its finish callback. */
void split_screen_view_render(s32 view, s32 layout, s32 keep_flag, s32 skip_flush) {
    f32 now;
    f32 elapsed;

    current_view_index = view;
    if (D_L01_001DF9C0_003F1850[view] != 0) {
        D_L01_001DF9C0_003F1850[view]();
    }
    view_layout_apply_003F1850(layout);
    if (keep_flag == 0) {
        D_L01_001E0054_003F1850 = 1;
    }
    now = *(volatile u32 *)0x10000800;
    elapsed = now / (display_is_50hz[0] != 0 ? 11520.0f : 9600.0f);
    draw_frame(view);
    split_screen_view_time_left_003F1850[view] = frame_load - elapsed;
    if (skip_flush == 0) {
        packet_wait_flags_003F1850(1);
        packet_buffer_kick_003F1850();
        packet_buffer_swap_003F1850();
    }
    if (D_L01_001DF9D0_003F1850[view] != 0) {
        D_L01_001DF9D0_003F1850[view]();
    }
}
/* localdecomp:end func_L01_003F1850 */

/* localdecomp:start func_L01_003F19B0 */
/* from rac2-decomp's func_001203C0, renamed */
void func_L01_003F19B0(void) {
}
/* localdecomp:end func_L01_003F19B0 */

/* localdecomp:start func_L01_003F19B8 */
extern void (*D_L01_001DF9C0_003F19B8[])(void);
extern void (*D_L01_001DF9D0_003F19B8[])(void);
extern void split_screen_setup_view0_003F19B8(void);
extern void split_screen_setup_view1_003F19B8(void);
extern void split_screen_setup_view2_003F19B8(void);
extern void split_screen_setup_view3_003F19B8(void);
extern void split_screen_view_order_003F19B8(s32, s32 *);
extern void split_screen_view_render_003F19B8(s32, s32, s32, s32);
extern void func_L01_003F19B0_003F19B8(void);
extern void reticle_markers_clear(s32);
extern void view_layout_apply_003F19B8(s32);
extern void pixel_queries_read_back_003F19B8(void);
extern void game_mode_cooldown_tick_003F19B8(void);
extern void game_mode_apply_003F19B8(void);
extern void packet_wait_flags(s32);
extern void font_textures_invalidate(void);
extern void queue_frame_setup(void);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);
extern s32 screen_is_pending(s32);
extern void front_gui_draw_context(s32);
extern void packet_buffer_kick(void);
extern void packet_buffer_swap(void);
extern void gfx_queue_second_draw_env(void);
extern void gfx_queue_display_copy(s32);
extern void gfx_put_draw_env(void);
extern s32 D_001D52F4;
extern s32 draw_layer_mask;
extern ScreenExtent screen_width;

/* The split-screen frame loop: each frame draws two, three or four views in the order of their
   remaining time, draws the black dividers and waits for vertical sync, until split screen or
   normal play ends. */
void split_screen_loop(void) {
    s32 order[8];
    s32 timer;

    D_L01_001DF9C0_003F19B8[0] = split_screen_setup_view0_003F19B8;
    D_L01_001DF9C0_003F19B8[1] = split_screen_setup_view1_003F19B8;
    D_L01_001DF9C0_003F19B8[2] = split_screen_setup_view2_003F19B8;
    D_L01_001DF9C0_003F19B8[3] = split_screen_setup_view3_003F19B8;
    D_L01_001DF9D0_003F19B8[0] = 0;
    D_L01_001DF9D0_003F19B8[1] = 0;
    D_L01_001DF9D0_003F19B8[2] = 0;
    D_L01_001DF9D0_003F19B8[3] = 0;
    packet_wait_flags(1);
    packet_buffers_reset();
    while (game_mode_current == 0 && split_screen_extra_views != 0) {
        frame_timer_total += *(volatile u32 *)0x10000800;
        *(volatile u32 *)0x10000800 = 0;
        D_001D52F4 = 1;
        snd_Pump();
        pixel_queries_read_back_003F19B8();
        draw_layer_mask = 0xBF;
        switch (split_screen_extra_views) {
        case 1:
            split_screen_view_order_003F19B8(2, &order[0]);
            split_screen_view_render_003F19B8(order[0], order[0] + 1, 1, 0);
            font_textures_invalidate();
            split_screen_view_render_003F19B8(order[1], order[1] + 1, 0, 1);
            break;
        case 2:
            split_screen_view_order_003F19B8(3, &order[4]);
            split_screen_view_render_003F19B8(order[4], order[4] + 3, 1, 0);
            font_textures_invalidate();
            split_screen_view_render_003F19B8(order[5], order[5] + 3, 0, 0);
            font_textures_invalidate();
            split_screen_view_render_003F19B8(order[6], order[6] + 3, 0, 1);
            break;
        case 3:
        default:
            split_screen_view_order_003F19B8(4, &order[0]);
            split_screen_view_render_003F19B8(order[0], order[0] + 6, 1, 0);
            font_textures_invalidate();
            split_screen_view_render_003F19B8(order[1], order[1] + 6, 0, 0);
            font_textures_invalidate();
            split_screen_view_render_003F19B8(order[2], order[2] + 6, 0, 0);
            font_textures_invalidate();
            split_screen_view_render_003F19B8(order[3], order[3] + 6, 0, 1);
            break;
        }
        reticle_markers_clear(0);
        view_layout_apply_003F19B8(0);
        queue_frame_setup();
        packet_set_gs_register(0x47, 0x33001);
        if (split_screen_extra_views == 1) {
            fx_screen_rect(0, screen_width.h >> 1, 0x155, 0x200, 0x80000000UL);
            fx_screen_rect(screen_width.h >> 1, screen_width.h, 0, 0xAA, 0x80000000UL);
            fx_screen_rect((screen_width.h >> 1) - 1, screen_width.h >> 1, 0, 0x200, 0x80000000UL);
        } else if (split_screen_extra_views == 2) {
            fx_screen_rect(screen_width.h >> 1, screen_width.h, 0x100, 0x200, 0x80000000UL);
            fx_screen_rect(0, screen_width.h, 0xFF, 0x100, 0x80000000UL);
            fx_screen_rect((screen_width.h >> 1) - 1, screen_width.h >> 1, 0, 0x200, 0x80000000UL);
        } else {
            fx_screen_rect(0, screen_width.h, 0xFF, 0x100, 0x80000000UL);
            fx_screen_rect((screen_width.h >> 1) - 1, screen_width.h >> 1, 0, 0x200, 0x80000000UL);
        }
        begin_dma_section(0);
        if (screen_is_pending(3) == 0) {
            packet_set_gs_register(0x47, 0x33001);
            font_textures_invalidate();
            front_gui_draw_context(4);
        }
        dma_close_draw_section();
        packet_wait_flags(1);
        packet_buffer_kick();
        packet_buffer_swap();
        game_mode_cooldown_tick_003F19B8();
        func_L01_003F19B0_003F19B8();
        reticle_markers_clear(0);
        {
            s32 limit = 0x2580;
            s32 c = display_is_50hz[0];
            timer = *(volatile s32 *)0x10000800;
            if (c != 0) {
                limit = 0x2D00;
            }
            if (timer < limit) {
                sce_gs_sync_v(0);
            }
        }
        func_L01_003F19B0_003F19B8();
        {
            s32 limit = 0x4B00;
            s32 c = display_is_50hz[0];
            timer = *(volatile s32 *)0x10000800;
            if (c != 0) {
                limit = 0x5A00;
            }
            if (limit < timer) {
                D_001D52F4 = 2;
                reticle_markers_clear(0);
                func_L01_003F19B0_003F19B8();
            }
        }
        game_mode_frames += 1;
        game_mode_apply_003F19B8();
        gfx_queue_second_draw_env();
        gfx_queue_display_copy(1);
        gfx_put_draw_env();
        packet_wait_flags(1);
        sce_gs_sync_v(0);
        frame_flip_count += 1;
        packet_buffer_kick();
        packet_buffer_swap();
    }
}
/* localdecomp:end func_L01_003F19B8 */

/* localdecomp:start func_L01_003F1E68 */
extern void moby_update_chain();
extern s32 frame_counter;

/* Runs the moby update loop with the given arguments and advances the frame counter. */
void moby_update_step(void *a, s32 b, void *c) {
    moby_update_chain(a, b, c);
    frame_counter += 1;
}
/* localdecomp:end func_L01_003F1E68 */

/* localdecomp:start func_L01_003F1E98 */
extern void fast_mem_zero(char *, s32);
extern char cheat_option_values_snapshot[] __attribute__((section(".sdata")));
extern u8 mirror_mode_active __attribute__((section(".sdata")));
extern u8 D_L01_001D548F __attribute__((section(".sdata")));
extern u8 *tie_bounds;
extern s32 tie_total;

/* Optionally clears 19 bytes at `cheat_option_values_snapshot`; if bytes `mirror_mode_active` and D_L01_001D548F
   differ, flips bit 3 of byte 0x1E in every 0x20-byte entry of the table at `tie_bounds`. */
void mirror_mode_apply(s32 clear) {
    s32 i;
    u8 *entry;
    if (clear != 0) {
        fast_mem_zero(cheat_option_values_snapshot, 0x13);
    }
    if (mirror_mode_active != D_L01_001D548F) {
        entry = tie_bounds;
        for (i = 0; i < tie_total; i++) {
            entry[0x1E] ^= 8;
            entry += 0x20;
        }
    }
}
/* localdecomp:end func_L01_003F1E98 */

/* localdecomp:start func_L01_003F1F08 */
/* from rac2-decomp's func_001203C0, renamed */
void func_L01_003F1F08(void) {
}
/* localdecomp:end func_L01_003F1F08 */

/* localdecomp:start func_L01_003F1F10 */
/* from rac2-decomp's func_001203C0, renamed */
void func_L01_003F1F10(void) {
}
/* localdecomp:end func_L01_003F1F10 */

LINKER_REMNANT("asm/levels", func_L01_003F1F18);

/* localdecomp:start func_L01_003F1F20 */
struct Rac2Native_5f824a0e369ccf7b_src_record {
    unsigned char unk_00;
    unsigned char unk_01;
    unsigned char unk_02;
    unsigned char unk_03;
    unsigned short unk_04;
    unsigned short unk_06;
    unsigned short unk_08;
    unsigned short s10;
    unsigned short s12;
    unsigned char e;
    unsigned char f;
};
extern struct Rac2Native_5f824a0e369ccf7b_src_record *rumble_pattern_table[];
int rumble_start();

/* from rac2-decomp's func_L00_002D6900, renamed */
int rumble_start_id(unsigned int pattern_id)
{
    if (pattern_id < 0x62)
        return rumble_start(rumble_pattern_table[pattern_id]);
    return -1;
}
/* localdecomp:end func_L01_003F1F20 */

/* localdecomp:start func_L01_003F1F60 */
extern u8 rumble_pad_table_003F1F60[];

/* Stops all rumble for a pad (or the first one if null): clears the type byte of its eight
   steps. */
void rumble_stop_all(u8 *pad) {
    s32 offset;
    s32 i;
    u8 *step_type;
    u8 slot;

    offset = 0;
    if (pad != 0) {
        slot = pad[0x557];
        if (slot == 0xFF) {
            return;
        }
        offset = pad[0x54C] * 4 + slot;
    }
    offset = (offset << 7) + (s32)rumble_pad_table_003F1F60;
    step_type = (u8 *)offset + 0x70;
    i = 7;
    do {
        *step_type = 0;
        i -= 1;
        step_type -= 0x10;
    } while (i >= 0);
}
/* localdecomp:end func_L01_003F1F60 */

/* localdecomp:start func_L01_003F1FC0 */
extern u8 rumble_pad_table_003F1FC0[];

/* Returns whether rumble step a0 of the pad's record is in use. */
s32 rumble_step_active(s32 step_number, u8 *pad) {
    s32 pad_index;
    u8 *step;

    pad_index = 0;
    if (pad != 0) {
        pad_index = pad[0x54c] * 4 + pad[0x557];
    }
    step = rumble_pad_table_003F1FC0 + (step_number * 16 + pad_index * 128);
    return *step != 0;
}
/* localdecomp:end func_L01_003F1FC0 */

/* localdecomp:start func_L01_003F2000 */
extern u8 rumble_pad_table_003F2000[];

/* Clears the rumble steps of all eight pads. */
void rumble_clear_all(void) {
    s32 i;
    s32 j;
    struct RumbleClearAllStep2 *step;
    for (i = 0; i < 8; i++) {
        step = (struct RumbleClearAllStep2 *)(rumble_pad_table_003F2000 + i * 128);
        for (j = 7; j >= 0; j--) {
            step->unk_00 = 0;
            step->unk_01 = 0;
            step->unk_0A = 0;
            step->unk_0C = 0;
            step->unk_0E = 0;
            step++;
        }
    }
}
/* localdecomp:end func_L01_003F2000 */

/* localdecomp:start func_L01_003F2058 */
extern RumblePadSteps rumble_pad_table[];

/* Starts a rumble pattern on a pad: copies its steps (up to eight, ended by type 255) into free
   steps of the pad's record. Returns -1 if there is not room for all of them, 0 for a pad with
   no slot. */
int rumble_start(RumbleStep *pattern, Ctx *pad)
{
    int pad_index = 0;
    int step_count = 0;
    int i;
    int j;

    if (pad) {
        if (pad->unk_557 == 255)
            return 0;
        pad_index = pad->unk_54C * 4 + pad->unk_557;
    }

    for (step_count = 0; step_count < 8 && pattern[step_count].wave != 255; step_count++)
        ;

    j = 0;
    for (i = 0; i < 8 && j < step_count; i++) {
        if (rumble_pad_table[pad_index].r[i].wave == 0)
            j++;
    }

    if (j != step_count)
        return -1;

    for (j = 0; j < step_count; j++) {
        for (i = 0; i < 8 && rumble_pad_table[pad_index].r[i].wave != 0; i++)
            ;
        if (i < 8) {
            rumble_pad_table[pad_index].r[i].wave = pattern[j].wave;
            rumble_pad_table[pad_index].r[i].sustained = pattern[j].sustained;
            rumble_pad_table[pad_index].r[i].motor = pattern[j].motor;
            rumble_pad_table[pad_index].r[i].scales = pattern[j].scales;
            rumble_pad_table[pad_index].r[i].delay = pattern[j].delay;
            rumble_pad_table[pad_index].r[i].frames_left = pattern[j].frames_left;
            rumble_pad_table[pad_index].r[i].elapsed = pattern[j].elapsed;
            rumble_pad_table[pad_index].r[i].rise_frames = pattern[j].rise_frames;
            rumble_pad_table[pad_index].r[i].fall_frames = pattern[j].fall_frames;
            rumble_pad_table[pad_index].r[i].range = pattern[j].range - pattern[j].base_level;
            rumble_pad_table[pad_index].r[i].base_level = pattern[j].base_level;
            if (rumble_pad_table[pad_index].r[i].rise_frames + rumble_pad_table[pad_index].r[i].fall_frames == 0)
                rumble_pad_table[pad_index].r[i].rise_frames++;
        }
    }
    return i;
}
/* localdecomp:end func_L01_003F2058 */

/* localdecomp:start func_L01_003F2278 */

/* Releases a pad's sustained rumble steps: clears their sustain flag and remaining time so they
   end. */
void rumble_stop(s32 unused, void *pad) {
    s32 pad_index = 0;
    s32 n;
    struct RumbleStopStep *step;

    if (pad != 0) {
        u8 slot = ((u8 *)pad)[0x557];
        if (slot == 0xFF) {
            return;
        }
        pad_index = ((u8 *)pad)[0x54C] * 4 + slot;
    }
    n = 7;
    step = (struct RumbleStopStep *)((u8 *)rumble_pad_table + (pad_index << 7));
    do {
        n -= 1;
        if (step->unk_01 != 0) {
            step->unk_01 = 0;
            step->unk_06 = 0;
        }
        step += 2;
    } while (n >= 0);
}
/* localdecomp:end func_L01_003F2278 */

/* localdecomp:start func_L01_003F22D8 */

/* Advances a pad's rumble steps one frame and writes the two motor levels to out: levels of
   additive steps are averaged per motor, then scaled by the average of the scaling steps (out of
   255). Returns the number of active steps. */
s32 rumble_mix_motors(s32 *motors, Ctx *pad) {
    s32 sums[3][4];
    s32 *scale_counts;
    s32 *add_counts;
    s32 i;
    s32 active;
    s32 pad_index;

    pad_index = 0;
    active = 0;
    if (pad) {
        if (pad->unk_557 == 255) {
            return 0;
        }
        pad_index = pad->unk_54C * 4 + pad->unk_557;
    }
    scale_counts = sums[1];
    add_counts = sums[2];
    for (i = 0; i < 2; i++) {
        motors[i] = 0;
        sums[0][i] = 0;
        sums[1][i] = 0;
        sums[2][i] = 0;
    }
    for (i = 0; i < 8; i++) {
        RumbleStep *step;
        s32 phase;
        s32 level;

        step = &rumble_pad_table[pad_index].r[i];
        if (step->wave == 0) {
            continue;
        }
        active++;
        if (step->sustained == 0) {
            if (step->frames_left-- <= 0) {
                step->wave = 0;
            }
        }
        if (step->delay != 0) {
            step->delay--;
            continue;
        }
        level = 0;
        step->elapsed++;
        /* Wave types: 1 square, 2 triangle, 3 rising ramp, 4 falling ramp, 5 cosine. */
        phase = step->elapsed % (step->rise_frames + step->fall_frames);
        switch (step->wave) {
        case 0:
            break;
        case 1:
            if (phase < step->rise_frames) {
                level = step->range + step->base_level;
            } else {
                level = step->base_level;
            }
            break;
        case 2:
            if (phase < step->rise_frames) {
                level = (step->range * phase) / step->rise_frames;
            } else {
                level = (step->range * (step->fall_frames + step->rise_frames - phase)) / step->fall_frames;
            }
            level = level + step->base_level;
            break;
        case 3:
            if (phase < step->rise_frames) {
                level = (step->range * phase) / step->rise_frames + step->base_level;
            }
            break;
        case 4:
            if (phase >= step->rise_frames) {
                level = (step->range * (step->fall_frames + step->rise_frames - phase)) / step->fall_frames + step->base_level;
            }
            break;
        case 5: {
            f32 f;
            f32 g;
            if (phase < step->fall_frames) {
                f = (f32)phase * 3.1415927f / (f32)step->fall_frames;
            } else {
                f = 3.1415927f - (f32)(phase - step->fall_frames) * 3.1415927f / (f32)step->rise_frames;
            }
            f = fast_cos(f);
            g = (f32)step->range;
            level = (s32)((f * g + g) * 0.5f) + step->base_level;
            if (level >= 256) {
                level = 255;
            }
            break;
        }
        }
        if (step->scales != 0) {
            sums[0][step->motor] = sums[0][step->motor] + level;
            { s32 *t = scale_counts + step->motor; *t = *t + 1; }
        } else {
            motors[step->motor] = motors[step->motor] + level;
            { s32 *t = add_counts + step->motor; *t = *t + 1; }
        }
    }
    for (i = 0; i < 2; i++) {
        if (add_counts[i] != 0) {
            motors[i] = motors[i] / add_counts[i];
        }
        if (scale_counts[i] != 0) {
            sums[0][i] = sums[0][i] / scale_counts[i];
            motors[i] = motors[i] * sums[0][i] / 255;
        }
    }
    return active;
}
/* localdecomp:end func_L01_003F22D8 */

/* localdecomp:start func_L01_003F26E0 */
typedef struct RumbleLevels {
    s32 v;
    u8 b;
} RumbleLevels;
extern struct Pad D_001CD0C0[8];
extern u8 pad_rumble_enabled[];
__asm__(".extern D_L01_001D5FC8_003F26E0, 4");
extern s32 D_L01_001D5FC8_003F26E0;
extern s32 rumble_mix_motors_003F26E0(RumbleLevels *, struct Pad *);

/* Updates the rumble of every pad in use (and whose byte at `pad_rumble_enabled` is set), pulsing the
   first motor in proportion to its level and setting the second one's level directly. */
void pad_rumble_update_mp_l01(void)
{
    s32 i;
    s32 *pulse_sum = &D_L01_001D5FC8_003F26E0;
    for (i = 0; i < 8; i++) {
        struct Pad *pad = &D_001CD0C0[i];
        if (pad->set_up != 0) {
            RumbleLevels levels;
            rumble_mix_motors_003F26E0(&levels, pad);
            if (pad_rumble_enabled[i] != 0) {
                s32 s = pulse_sum[i] + levels.v;
                pulse_sum[i] = s;
                if (s >= 0x100) {
                    pad->small_motor = 1;
                    pulse_sum[i] = s - 0xFF;
                } else {
                    pad->small_motor = 0;
                }
                pad->large_motor = levels.b;
            }
        } else {
            pad->small_motor = 0;
            pad->large_motor = 0;
        }
    }
}
/* localdecomp:end func_L01_003F26E0 */
