#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001df950.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "names/levels/single/d_l01_00237800.h"
#include "names/variants/levels/shared/camera/camera_scripted_init.h"
#include "vu0.h"

typedef struct { u8 pad[28]; u8 *p; } E_3EAB98;
typedef struct {
    u8 pad0[56];
    u8 started;
    u8 finished;
    u8 pad3A[8];
    s8 state;
    s8 state_type;
} Info_003EBD50;
typedef struct {
    u8 pad0[28];
    Info_003EBD50 *info;
} Ent_003EBD50;
typedef struct {
    u8 pad0[124];
    u8 priority;
    u8 pad7D;
    s16 ending;
    u8 pad80[4];
    s16 record_index;
    s16 mode;
} Obj_003EBD50;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0[512];
    u8 look_matrix[48];
    u128_t look_position;
    u8 pad240[675 - 576];
    u8 b2A3;
    u8 pad2A4[696 - 676];
    f32 f2B8;
    u8 pad2BC[712 - 700];
    f32 f2C8;
    u8 pad2CC[1120 - 716];
} Ent003EC730;
typedef int u128_3EC828 __attribute__((mode(TI)));
typedef struct { u8 p0[0x200]; u8 b200[0x30]; u128_3EC828 q230; u8 pad[0x460 - 0x240]; } E_3EC828;
typedef struct { u8 p0[0x30]; u128_3EC828 q30; u8 p40[0x54]; s32 w94; } M_3EC828;
typedef int s128_003ED620 __attribute__((mode(TI)));
typedef struct {
    u8 pad[128];
} E_003ED620;
typedef struct {
    s32 f0;
    s32 f4;
} H_003ED620;
typedef struct {
    u8 pad[8];
    H_003ED620 *h;
} Obj_003ED620;
extern s128_003ED620 camera_position[];
extern E_003ED620 sound_slots_base[];
typedef struct { s32 x0; u8 pad4[0xC64 - 4]; s32 xC64; } G_3EF740;

typedef struct {
    u8 pad0[0x7D];
    u8 f7D;
    s16 ending;
    u8 pad80[0x86 - 0x80];
    s16 mode;
    u8 pad88[0x94 - 0x88];
    s32 w94;
} Obj_003EC990;
typedef struct {
    u8 pad0[0xFC];
    s32 xFC;
    s32 x100;
} Sub_003EC990;

typedef struct {
    u8 wave, sustained, motor, scales;
    s16 delay, frames_left, elapsed, rise_frames, fall_frames;
    u8 range, base_level;
} RumbleStep;
typedef struct {
    u8 pad[0x54C];
    u8 b54C;
    u8 pad54D[0x557 - 0x54D];
    u8 b557;
} Ctx_003F2058;
typedef struct {
    RumbleStep r[8];
} RumblePadSteps;

/* localdecomp:start func_L01_003EB9C8 */
extern void matrix_from_angles(void *, void *);
extern void copy_matrix_rows3(void *, void *);
/* Init for the scripted camera (mode 5): sets the default spring settings for position and
   angles, sets the camera's matrix from its angles and clears its ending state. */
void func_L01_003EB9C8(u8 *camera) {
    u8 rotation[64] __attribute__((aligned(16)));
    u8 *vars;
    u8 *swing_spring;
    *(s32 *)(*(u8 **)(camera + 112) + 192) = 4;
    swing_spring = *(u8 **)(camera + 112) + 48;
    *(f32 *)(swing_spring + 32) = 0.05f;
    *(f32 *)(swing_spring + 36) = 0.3f;
    *(f32 *)(swing_spring + 40) = 1.0f;
    *(s16 *)(swing_spring + 44) = 1;
    qzero(swing_spring);
    vars = *(u8 **)(camera + 112);
    qzero(vars);
    *(f32 *)(vars + 24) = 1.0f;
    *(s16 *)(vars + 28) = 1;
    *(f32 *)(vars + 16) = 0.3f;
    *(f32 *)(vars + 20) = 0.3f;
    matrix_from_angles(rotation, camera + 64);
    copy_matrix_rows3(camera, rotation);
    *(s16 *)(camera + 126) = 0;
}
/* localdecomp:end func_L01_003EB9C8 */

/* localdecomp:start func_L01_003EBA68 */
extern char *camera_instance_table_003EBA68;
extern u8 camera_hero_copies[];
extern s32 func_L01_0040DFC0_003EBA68(void *);
extern void vec_lerp_cosine_eased(void *, void *, void *, f32);
extern void angles_lerp_cosine_eased(void *, void *, void *, f32);
extern void position_to_spherical(void *, void *, void *);
extern f32 func_L01_0040F440_003EBA68(f32, f32);
extern f32 func_L01_00445320_003EBA68(f32, f32, f32);
extern f32 func_L01_004453B8_003EBA68(f32, f32, f32);
extern f32 scalar_cubic(f32, f32, f32, f32, f32);
extern void spherical_to_position(void *, void *, void *);
extern f32 func_L01_003F3520_003EBA68(void *, f32, f32, f32, f32, f32);
extern f32 func_L01_003F35B0_003EBA68(void *, f32, f32, f32, f32, f32);
extern void func_L01_0040EB88_003EBA68(void *, void *);
extern void func_L01_0040EDF0_003EBA68(void *, void *);
extern void frame_draw_callback_add_003EBA68(void *, void *);
extern void draw_screen_overlay(void);

/* Moves the scripted camera towards its goal position and angles according to its kind: 1 and 4
   snap, 2 blends over a timer, 3 swings around the hero in polar coordinates, and any other
   springs towards it. It then rebuilds the camera's matrix and, if the record asks, queues the
   screen warp. */
void camera_scripted_move(u8 *camera) {
    f32 mtx[16] __attribute__((aligned(16)));
    u8 *vars = *(u8 **)(camera + 0x70);
    u8 *record = *(u8 **)(camera_instance_table_003EBA68 + *(s16 *)(camera + 0x84) * 32 + 28);
    u8 *swing_spring = vars + 0x30;
    f32 *goal = (f32 *)(vars + 0x80);
    s32 *timer = (s32 *)(vars + 0xE0);
    u8 kind = camera[0x88];

    if (kind == 1 || kind == 4) {
        *(u128_t *)(camera + 0x30) = *(u128_t *)(vars + 0x80);
        *(u128_t *)(camera + 0x40) = *(u128_t *)(vars + 0x90);
    } else if (kind == 2) {
        f32 n, t;
        func_L01_0040DFC0_003EBA68(timer);
        n = timer[1];
        t = (f32)(timer[1] - timer[0]) / n;
        vec_lerp_cosine_eased(camera + 0x30, camera + 0x30, goal, t);
        angles_lerp_cosine_eased(camera + 0x40, camera + 0x40, vars + 0x90, t);
    } else if (kind == 3) {
        f32 goal_turn, hero_turn, t, n;
        f32 *orbit;
        u8 *hero_data;
        u8 *ratchet;

        if (func_L01_0040DFC0_003EBA68(timer) != 0) {
            *(u128_t *)(camera + 0x30) = *(u128_t *)(vars + 0x80);
            *(u128_t *)(camera + 0x40) = *(u128_t *)(vars + 0x90);
        } else {
            orbit = (f32 *)timer;
            n = timer[1];
            t = (f32)(timer[1] - timer[0]) / n;
            hero_data = camera_hero_copies + *(s32 *)(camera + 0x94) * 0x460;
            position_to_spherical(vars + 0xE8, goal, hero_data + 0x40);
            goal_turn = func_L01_0040F440_003EBA68(orbit[2], orbit[7]);
            hero_turn = func_L01_0040F440_003EBA68(goal[6], *(f32 *)(camera_hero_copies + *(s32 *)(camera + 0x94) * 0x460 - 0x138));
            /* When the two turns go opposite ways by more than 20 degrees, probably to avoid
               swinging round the wrong side. */
            if ((goal_turn > 0.34906584f && hero_turn < -0.34906584f) || (goal_turn < -0.34906584f && hero_turn > 0.34906584f)) {
                f32 d = orbit[2] - orbit[7];
                if ((d < 0.0f && 0.0f < hero_turn) || (0.0f < d && hero_turn < 0.0f)) {
                    d = -d;
                }
                orbit[7] += func_L01_00445320_003EBA68(0.0f, d, t);
            } else {
                orbit[7] = func_L01_004453B8_003EBA68(orbit[7], orbit[2], t);
            }
            orbit[9] += (orbit[4] - orbit[9]) * scalar_cubic(orbit[17], 0.0f, 1.0f, orbit[18], t);
            orbit[8] = func_L01_004453B8_003EBA68(orbit[8], orbit[3], t);
            ratchet = camera_hero_copies + *(s32 *)(camera + 0x94) * 0x460;
            vec_lerp_cosine_eased(orbit + 12, orbit + 12, ratchet + 0x40, t);
            spherical_to_position(camera + 0x30, orbit + 7, orbit + 12);
            angles_lerp_cosine_eased(camera + 0x40, camera + 0x40, goal + 4, t);
        }
    } else {
        if (*(s16 *)(vars + 0x1C) == 1) {
            *(f32 *)(camera + 0x30) = func_L01_003F3520_003EBA68(vars, *(f32 *)(camera + 0x30), goal[0], *(f32 *)(vars + 0x10), *(f32 *)(vars + 0x14), *(f32 *)(vars + 0x18));
            *(f32 *)(camera + 0x34) = func_L01_003F3520_003EBA68(vars + 4, *(f32 *)(camera + 0x34), goal[1], *(f32 *)(vars + 0x10), *(f32 *)(vars + 0x14), *(f32 *)(vars + 0x18));
            *(f32 *)(camera + 0x38) = func_L01_003F3520_003EBA68(vars + 8, *(f32 *)(camera + 0x38), goal[2], *(f32 *)(vars + 0x10), *(f32 *)(vars + 0x14), *(f32 *)(vars + 0x18));
        }
        if (*(s16 *)(swing_spring + 0x2C) == 1) {
            *(f32 *)(camera + 0x40) = func_L01_003F35B0_003EBA68(swing_spring, *(f32 *)(camera + 0x40), goal[4], *(f32 *)(swing_spring + 0x20), *(f32 *)(swing_spring + 0x24), *(f32 *)(swing_spring + 0x28));
            *(f32 *)(camera + 0x44) = func_L01_003F35B0_003EBA68(vars + 0x34, *(f32 *)(camera + 0x44), goal[5], *(f32 *)(swing_spring + 0x20), *(f32 *)(swing_spring + 0x24), *(f32 *)(swing_spring + 0x28));
            *(f32 *)(camera + 0x48) = func_L01_003F35B0_003EBA68(vars + 0x38, *(f32 *)(camera + 0x48), goal[6], *(f32 *)(swing_spring + 0x20), *(f32 *)(swing_spring + 0x24), *(f32 *)(swing_spring + 0x28));
        }
    }
    func_L01_0040EB88_003EBA68(mtx, camera + 0x40);
    func_L01_0040EDF0_003EBA68(camera, mtx);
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
extern void camera_scripted_move(u8 *a0);
extern void camera_move_collide(void *a0, u8 *a1, f32 f12);
/* Per-frame update of the scripted camera (mode 5): keeps the no-look timer at 2 and moves the
   camera; if the flag at pvars+0x120 is set it also clears camera byte +0x89 and resolves the
   position against camera collision with radius 0.5. */
void func_L01_003EBED8(u8 *camera) {
    u8 *timer = *(u8 **)(camera + 112) + 224;
    no_look_timer[0] = 2;
    camera_scripted_move(camera);
    if (*(s32 *)(timer + 64) != 0) {
        camera[137] = 0;
        camera_move_collide(*(void **)(camera + 148), camera + 48, 0.5f);
    }
}
/* localdecomp:end func_L01_003EBED8 */

/* localdecomp:start func_L01_003EBF38 */
/* Per-frame check slot of the scripted camera (mode 5); does nothing. */
void camera_scripted_check(void) {

}
/* localdecomp:end func_L01_003EBF38 */

/* localdecomp:start func_L01_003EBF40 */
typedef int q_3EBF40 __attribute__((mode(TI)));
typedef struct {
    s32 x0;
    f32 x4;
    f32 x8;
    s32 xC;
} CameraSwingAngleSpring;
typedef struct {
    q_3EBF40 x0;
    f32 x10;
    f32 x14;
    s32 x18;
    s16 h1C;
    s16 h1E;
    u8 pad20[0x10];
    CameraSwingAngleSpring s;
} CameraSwingPositionSpring;
typedef struct {
    u8 pad0[0x30];
    f32 x30;
    f32 x34;
    s32 x38;
    s32 x3C;
    s32 x40;
    s32 x44;
    f32 x48;
    f32 x4C;
    u8 pad50[8];
    f32 x58;
    f32 x5C;
} CameraSwingAim;
typedef struct {
    f32 x0;
    f32 x4;
    u8 pad8[8];
    f32 x10;
    f32 x14;
} CameraSwingFollow;
typedef struct {
    f32 x0;
    s32 x4;
    void *x8;
} CameraSwingAnchor;
typedef struct {
    CameraSwingPositionSpring p0;
    CameraSwingAim q;
    CameraSwingFollow a;
    CameraSwingAnchor t;
} CameraSwingVars;
typedef struct {
    q_3EBF40 x0;
    q_3EBF40 x10;
    q_3EBF40 x20;
    q_3EBF40 x30;
} S_3EBF40_003EBF40;
typedef struct {
    u8 pad0[0xF0];
    s32 xF0;
    u8 padF4[0x100 - 0xF4];
    s32 x100;
    u8 pad104[0x138 - 0x104];
    u8 *x138;
    f32 x13C;
} CameraSwingHeroData;
typedef struct {
    u8 pad0[0x54];
    S_3EBF40_003EBF40 *x54;
    u8 pad58[0x150 - 0x58];
    CameraSwingHeroData b;
    u8 pad290[0x2A0 - 0x290];
    s16 h2A0;
    u8 pad2A2;
    u8 b2A3;
    u8 pad2A4[0x324 - 0x2A4];
    s32 x324;
} E_3EBF40_003EBF40;
typedef struct {
    q_3EBF40 x0;
    q_3EBF40 x10;
    q_3EBF40 x20;
    q_3EBF40 x30;
    q_3EBF40 x40;
    u8 pad50[0x20];
    CameraSwingVars *pv;
    u8 pad74[0x7E - 0x74];
    s16 h7E;
    u8 pad80[0x94 - 0x80];
    s32 w94;
} CameraSwingCamera;
extern Ent003EC730 camera_transform_003EBF40[];
extern f32 func_L01_0040E8F8_003EBF40(f32);
extern f32 func_L01_0040E910_003EBF40(f32);
extern void func_L01_0040E620_003EBF40(void *, void *, f32);
extern f32 func_L01_0040E9C0_003EBF40(f32, f32);

/* Init for the swing and grapple camera (mode 7): sets spring and follow settings, takes over
   the current game camera's position and matrix, and aims the yaw along the hero's swing (states
   43 and 44) or towards the anchor. */
void camera_swing_init(u8 *camera_object) {
    CameraSwingCamera *camera = (CameraSwingCamera *)camera_object;
    E_3EBF40_003EBF40 *player_camera = (E_3EBF40_003EBF40 *)&camera_transform_003EBF40[camera->w94];
    CameraSwingVars *vars = camera->pv;
    CameraSwingAim *swing = &vars->q;
    CameraSwingHeroData *hero_data = &player_camera->b;
    CameraSwingVars *pv2;
    CameraSwingAnchor *t;
    CameraSwingFollow *follow;
    CameraSwingPositionSpring *position_spring;
    CameraSwingAngleSpring *swing_spring;
    CameraSwingVars *pb;

    swing->x4C = 1.5f;
    swing->x48 = 0.20943952f;
    swing->x58 = 0.0017453292f;
    swing->x5C = -0.004363323f;
    swing->x40 = 0;
    swing->x44 = hero_data->xF0;
    follow = &camera->pv->a;
    follow->x0 = 4.64f;
    follow->x4 = 0.5f;
    follow->x10 = 2.0f;
    follow->x14 = 0.05f;
    position_spring = &camera->pv->p0;
    qzero(&position_spring->x0);
    position_spring->x10 = 0.01f;
    position_spring->x14 = 0.3f;
    position_spring->h1E = 100;
    position_spring->h1C = 0;
    position_spring->x18 = 0;
    pb = camera->pv;
    swing_spring = &pb->p0.s;
    swing_spring->x4 = 0.02f;
    swing_spring->x8 = 0.2f;
    swing_spring->xC = 0;
    pb->p0.s.x0 = 0;
    pv2 = camera->pv;
    t = &pv2->t;
    t->x4 = 0;
    camera->x30 = player_camera->x54->x30;
    camera->x0 = player_camera->x54->x0;
    camera->x10 = player_camera->x54->x10;
    camera->x20 = player_camera->x54->x20;
    camera->x40 = camera->x0;
    camera->h7E = 0;
    if ((u32)(hero_data->x100 - 0x2B) < 2) {
        pv2->t.x0 = hero_data->x13C;
        t->x8 = hero_data->x138;
        swing->x30 = func_L01_0040E8F8_003EBF40(pv2->t.x0);
        swing->x34 = func_L01_0040E910_003EBF40(pv2->t.x0);
        swing->x38 = 0;
    } else {
        vec_sub_ba(&swing->x30, hero_data->x138 + 0x10, &camera->x30);
        swing->x38 = 0;
        swing->x3C = 0;
        func_L01_0040E620_003EBF40(&swing->x30, &swing->x30, 1.0f);
        pv2->t.x0 = func_L01_0040E9C0_003EBF40(swing->x30, swing->x34);
        t->x8 = hero_data->x138;
    }
    player_camera->b2A3 = 2;
    player_camera->h2A0 = 1;
    ((E_3EBF40_003EBF40 *)&camera_transform_003EBF40[camera->w94])->x324 = 50;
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

/* Places the swing and grapple camera. While swinging (hero state 43) it turns the yaw towards
   the next swing target in the anchor's moby group (in some levels only), otherwise along the
   hero's facing; then it puts the camera behind the hero at the follow distance and height. */
void camera_swing_follow(u8 *camera)
{
    vu0_v4 position;
    vu0_v4 to_node;
    vu0_v4 direction;
    vu0_v4 facing;
    u8 *vars;
    u8 *swing;
    u8 *player_camera;
    u8 *hero_data;
    f32 *yaw;
    f32 *follow;
    u8 *anchor;
    u8 *t0;
    u8 *next_node;
    u8 *node;
    u16 *node_list;
    f32 d;
    f32 lim;
    f32 distance;
    f32 height;
    f32 best_score;
    f32 ahead;
    f32 score;

    vars = *(u8 **)(camera + 0x70);
    player_camera = camera_transform_003EC1A0 + *(s32 *)(camera + 0x94) * 0x460;
    swing = vars + 0x40;
    hero_data = player_camera + 0x150;
    follow = (f32 *)(vars + 0xA0);
    yaw = (f32 *)(vars + 0xB8);
    t0 = *(u8 **)(hero_data + 0x138);
    if (t0 != 0 && *(s32 *)(hero_data + 0x100) == 0x2B) {
        d = *(f32 *)(t0 + 0x18) - *(f32 *)(hero_data + 0x48);
        lim = *(f32 *)(hero_data + 0x140);
        if (lim < d) {
            d = *(f32 *)(hero_data + 0x140);
        } else if (d < 0.0f) {
            d = 0.0f;
        }
        d /= *(f32 *)(hero_data + 0x140);
        height = d + d;
        distance = d + 3.65f;
    } else {
        distance = 4.64f;
        height = 2.0f;
    }
    approach_float(*(u8 **)(*(u8 **)(player_camera + 0x50) + 0x70) + 0xA0, distance, 0.16000001f);
    approach_float(*(u8 **)(*(u8 **)(player_camera + 0x50) + 0x70) + 0xB0, height, 0.080000006f);
    approach_float(*(u8 **)(*(u8 **)(player_camera + 0x50) + 0x70) + 0x8C, height - 0.5f, 0.16000001f);
    if (*(s32 *)(hero_data + 0x100) == 0x2B) {
        if ((level_current_veldin_003EC1A0 != 0xE && level_current_veldin_003EC1A0 != 7 && level_current_veldin_003EC1A0 != 9)
            || ((anchor = *(u8 **)(hero_data + 0x138)) != 0 && anchor[0x21] == 0xFF)) {
            *yaw = camera_angle_spring_003EC1A0(*yaw, *(f32 *)(hero_data + 0x58), yaw + 1, 0.00125f, 0.175f, 0.0f);
        } else {
            next_node = 0;
            best_score = 1000.0f;
            node_list = moby_groups[anchor[0x21]];
            if (node_list != 0) {
                do {
                    node = moby_array_003EC1A0 + ((*node_list & 0x7FFF) << 8);
                    if (node != anchor) {
                        /* Only these moby classes count as further swing targets. */
                        if (*(s16 *)(node + 0xAA) == 0x323 || *(s16 *)(node + 0xAA) == 0x2F6 || *(s16 *)(node + 0xAA) == 0x19C4) {
                            vec_sub_ab(&to_node, node + 0x10, anchor + 0x10);
                            vec_set_length(&direction, &to_node, 1.0f);
                            facing.x = fast_cos(*(f32 *)(hero_data + 0x58));
                            facing.y = fast_sin(*(f32 *)(hero_data + 0x58));
                            facing.z = 0.0f;
                            ahead = vec3_dot(&direction, &facing);
                            if (0.0f < ahead) {
                                score = vec_length(&to_node) - ahead * 10.0f;
                                if (score < best_score) {
                                    next_node = node;
                                    best_score = score;
                                }
                            }
                        }
                    }
                } while (*(s16 *)node_list++ >= 0);
            }
            if (next_node != 0) {
                vec_sub_ab(&to_node, next_node + 0x10, anchor + 0x10);
                *yaw = camera_angle_spring_003EC1A0(*yaw, fast_atan2(to_node.x, to_node.y), yaw + 1, 0.00125f, 0.175f, 0.0f);
            } else if (*(s32 *)(swing + 0x40) == 1) {
                *yaw = camera_angle_spring_003EC1A0(*yaw, *(f32 *)(*(u8 **)(swing + 0x44) + 0xF8), yaw + 1, 0.00125f, 0.175f, 0.0f);
            } else {
                *yaw = camera_angle_spring_003EC1A0(*yaw, *(f32 *)(hero_data + 0x58), yaw + 1, 0.00125f, 0.175f, 0.0f);
            }
        }
    } else if (*(s32 *)(hero_data + 0x100) == 0x24) {
        if (*(s32 *)(swing + 0x40) == 1) {
            *yaw = camera_angle_spring_003EC1A0(*yaw, *(f32 *)(*(u8 **)(swing + 0x44) + 0xF8), yaw + 1, 0.00125f, 0.175f, 0.0f);
        } else {
            *yaw = camera_angle_spring_003EC1A0(*yaw, *(f32 *)(hero_data + 0x58), yaw + 1, 0.00125f, 0.175f, 0.0f);
        }
    }
    *(f32 *)(swing + 0x30) = fast_cos(*yaw);
    *(f32 *)(swing + 0x34) = fast_sin(*yaw);
    *(s32 *)(swing + 0x38) = 0;
    *(f32 *)(swing + 0x3C) = *(f32 *)(swing + 0x38);
    vec_set_length(&position, swing + 0x30, -*follow);
    position.z = position.z + follow[4];
    vec_add_ba(&position, &position, hero_data + 0x40);
    if (timer_tick_short(vars + 0x1E) != 0) {
        *(vu0_q *)(camera + 0x30) = *(vu0_q *)&position;
    } else {
        *(vu0_q *)(camera + 0x30) = *(vu0_q *)&position;
    }
}
/* localdecomp:end func_L01_003EC1A0 */

/* localdecomp:start func_L01_003EC650 */
extern Ent003EC730 camera_transform_003EC650[];
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 fast_asin(f32);
extern f32 camera_angle_spring(void *, f32, f32, f32, f32, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_rotate_axis(void *, void *, void *, f32);

/* Turns the swing camera's matrix so that it pitches towards a point above the hero (eased in
   while he is in state 36), then re-squares the matrix against the player's up axis. */
void camera_swing_aim(u8 *camera)
{
    u8 *player_camera = (u8 *)&camera_transform_003EC650[*(s32 *)(camera + 0x94)];
    u8 *vars = *(u8 **)(camera + 0x70);
    f32 *pitch_blend = (f32 *)(vars + 0x30);
    vu0_v4 target;
    vu0_v4 to_target;
    vu0_v4 axis;
    f32 angle;
    f32 turn;

    target = *(vu0_v4 *)(player_camera + 0x190);
    player_camera += 0x150;
    target.z += *(f32 *)(vars + 0x8C);
    vec_sub_ba(&to_target, &target, camera + 0x30);
    vec_set_length(&to_target, &to_target, 1.0f);
    angle = 1.5707964f - fast_asin(vec3_dot(&to_target, camera));
    if (*(s32 *)(player_camera + 0x100) == 0x24) {
        *pitch_blend += 0.017f;
        if (1.0f < *pitch_blend) {
            *pitch_blend = 1.0f;
        }
        turn = angle * *pitch_blend;
    } else {
        turn = camera_angle_spring(pitch_blend, 0.0f, angle, 0.02f, 0.175f, 0.0f);
    }
    vec3_cross(&axis, &to_target, camera + 0x40);
    vec_rotate_axis(camera, camera + 0x40, &axis, turn);
    vec_set_length(camera + 0x40, camera, 1.0f);
    *(vu0_v4 *)camera = *(vu0_v4 *)(camera + 0x40);
    vec3_cross(camera + 0x10, camera, &camera_transform_003EC650[*(s32 *)(camera + 0x94)].pad0[0x60] + 0x20);
    vec_set_length(camera + 0x10, camera + 0x10, 1.0f);
    vec3_cross(camera + 0x20, camera + 0x10, camera);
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
extern void camera_swing_init(u8 *);
extern void camera_swing_place_and_aim_003EC8A0(void *);
extern void camera_move_collide(void *a0, u8 *a1, f32 f12);
/* Per-frame update of the swing and grapple camera (mode 7): re-initializes it when the hero
   swings to a different anchor, then places and aims it and resolves camera collision. */
void camera_swing_update(u8 *camera) {
    u8 *player_camera;
    u8 *hero_data;
    u8 *swing_state;
    s32 ratchet_state;
    player_camera = camera_transform_003EC8A0 + *(s32 *)(camera + 148) * 1120;
    hero_data = player_camera + 336;
    swing_state = *(u8 **)(camera + 112) + 184;
    ratchet_state = *(s32 *)(hero_data + 256);
    if (ratchet_state == 43 || (u32)(ratchet_state - 35) < 3) {
        if (*(s32 *)(swing_state + 8) != *(s32 *)(hero_data + 312)) {
            *(u128_t *)(*(u8 **)(player_camera + 84) + 48) = *(u128_t *)(camera + 48);
            *(u128_t *)*(u8 **)(player_camera + 84) = *(u128_t *)camera;
            *(u128_t *)(*(u8 **)(player_camera + 84) + 16) = *(u128_t *)(camera + 16);
            *(u128_t *)(*(u8 **)(player_camera + 84) + 32) = *(u128_t *)(camera + 32);
            camera_swing_init(camera);
            *(s32 *)(camera_transform_003EC8A0 + *(s32 *)(camera + 148) * 1120 + 804) = 37;
        }
    }
    camera_swing_place_and_aim_003EC8A0(camera);
    camera_move_collide(*(void **)(camera + 148), camera + 48, 0.5f);
    *(s32 *)(*(u8 **)(camera + 112) + 128) = 0;
}
/* localdecomp:end func_L01_003EC8A0 */

/* localdecomp:start func_L01_003EC990 */
extern Ent003EC730 camera_transform[];

/* Per-frame check of the swing and grapple camera: when the requested camera mode is no longer
   this one (and the hero state is not 6), marks the camera as ending with state 3. */
void camera_swing_check(Obj_003EC990 *camera) {
    u8 *player_camera = (u8 *)camera_transform + camera->w94 * 0x460;
    Sub_003EC990 *hero_data = (Sub_003EC990 *)(player_camera + 0x150);
    if (hero_data->xFC != camera->mode && hero_data->x100 != 6) {
        camera->f7D = 0;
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
    record = *(unsigned char **)(camera_instance_table + record_index * 0x20 + 0x1C);
    record[0x38] = 1;
    record[0x39] = 0;
}
/* localdecomp:end func_L01_003EC9E0 */

/* localdecomp:start func_L01_003ECA10 */
extern char *camera_instance_table;
/* Returns 1 when a path camera's record has been initialized and is marked finished. */
int camera_flythrough_finished(int record_index) {
    unsigned char *record = *(unsigned char **)(camera_instance_table + record_index * 32 + 28);
    int result = 0;
    if (record[68]) {
        result = record[57] != 0;
    }
    return result;
}
/* localdecomp:end func_L01_003ECA10 */

LINKER_REMNANT("asm/levels", func_L01_003ECA40);

/* localdecomp:start func_L01_003ECA48 */
extern char *camera_instance_table;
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
s32 camera_flythrough_trigger(u8 *camera) {
    u8 *record = (*(E_3EAB98 * *)&camera_instance_table)[*(s16 *)(camera + 0x84)].p;
    u8 *polygon;

    if (*(s32 *)(record + 160) != -1) {
        if (progress_flags[level_current][*(s32 *)(record + 160)] & 0x80) {
            return 0;
        }
    }
    if (*(s32 *)(record + 12) >= 0) {
        if (point_in_cuboid(hero_position, *(s32 *)(record + 12), 0)) {
            return 1;
        }
    } else if (*(s32 *)(record + 16) >= 0) {
        if (point_in_cylinder(hero_position, *(s32 *)(record + 16))) {
            return 1;
        }
    } else if (*(s32 *)(record + 8) >= 0) {
        if (point_in_sphere(hero_position, *(s32 *)(record + 8))) {
            return 1;
        }
    } else if (*(s32 *)(record + 20) >= 0) {
        polygon = map_path_table[*(s32 *)(record + 20)];
        if (point_in_polygon_xy(hero_position, polygon + 16, *(s32 *)polygon)) {
            return 1;
        }
    } else {
        if (record[56] != 0 && record[57] == 0) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003ECA48 */

/* localdecomp:start func_L01_003ECB58 */
/* after `screen_warp_draw` (screen_warp_draw) in L01_0036B670.c */
typedef struct {
    u8 pad_0[0x150];
    s16 width;
    s16 height;
} Screen_003ECB58;
extern s32 video_wide_buffer;
extern Screen_003ECB58 screen_state;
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
    s32 n;
    u8 pad4[0xC];
    CameraSplinePoint pt[1];
} CameraSplinePath;
typedef struct {
    u8 pad0[0x20];
    s32 w20;
    s32 w24;
    u8 pad28[0x38 - 0x28];
    u8 b38;
    u8 pad39;
    s16 h3A;
    f32 f3C;
    u8 pad40[1];
    u8 b41;
    u8 pad42[2];
    u8 b44;
    u8 pad45;
    s16 h46;
    s32 w48;
    u8 pad4C[0x60 - 0x4C];
    f32 fov_keys[8];
    s32 fov_key_points[8];
} CameraFlythroughRecord;
typedef struct {
    s32 w0;
    s32 w4;
    f32 f8;
    f32 fC;
    s32 w10;
    s16 h14;
    s16 h16;
} CameraFlythroughMotion;
typedef struct {
    u8 pad0[0x70];
    u8 *p70;
    u8 pad74[0x84 - 0x74];
    s16 h84;
    u8 pad86[0x94 - 0x86];
    s32 w94;
} CameraFlythroughCamera;
typedef struct {
    u8 pad0[0x54];
    u8 *p54;
    u8 pad58[0x460 - 0x58];
} Ent_003ECDD0;
typedef struct {
    u8 pad0[0xB0];
    f32 fB0;
} G_003ECDD0;

extern char *camera_instance_table;
extern CameraSplinePath *map_path_table_003ECDD0[];
extern Ent_003ECDD0 camera_transform_003ECDD0[];
extern G_003ECDD0 fog_flash_view_settings;
extern u8 camera_flythrough_active_003ECDD0;
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance(void *, void *);
extern void hero_change_state(s32, s32);

/* Init for the path flythrough camera (mode 0x13): collects field-of-view keys from the camera
   path's points, stores each segment's length in the point's fourth word, works out the speed
   from the duration, copies the game camera's pose and puts the hero into state 0x74 unless the
   record says not to. */
void func_L01_003ECDD0(CameraFlythroughCamera *camera)
{
    CameraFlythroughRecord *record;
    CameraFlythroughMotion *motion;
    CameraSplinePath *camera_path;
    CameraSplinePath *look_path;
    s32 i;
    s32 j;
    s32 k;
    s32 key_count;
    s32 duration;
    s32 x;
    f32 d;
    f32 f;
    u8 *b;

    record = *(CameraFlythroughRecord **)(camera_instance_table + camera->h84 * 32 + 28);
    record->b38 = 1;
    motion = (CameraFlythroughMotion *)(camera->p70 + 0x40);
    motion->w0 = 0;
    motion->w4 = 0;
    motion->f8 = 0;
    motion->fC = 0;
    motion->w10 = 0;
    motion->h14 = 0;
    if (record->w48 != 0 || record->h46 != -1) {
        x = record->h46;
        motion->h16 = (((x == -1 || record->w48 < x) ? record->w48 : x) * 5 + 2) / 6;
    } else {
        motion->h16 = (record->h3A * 5 + 2) / 6;
    }
    b = camera->p70 + 0x58;
    for (j = 0; j < 8; j++) {
        record->fov_keys[j] = 0;
        record->fov_key_points[j] = -1;
    }
    key_count = 0;
    f = fast_atan2(1.0f, fog_flash_view_settings.fB0);
    *(f32 *)(b + 0x30) = f + f;
    if (record->b44 == 0) {
        if (record->w20 >= 0) {
            camera_path = map_path_table_003ECDD0[record->w20];
            for (i = 0; i < camera_path->n; i++) {
                f = *(f32 *)((u8 *)camera_path + (i << 4) + 0x1C);
                if (f > 0.0f) {
                    record->fov_keys[key_count] = f;
                    /* A key above 180 degrees means the field of view in use now. */
                    if (f > 180.0f) {
                        record->fov_keys[key_count] = *(f32 *)(b + 0x30) * 57.295776f;
                    }
                    record->fov_key_points[key_count] = i;
                    key_count++;
                }
                d = vec_distance(&camera_path->pt[i], &camera_path->pt[(i + 1) % camera_path->n]);
                *(f32 *)((u8 *)camera_path + (i << 4) + 0x1C) = d;
                if (i < camera_path->n - 1) {
                    motion->f8 += d;
                }
            }
        }
        camera_flythrough_active_003ECDD0 = 1;
    }
    duration = record->h3A;
    if (duration > 0) {
        record->f3C = motion->f8 / (f32)((duration * 5 + 2) / 6) * 60.0f;
    }
    if (record->w24 >= 0) {
        look_path = map_path_table_003ECDD0[record->w24];
        for (k = 0; k < look_path->n; k++) {
            d = vec_distance(&look_path->pt[k], &look_path->pt[(k + 1) % look_path->n]);
            *(f32 *)((u8 *)look_path + (k << 4) + 0x1C) = d;
            if (k < look_path->n - 1) {
                motion->fC += d;
            }
        }
    }
    {
        u8 *s = camera->p70;

        qzero(s + 0x10);
        *(f32 *)s = 0.03f;
        *(f32 *)(s + 4) = 0.2f;
    }
    {
        u8 *s = camera->p70;

        qzero(s + 0x30);
        *(f32 *)(s + 0x24) = 0.2f;
        *(f32 *)(s + 0x20) = 0.03f;
    }
    {
        Ent_003ECDD0 *e = &camera_transform_003ECDD0[camera->w94];

        *(u128_t *)((u8 *)camera + 0x30) = *(u128_t *)(e->p54 + 0x30);
        *(u128_t *)((u8 *)camera + 0x00) = *(u128_t *)(e->p54 + 0x00);
        *(u128_t *)((u8 *)camera + 0x10) = *(u128_t *)(e->p54 + 0x10);
        *(u128_t *)((u8 *)camera + 0x20) = *(u128_t *)(e->p54 + 0x20);
    }
    if (record->b41 == 0) {
        hero_change_state(0x74, 1);
    }
    record->b44 = 1;
}
/* localdecomp:end func_L01_003ECDD0 */

/* localdecomp:start func_L01_003ED1F8 */
/* rac3's cam_path_update_cinematic: rac2's PAL cam_path_update_cinematic_pal
 * (rac2 src/pal/levels/shared/L00_0042EA98-cc.c) with rac3's skip flags (0x54/0x55), the
 * end-of-run states 5 and 6 and the target moby's callback. */
typedef struct { s32 unused[4]; f32 vals[9]; } CamK_003ED1F8;
typedef struct { u8 pad[0x60]; f32 vals[8]; s32 ids[8]; } CameraFlythroughFovKeys;
extern char *camera_instance_table;
extern s32 D_L01_001DFD38;
extern f32 screen_fade_level;
__asm__(".extern D_L01_001DF950, 16");
extern s32 D_L01_001DF95C;
extern u8 camera_flythrough_active_003ECDD0;
extern char *moby_array;
extern u8 camera_matrix[];
extern G_003ECDD0 fog_flash_view_settings;
extern f32 camera_half_fov_tangent[];
extern u8 hero_gravity_down[];
extern u8 *map_path_table[];
extern void view_projection_setup();
extern void camera_screen_warp_draw(void);
extern s32 timer_tick_short(void *);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 vec_distance(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 cosine_ease(f32, f32, f32);
extern s32 game_mode_push(s32, s32, s32, s32, s32);
extern void camera_flythrough_start(s32);
extern void screen_fade_in_start(s32, f32);
extern void func_L01_003F55D0(s32, s32, f32, f32);
extern void frame_draw_callback_add(void *, void *);
extern s32 (**class_vtable_get(s32, s32, s32))(void *);
extern s32 spline_advance(void *, void *, s32 *, f32 *, s32, f32);
extern void hero_change_state(s32, s32);

/* Per-frame update of the path flythrough camera (mode 0x13): fades in, moves along the camera
   path while aiming at a moby or a second path and blending the field of view between keys, then
   fades out and restores the view. Motion states: 0 fade in, 1 following, 2 fade out, 3 done, 5
   and 6 timed waits. */
void func_L01_003ED1F8(char *camera) {
    f32 va[4] __attribute__((aligned(16)));
    f32 v1[4] __attribute__((aligned(16)));
    f32 v2[4] __attribute__((aligned(16)));
    f32 v3[4] __attribute__((aligned(16)));
    s32 ia;
    f32 ib;
    char *camera_vars;
    char *motion;
    CamK_003ED1F8 *saved;
    u8 *record;
    char *path;

    camera_vars = *(char **)(camera + 0x70);
    motion = camera_vars + 0x40;
    saved = (CamK_003ED1F8 *)(camera_vars + 0x58);
    record = *(u8 **)(camera_instance_table + *(s16 *)(camera + 0x84) * 0x20 + 0x1C);
    D_L01_001DFD38 = 1;

    if (*(s16 *)(motion + 0x14) == 0) {
        char *start_point;
        char *look_point;
        char *position;
        char *target_moby;
        f32 *look_offset;
        if (record[0x54] == 0) {
            screen_fade_level += 0.05f;
        }
        if (1.0f <= screen_fade_level || record[0x54] != 0) {
            start_point = map_path_table[*(s32 *)(record + 0x20)];
            look_point = map_path_table[*(s32 *)(record + 0x24)];
            position = camera + 0x30;
            screen_fade_level = 1.0f;
            start_point = start_point + 0x10;
            D_L01_001DF95C = record[0x56] == 0;
            *(s16 *)(motion + 0x14) = 1;
            *(vu0_q *)position = *(vu0_q *)start_point;
            if (*(s32 *)(record + 0x28) >= 0) {
                target_moby = moby_array + (*(s32 *)(record + 0x28) << 8);
                look_offset = (f32 *)(record + 0x2C);
                v1[0] = look_offset[0];
                v1[1] = look_offset[1];
                v1[2] = look_offset[2];
                v1[3] = 0.0f;
                vec_rotate_by_matrix(v1, v1, camera_matrix + *(s32 *)(camera + 0x94) * 0x460);
                vec_add_ba(v2, target_moby + 0x10, v1);
                vec_sub_ab(va, v2, position);
            } else {
                vec_sub_ab(va, look_point + 0x10, position);
            }
            vec_scale(v1, hero_gravity_down, -1.0f);
            vec_set_length(camera, va, 1.0f);
            vec3_cross(camera + 0x10, camera, v1);
            vec_set_length(camera + 0x10, camera + 0x10, 1.0f);
            vec3_cross(camera + 0x20, camera + 0x10, camera);
        }
        return;
    }
    if (*(s16 *)(motion + 0x14) == 2) {
        f32 x;
        f32 sine;
        f32 cosine;
        if (record[0x55] == 0) {
            screen_fade_level += 0.05f;
        }
        if (1.0f <= screen_fade_level || record[0x55] != 0) {
            if (record[0x55] == 0) {
                screen_fade_level = 1.0f;
            }
            *(s16 *)(motion + 0x14) = 3;
            x = saved->vals[8] * 0.5f;
            sine = fast_sin(x);
            cosine = fast_cos(x);
            camera_half_fov_tangent[0] = sine / cosine;
            view_projection_setup();
            record[0x39] = 1;
            *(s16 *)(camera + 0x7E) = 4;
            if (record[0x41] == 0) {
                hero_change_state(0, 1);
            }
            if (*(s16 *)(record + 0x46) != -1) {
                game_mode_push(0, 2, 0, 0, 0);
            }
            camera_flythrough_active_003ECDD0 = 0;
            if (*(s32 *)(record + 0x4C) != -1) {
                camera_flythrough_start(*(s32 *)(record + 0x4C));
            } else {
                if (record[0x55] == 0) {
                    screen_fade_in_start(0, 12.0f);
                }
                D_L01_001DF95C = 0;
            }
            if (record[0x55] != 0 && *(s32 *)(record + 0x58) != 0) {
                func_L01_003F55D0(0, 1, 3.0f, 10.0f);
            }
        }
        if (record[0x45] != 0) {
            frame_draw_callback_add(camera_screen_warp_draw, 0);
        }
        if (record[0x40] == 0) {
            return;
        }
    } else if (*(s16 *)(motion + 0x14) == 3) {
        return;
    } else if (*(s16 *)(motion + 0x14) == 1) {
        if (record[0x54] == 0) {
            screen_fade_level -= 0.05f;
        }
        if (screen_fade_level < 0.0f) {
            screen_fade_level = 0.0f;
        }
        if (*(s32 *)(record + 0x48) != 0 || *(s16 *)(record + 0x46) != -1) {
            *(s16 *)(motion + 0x14) = (*(s16 *)(record + 0x46) == -1 || *(s32 *)(record + 0x48) < *(s16 *)(record + 0x46)) ? 5 : 6;
        }
    } else if (*(s16 *)(motion + 0x14) == 5) {
        if (record[0x54] == 0) {
            screen_fade_level -= 0.05f;
        }
        if (screen_fade_level < 0.0f) {
            screen_fade_level = 0.0f;
        }
        if (timer_tick_short(motion + 0x16) != 0) {
            if (*(s16 *)(record + 0x46) == -1 || *(s16 *)(record + 0x46) < *(s32 *)(record + 0x48)) {
                *(s16 *)(motion + 0x14) = 4;
                *(s16 *)(motion + 0x16) = (*(s16 *)(record + 0x3A) * 5 + 2) / 6;
            } else {
                *(s16 *)(motion + 0x14) = 6;
                *(s16 *)(motion + 0x16) = ((*(s16 *)(record + 0x46) - *(s32 *)(record + 0x48)) * 5 + 2) / 6;
            }
        }
        if (record[0x45] != 0) {
            frame_draw_callback_add(camera_screen_warp_draw, 0);
        }
        if (*(s32 *)(record + 0x5C) != -1) {
            char *target = moby_array + (*(s32 *)(record + 0x5C) << 8);
            s32 (**cb)(void *) = class_vtable_get(*(s16 *)(target + 0xAA), 0, 4);
            if (cb != 0) {
                (*cb)(target);
            }
        }
        return;
    } else if (*(s16 *)(motion + 0x14) == 6) {
        if (record[0x54] == 0) {
            screen_fade_level -= 0.05f;
        }
        if (screen_fade_level < 0.0f) {
            screen_fade_level = 0.0f;
        }
        if (timer_tick_short(motion + 0x16) != 0) {
            func_L01_003F55D0(0, 1, 3.0f, 10.0f);
            game_mode_push(4, 2, 0xC, 0, 0);
            if (*(s32 *)(record + 0x48) < *(s16 *)(record + 0x46)) {
                *(s16 *)(motion + 0x14) = 4;
                *(s16 *)(motion + 0x16) = (*(s16 *)(record + 0x3A) * 5 + 2) / 6;
            } else {
                *(s16 *)(motion + 0x14) = 5;
                *(s16 *)(motion + 0x16) = ((*(s32 *)(record + 0x48) - *(s16 *)(record + 0x46)) * 5 + 2) / 6;
            }
        }
        if (record[0x45] != 0) {
            frame_draw_callback_add(camera_screen_warp_draw, 0);
        }
        if (*(s16 *)(record + 0x46) < *(s32 *)(record + 0x48)) {
            if (*(s32 *)(record + 0x5C) != -1) {
                char *target = moby_array + (*(s32 *)(record + 0x5C) << 8);
                s32 (**cb)(void *) = class_vtable_get(*(s16 *)(target + 0xAA), 0, 4);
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

        path = map_path_table[*(s32 *)(record + 0x20)];
        *(vu0_q *)va = *(vu0_q *)(camera + 0x30);
        finished = spline_advance(path, camera + 0x30, (s32 *)motion, (f32 *)(motion + 4), 0, *(f32 *)(record + 0x3C) * 0.020000001f);
        if (*(s16 *)(motion + 0x16) != 0) {
            if (timer_tick_short(motion + 0x16) != 0) {
                finished = 1;
            } else if (record[0x40] != 0) {
                s16 s = *(s16 *)(motion + 0x16);
                if (s < (20 * 5 + 2) / 6) {
                    finished = 1;
                }
            }
        }
        if (record[0x39] != 0) {
            finished = 1;
        }
        if (finished != 0) {
            *(s16 *)(motion + 0x14) = 2;
            if (record[0x40] == 0) {
                return;
            }
        }
        keys = (CameraFlythroughFovKeys *)record;
        i = 0;
        while (i < 7 && keys->ids[i] >= 0 && keys->ids[i + 1] >= 0) {
            if (*(s32 *)motion >= keys->ids[i] && *(s32 *)motion < keys->ids[i + 1]) {
                f32 sum = 0.0f;
                f32 fv = *(f32 *)(motion + 4);
                f32 total;
                f32 r;
                f32 m;
                f32 sine;
                f32 cosine;
                s32 j;
                s32 j2;
                for (j = keys->ids[i]; j < *(s32 *)motion; j++) {
                    sum = sum + *(f32 *)(path + j * 16 + 0x1C);
                }
                total = sum;
                sum = sum + fv;
                for (j2 = *(s32 *)motion; j2 < keys->ids[i + 1]; j2++) {
                    total = total + *(f32 *)(path + j2 * 16 + 0x1C);
                }
                r = cosine_ease(keys->vals[i], keys->vals[i + 1], sum / total);
                m = r * 0.017453292f;
                m = m * 0.5f;
                sine = fast_sin(m);
                cosine = fast_cos(m);
                fog_flash_view_settings.fB0 = sine / cosine;
                view_projection_setup();
            }
            i++;
        }
        d = vec_distance(va, camera + 0x30);
        travelled = *(f32 *)(motion + 0x10) + d;
        *(f32 *)(motion + 0x10) = travelled;
        if (*(s32 *)(record + 0x28) >= 0) {
            char *target_moby = moby_array + (*(s32 *)(record + 0x28) << 8);
            f32 *look_offset = (f32 *)(record + 0x2C);
            v2[0] = look_offset[0];
            v2[1] = look_offset[1];
            v2[2] = look_offset[2];
            v2[3] = 0.0f;
            vec_rotate_by_matrix(v2, v2, camera_matrix + *(s32 *)(camera + 0x94) * 0x460);
            vec_add_ba(v3, target_moby + 0x10, v2);
            vec_sub_ab(v1, v3, camera + 0x30);
        } else {
            char *h;
            d = (travelled / *(f32 *)(motion + 8)) * *(f32 *)(motion + 0xC);
            h = map_path_table[*(s32 *)(record + 0x24)];
            ia = 0;
            ib = 0.0f;
            spline_advance(h, v2, &ia, &ib, 0, d);
            vec_sub_ab(v1, v2, camera + 0x30);
        }
        vec_scale(v2, hero_gravity_down, -1.0f);
        vec_set_length(camera, v1, 1.0f);
        vec3_cross(camera + 0x10, camera, v2);
        vec_set_length(camera + 0x10, camera + 0x10, 1.0f);
        vec3_cross(camera + 0x20, camera + 0x10, camera);
    }
    if (record[0x45] != 0) {
        frame_draw_callback_add(camera_screen_warp_draw, 0);
    }
    if (*(s32 *)(record + 0x5C) != -1) {
        char *target = moby_array + (*(s32 *)(record + 0x5C) << 8);
        s32 (**cb)(void *) = class_vtable_get(*(s16 *)(target + 0xAA), 0, 4);
        if (cb != 0) {
            (*cb)(target);
        }
    }
}
/* localdecomp:end func_L01_003ED1F8 */

/* localdecomp:start func_L01_003EDC90 */
extern s32 camera_flythrough_trigger(u8 *m);
extern char *camera_instance_table;
extern s32 hero_state_type[];
extern s32 hero_state[];
/* Activation condition of the path flythrough camera: -1 once finished, 1 while already started
   and not yet current, otherwise 1 only if it does not lose to the current camera's priority,
   its trigger holds and the hero's state and state type match the record. */
s32 func_L01_003EDC90(Obj_003EBD50 *camera, Obj_003EBD50 *current_camera) {
    Info_003EBD50 *record;
    record = (*(Ent_003EBD50 * *)&camera_instance_table)[camera->record_index].info;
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
    if (((s32 (*)(Obj_003EBD50 *))camera_flythrough_trigger)(camera) == 0) {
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
extern Ent003EC730 camera_transform[];
extern char *level_cuboids_l01;
extern f32 vec_distance_xy(void *, void *);

/* Returns 1 when the fixed-point camera should hold: the follow camera is current, the hero and
   the other conditions in the record allow it and he is inside its cuboid, cylinder or sphere.
   When he is outside all of them it sets the record's flag at +0x26. */
s32 camera_fixed_inside(u8 *camera) {
    u8 *player_camera = (u8 *)&camera_transform[*(s32 *)(camera + 0x94)];
    u8 *hero_data = player_camera + 0x150;
    u8 *follow_camera = *(u8 **)(player_camera + 0x50);
    u8 *follow_vars = *(u8 **)(follow_camera + 0x70);
    u8 *move = follow_vars + 0x180;
    u8 *rot = follow_vars + 0x1E0;
    u8 *record;
    u32 mode;
    s32 result;

    record = *(u8 **)(camera_instance_table + *(s16 *)(camera + 0x84) * 32 + 28);
    if (*(s16 *)(follow_camera + 0x86) != 0) {
        goto out;
    }
    mode = hero_data[0x12B] == 1 || hero_data[0x12B] == 2;
    if (*(s16 *)(record + 0x4A) && !mode) goto out;
    if (*(s16 *)(record + 0x48) && mode) goto out;
    if (*(s32 *)(record + 0x34)) {
        if (fabs_asm(*(f32 *)(move + 0x34)) > 0.01f) goto out;
        if (fabs_asm(*(f32 *)(rot + 8)) > 0.01f) goto out;
    }
    if ((u32)(*(s32 *)(hero_data + 0x100) - 0x66) >= 2 && *(f32 *)(hero_data + 0x110) > 0.020000001f) {
    out:
        return 0;
    }
    {
        if (*(s32 *)(record + 0xC) >= 0) {
            if (*(s32 *)(hero_data + 0x100) == 0x66 && vec_distance_xy(hero_data + 0x40,level_cuboids_l01 + *(s32 *)(record + 0xC) * 128 + 0x30) < 3.0f) return 1;
            if (point_in_cuboid(hero_data + 0x40,*(s32 *)(record + 0xC), 0)) return 1;
        }
        if (*(s32 *)(record + 0x10) >= 0) {
            if (*(s32 *)(hero_data + 0x100) == 0x66 && vec_distance_xy(hero_data + 0x40,level_cuboids_l01 + *(s32 *)(record + 0x10) * 128 + 0x30) < 3.0f) return 1;
            if (point_in_cylinder(hero_data + 0x40,*(s32 *)(record + 0x10))) return 1;
        }
        if (*(s32 *)(record + 8) >= 0) {
            if (*(s32 *)(hero_data + 0x100) == 0x66 && vec_distance_xy(hero_data + 0x40,level_cuboids_l01 + *(s32 *)(record + 8) * 128 + 0x30) < 3.0f) return 1;
            if (point_in_sphere(hero_data + 0x40,*(s32 *)(record + 8))) return 1;
        }
        result = 0;
        *(s16 *)(record + 0x26) = 1;
        return result;
    }
}
/* localdecomp:end func_L01_003EDD88 */

/* localdecomp:start func_L01_003EDFF0 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x460];
} Ent_H003EDFF0;
typedef struct {
    u8 pad0[0x30];
    u8 pos[0x50];
} Pt_H003EDFF0;
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    u8 pad14[0x26 - 0x14];
    s16 x26;
    u8 pad28[0x34 - 0x28];
    s32 x34;
    u8 pad38[0x4A - 0x38];
    s16 x4A;
} Info_H003EDFF0;
typedef struct {
    u8 pad0[0x1C];
    Info_H003EDFF0 *info;
} Row_H003EDFF0;

extern Ent_H003EDFF0 camera_transform_003EDFF0[];
extern Row_H003EDFF0 *camera_instance_table_003EDFF0;

typedef int Q_003EDFF0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003EDFF0;
typedef struct {
    u8 pad0[0x20];
    s32 x20;
    s16 x24;
    s16 x26;
    f32 x28;
    f32 x2C;
    f32 x30;
    u8 pad34[0x38 - 0x34];
    f32 x38;
    f32 x3C;
    f32 x40;
    f32 x44;
} CameraFixedRecord;
typedef struct {
    f32 x0;
    f32 x4;
    f32 x8;
    u8 padC[0x14 - 0xC];
    f32 x14;
    f32 x18;
    u8 pad1C[0x20 - 0x1C];
} Tbl_003EDFF0;

__asm__(".extern D_001D52FC, 16");
extern u8 *hero_pad;
extern s32 game_mode_frames_003EDFF0;
extern Tbl_003EDFF0 *camera_instance_table_003EDFF0_gp __attribute__((section(".sdata")));
extern u8 hero_003EDFF0[];
extern u8 D_001A4C00_003EDFF0[];
extern u8 fps_cam[];
extern void fps_cam_reset(void *, void *, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 camera_fixed_inside(u8 *);
extern s32 camera_follow_claim(u8 *);
extern s32 camera_follow_release(u8 *);
extern s32 pad_button_for(s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void camera_set_distance(s32, s32, f32, f32);
extern void camera_no_push_back(s32);
extern void camera_set_height(s32, f32, f32);
extern void camera_set_look_height(s32, s32, f32, f32);
extern void camera_set_tilt(s32, f32);
extern void camera_set_arm_drag(s32, s32);
extern void camera_set_extra_yaw(s32, f32, f32, f32);

/* Holds the camera at the fixed point of its record and sets the follow camera's distance,
   height, look height and yaw from the hero's position. It lets go when the hero leaves the
   volume or asks for the first-person view. */
void func_L01_003EDFF0(u8 *camera)
{
    u8 *player_camera = (u8 *)((s32)camera_transform_003EDFF0 + *(s32 *)(camera + 0x94) * 0x460);
    CameraFixedRecord *record = (CameraFixedRecord *)camera_instance_table_003EDFF0[*(s16 *)(camera + 0x84)].info;
    u8 *hero_data = player_camera + 0x150;
    s32 frames_held;
    V4_003EDFF0 v0;
    V4_003EDFF0 to_point;
    V4_003EDFF0 along_up;
    V4_003EDFF0 across_up;
    Q_003EDFF0 q1, q2, q3;

    if (!camera_fixed_inside(camera)) {
        u8 *p;
        u8 *c;

        if (record->x20 != 0) {
            record->x26 = 1;
        }
        record->x20 = 0;
        camera_follow_release(camera);
        p = D_001A4C00_003EDFF0;
        c = p - 0x20;
        vec_set_length(&v0, p, *(f32 *)(c + 0x16CC));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(v0));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(V4_003EDFF0 *)(c + 0x80)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
        __asm__("sqc2 %1, %0" : "=m"(v0) : "j"(q2));
        fps_cam_reset(p + 0x1520, &v0, *(f32 *)(c + 0x98), 0.0f);
        return;
    }
    if (camera_follow_claim(camera) <= 0) {
        if (record->x20 != 0) {
            record->x26 = 1;
        }
        record->x20 = 0;
        return;
    }
    if ((*(u32 *)(hero_pad + 0x1A0) & pad_button_for(4, 0)) && game_mode_frames_003EDFF0 >= 11) {
        u8 *q;

        if (record->x20 != 0) {
            record->x26 = 1;
        }
        record->x20 = 0;
        camera_follow_release(camera);
        q = fps_cam;
        fps_cam_reset(q, q - 0x14C0, *(f32 *)(q - 0x14A8), 0.0f);
        return;
    }

    if (record->x20 < 2) {
        f32 bearing;
        f32 height_along_up;
        f32 t;
        u8 *follow_camera;
        u8 *follow_vars;
        u8 *s180;
        u8 *s20;
        u8 *s60;
        u8 *s210;

        if (record->x2C == 0.0f && record->x30 == 0.0f) {
            Tbl_003EDFF0 *tbl = camera_instance_table_003EDFF0_gp;
            record->x2C = tbl[*(s16 *)(camera + 0x84)].x14;
            record->x30 = tbl[*(s16 *)(camera + 0x84)].x18;
        }
        bearing = fast_atan2(*(f32 *)(hero_data + 0x40) - ((Tbl_003EDFF0 *)camera_instance_table_003EDFF0)[*(s16 *)(camera + 0x84)].x0,
                            *(f32 *)(hero_data + 0x44) - ((Tbl_003EDFF0 *)camera_instance_table_003EDFF0)[*(s16 *)(camera + 0x84)].x4);
        if (angle_between(record->x30, bearing) > 0.034906585f) {
            record->x44 = angle_sub(record->x30, bearing);
        }
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(V4_003EDFF0 *)(hero_data + 0x40)));
        v0.x = ((Tbl_003EDFF0 *)camera_instance_table_003EDFF0)[*(s16 *)(camera + 0x84)].x0;
        v0.y = ((Tbl_003EDFF0 *)camera_instance_table_003EDFF0)[*(s16 *)(camera + 0x84)].x4;
        v0.z = ((Tbl_003EDFF0 *)camera_instance_table_003EDFF0)[*(s16 *)(camera + 0x84)].x8;
        v0.w = 0.0f;
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(v0));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(to_point) : "j"(q3));
        height_along_up = vec3_dot(&to_point, (hero_data + 0x80));
        vec_scale(&along_up, (hero_data + 0x80), height_along_up);
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(to_point));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(along_up));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(across_up) : "j"(q3));
        record->x38 = vec_length(&across_up);
        record->x3C = -height_along_up;
        t = record->x2C;
        if (__builtin_fabsf(t) == 1.5707964f) {
            record->x40 = 0.0f;
        } else {
            f32 tn = fast_sin(t) / fast_cos(t);
            record->x40 = record->x3C - record->x38 * tn;
        }

        follow_camera = *(u8 **)(player_camera + 0x50);
        *(V4_003EDFF0 *)(follow_camera + 0x30) = v0;
        follow_vars = *(u8 **)(follow_camera + 0x70);
        s180 = follow_vars + 0x180;
        s20 = follow_vars + 0x20;
        s60 = follow_vars + 0x60;
        s210 = follow_vars + 0x210;
        *(f32 *)(s180 + 0x2C) = record->x38;
        *(f32 *)(s180 + 0x30) = record->x3C;
        *(f32 *)(s20 + 0x28) = record->x44;
        *(f32 *)(s60 + 0xD0) = record->x40;
        vec_scale(&along_up, (hero_data + 0x80), -*(f32 *)(s180 + 0x30));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(along_up));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(V4_003EDFF0 *)(hero_data + 0x40)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(V4_003EDFF0 *)(follow_vars + 0xB0)) : "j"(q3));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(V4_003EDFF0 *)(follow_vars + 0xB0)));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(v0));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(V4_003EDFF0 *)(follow_vars + 0x180)) : "j"(q3));
        *(V4_003EDFF0 *)(follow_vars + 0x190) = *(V4_003EDFF0 *)(follow_vars + 0x180);
        vec_scale(&along_up, (hero_data + 0x80), -*(f32 *)(s60 + 0xD0));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(V4_003EDFF0 *)(hero_data + 0x40)));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(along_up));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(V4_003EDFF0 *)(follow_vars + 0xA0)) : "j"(q3));
        *(V4_003EDFF0 *)(follow_vars + 0x110) = *(V4_003EDFF0 *)(follow_vars + 0xA0);
        *(V4_003EDFF0 *)(follow_vars + 0xC0) = *(V4_003EDFF0 *)(follow_vars + 0x60) = *(V4_003EDFF0 *)(hero_data + 0x40);
        *(V4_003EDFF0 *)(follow_vars + 0x0) = *(V4_003EDFF0 *)(follow_camera + 0x30);
        *(V4_003EDFF0 *)(follow_vars + 0x230) = *(V4_003EDFF0 *)(follow_camera + 0x30);
        *(f32 *)(s210 + 0x30) = 0.0f;
        *(f32 *)(s20 + 0x14) = 0.0f;
        *(f32 *)(s20 + 0x4) = *(f32 *)(s60 + 0xD0);
        *(f32 *)(s20 + 0x8) = *(f32 *)(s180 + 0x30);
        *(s16 *)(s20 + 0x2) = 0;
        *(f32 *)(s20 + 0x18) = *(f32 *)(s20 + 0x14);
        *(f32 *)(s20 + 0x10) = *(f32 *)(s20 + 0x14);
        *(f32 *)(s20 + 0xC) = *(f32 *)(s20 + 0x14);
    }

    frames_held = record->x20 + 1;
    record->x20 = frames_held;
    if (frames_held >= 0xA8) {
        record->x20 = 0xA7;
    }
    if (record->x38 != 0.0f) {
        camera_set_distance(*(s32 *)(camera + 0x94), 0, record->x38, 0.003f);
        camera_no_push_back(*(s32 *)(camera + 0x94));
    }
    if (record->x3C != 0.0f) {
        camera_set_height(*(s32 *)(camera + 0x94), record->x3C, 0.003f);
    }
    if (record->x40 != 0.0f) {
        camera_set_look_height(*(s32 *)(camera + 0x94), 0, record->x40, 0.005f);
    }
    if (record->x28 != 0.0f) {
        camera_set_tilt(*(s32 *)(camera + 0x94), record->x28 * 0.017453292f);
    }
    if (record->x24 == 0) {
        camera_set_arm_drag(*(s32 *)(camera + 0x94), 0);
    }
    if (record->x44 != 0.0f) {
        camera_set_extra_yaw(*(s32 *)(camera + 0x94), record->x44, 60.0f, 60.0f);
    }
    *(s32 *)(hero_003EDFF0 + 0x238) = 10;
}
/* localdecomp:end func_L01_003EDFF0 */

/* localdecomp:start func_L01_003EE568 */
extern char *camera_instance_table;
extern s32 level_current_veldin;
extern s32 game_mode_current;
extern s32 game_mode_in_cutscene(void);
extern s32 camera_fixed_inside(u8 *);
extern void func_L01_003EDFF0(u8 *);
/* Activation condition slot of the fixed-point camera (mode 0x17): runs the fixed camera while
   its record allows and always returns 0, so the mode never takes over. */
s32 func_L01_003EE568(u8 *camera) {
    u8 *record;
    record = *(u8 **)(camera_instance_table + *(s16 *)(camera + 132) * 32 + 28);
    if (*(s16 *)(record + 38) != 0) {
        if (level_current_veldin != 28)
            return 0;
        if (game_mode_in_cutscene() != 0)
            *(s16 *)(record + 38) = 0;
        return 0;
    }
    if (game_mode_current != 0) {
        if (camera_fixed_inside(camera) != 0) {
            *(s16 *)(record + 38) = 0;
            *(s32 *)(record + 32) = 0;
            return 0;
        }
    }
    if (level_current_veldin == 28 && game_mode_in_cutscene() != 0)
        return 0;
    func_L01_003EDFF0(camera);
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
extern char *camera_instance_table __attribute__((section(".sdata")));

/* from rac2-decomp's func_L00_0042A500, renamed */
void camera_fixed_reset(int record_index)
{
    char *record = *(char **)(camera_instance_table + record_index * 0x20 + 0x1C);
    *(short *)(record + 0x26) = 0;
    *(int *)(record + 0x20) = 0;
}
/* localdecomp:end func_L01_003EE650 */

/* localdecomp:start func_L01_003EE670 */


extern Ent003EC730 camera_transform[];
extern void copy_memory_aligned(u8 *, void *, s32);

/* Init for the hero view camera (mode 0x20): takes the free-look camera's position and matrix
   and sets both blend rates to 0.075. */
void camera_hero_view_init(u8 *camera)
{
    Ent003EC730 *player_camera = &camera_transform[*(s32 *)(camera + 148)];

    *(u128_t *)(camera + 48) = player_camera->look_position;
    copy_memory_aligned(camera, player_camera->look_matrix, 48);
    *(u16 *)(camera + 126) = 0;
    player_camera->b2A3 = 0;
    camera_transform[*(s32 *)(camera + 148)].f2C8 = 0.075f;
    camera_transform[*(s32 *)(camera + 148)].f2B8 = 0.075f;
}
/* localdecomp:end func_L01_003EE670 */

/* localdecomp:start func_L01_003EE708 */
extern u8 camera_transform_003EE708[];
extern s32 game_mode_current;
extern s32 no_look_timer[];
/* Activation condition of the hero view camera (mode 0x20): 1 when that mode is requested, the
   current camera is the follow camera, the game is in normal play and the no-look timer has run
   out. */
s32 camera_hero_view_cond(u8 *camera, u8 *current_camera) {
    u8 *player_camera;
    u8 *hero_data;
    player_camera = camera_transform_003EE708 + *(s32 *)(camera + 148) * 1120;
    hero_data = player_camera + 336;
    if (game_mode_current == 0 && *(s32 *)(hero_data + 252) == 32 && *(s16 *)(current_camera + 134) == 0 && no_look_timer[0] <= 0)
        return 1;
    return 0;
}
/* localdecomp:end func_L01_003EE708 */

/* localdecomp:start func_L01_003EE768 */
extern void copy_memory_aligned(u8 *, void *, s32);
extern Ent003EC730 camera_transform[];

/* Per-frame update of the hero view camera (mode 0x20): copies the free-look camera's position
   and matrix. */
void camera_hero_view_update(M_3EC828 *camera) {
    E_3EC828 *player_camera = &((E_3EC828 *)&camera_transform)[camera->w94];
    camera->q30 = player_camera->q230;
    ((void (*)(M_3EC828 *, u8 *, s32))copy_memory_aligned)(camera, player_camera->b200, 48);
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
    s32 w94;
} Obj_003EE7B0;
typedef struct {
    u8 pad0[0xFC];
    s32 xFC;
} Sub_003EE7B0;
typedef struct {
    u8 pad0[0x2A3];
    u8 b2A3;
    u8 pad2A4[0x2B8 - 0x2A4];
    f32 f2B8;
    u8 pad2BC[0x2C8 - 0x2BC];
    f32 f2C8;
    u8 pad2CC[0x458 - 0x2CC];
    s32 f458;
    u8 pad45C[0x460 - 0x45C];
} Ent_003EE7B0;
extern Ent_003EE7B0 camera_transform_003EE7B0[];
extern s32 game_mode_current_003EE7B0;
extern s32 game_mode_requested_003EE7B0;
extern f32 D_L01_001DF728;
extern f32 D_L01_001DF72C;
/* Per-frame check of the hero view camera: once the request or game mode changes it ends the
   camera, restoring the blend rates, or for requests 4 and 0x51 handing over with ending state
   4. */
void camera_hero_view_check(Obj_003EE7B0 *camera) {
    Ent_003EE7B0 *player_camera;
    Sub_003EE7B0 *hero_data;
    player_camera = &camera_transform_003EE7B0[camera->w94];
    hero_data = (Sub_003EE7B0 *)((u8 *)player_camera + 0x150);
    if (hero_data->xFC == camera->mode && game_mode_current_003EE7B0 == 0 && (game_mode_requested_003EE7B0 == 0 || game_mode_requested_003EE7B0 == -2))
        return;
    if (hero_data->xFC != 4 && hero_data->xFC != 81) {
        player_camera->b2A3 = 0;
        camera->ending = 2;
        ((Ent_003EE7B0 *)((u8 *)camera_transform_003EE7B0 + camera->w94 * 0x460))->f2C8 = D_L01_001DF72C;
        ((Ent_003EE7B0 *)((u8 *)camera_transform_003EE7B0 + camera->w94 * 0x460))->f2B8 = D_L01_001DF728;
    } else {
        player_camera->f458 = 2;
        camera->ending = 4;
    }
}
/* localdecomp:end func_L01_003EE7B0 */

/* localdecomp:start func_L01_003EE880 */
extern u8 *sound_definition_table;
extern f32 vec_distance(void *, void *);
extern s32 timer_tick(void *);
extern s32 rand_below(s32);
extern s32 func_L01_004AAE90(s32, s32, void *, s32);
extern void sound_stop(s32);

/* Update of a spherical ambient sound: while the listener is within the radius (self+0xC) it
   plays the level sound, replaying it after a random delay; more than 1 unit outside, it stops
   it. */
void ambient_sphere_update(char *self) {
    int *pvars = *(int **)(self + 8);
    unsigned int flags;
    float distance;
    if (pvars[5] == 0) return;
    if (pvars[0] < 0) return;
    distance = vec_distance(camera_position, self + 0x40);
    if (distance < *(float *)(self + 0xc)) {
        char *slot;
        flags = 0;
        if (*(u8 *)(sound_definition_table + pvars[0] * 32 + 0x18)) flags |= 4;
        slot = (char *)sound_slots_base + pvars[4] * 0x80;
        if (*(char **)(slot + 0x100) == self && *(u8 *)(slot + 0xD0)) return;
        if (timer_tick(pvars + 3)) {
            pvars[4] = func_L01_004AAE90(pvars[0], flags, self, 0x400);
            if (pvars[2] > 0) pvars[3] = (int)((pvars[1] + rand_below(pvars[2] - pvars[1])) * 50.0f);
        }
    } else if (*(float *)(self + 0xc) + 1.0f < distance) {
        char *slot;
        int index = pvars[4];
        if (index != -1) {
            slot = (char *)sound_slots_base + index * 0x80;
            if (*(char **)(slot + 0x100) == self && *(u8 *)(slot + 0xD0)) sound_stop(index);
        }
        pvars[4] = -1;
    }
}
/* localdecomp:end func_L01_003EE880 */

LINKER_REMNANT("asm/levels", func_L01_003EEA00);

/* localdecomp:start func_L01_003EEA08 */
typedef struct Ent_003EEA08 {
    f32 f0;
    f32 f4;
    u8 pad8[4];
    s32 fC;
    u8 pad10[8];
    u8 f18;
    u8 pad19[7];
} Ent_003EEA08;

extern s32 sound_definition_table_003EEA08;
extern u8 sound_slots_base_003EEA08[];
extern u8 sound_slot_positions_003EEA08[];
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec_length(void *);
extern s32 timer_tick(void *);
extern s32 func_L01_004AAE90(s32, s32, void *, s32);
extern void sound_stop(s32);
extern s32 sound_set_volume(u32, s32);
extern s32 rand_below(s32);

/* Update of a box-shaped ambient sound. Inside the box it plays the sound without position;
   outside, it plays it from the nearest point of the box, fading with distance, and near the
   walls it cross-fades between the two. */
void ambient_box_update(u8 *self) {
    s32 *pvars = *(s32 **)(self + 8);
    vu0_v4 to_listener;
    vu0_v4 local;
    vu0_v4 from_nearest;
    Ent_003EEA08 *sound;
    s32 inside;
    s32 flags;
    f32 distance_ratio;
    f32 distance;
    s32 outer_volume;
    s32 inner_volume;

    if (pvars[6] == 0) return;
    if (pvars[0] == -1) return;
    vec_sub_ba(&to_listener, camera_position, self + 0x40);
    to_listener.w = 0;
    inside = 1;
    vec_rotate_by_matrix(&local, &to_listener, self + 0x50);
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
    sound = (Ent_003EEA08 *)(pvars[0] * 32 + sound_definition_table_003EEA08);
    flags = 0;
    if (sound->f18) flags |= 4;
    if (inside == 1) {
        {
            s32 idx = pvars[4];
            u8 *slot;

            if (idx != -1) {
                slot = sound_slots_base_003EEA08 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) sound_stop(idx);
            }
        }
        pvars[4] = -1;
        {
            s32 idx = pvars[5];
            u8 *slot;

            if (idx == -1 || (slot = sound_slots_base_003EEA08 + (idx << 7), *(u8 **)(slot + 0x100) != self) || slot[0xD0] == 0) {
                if (timer_tick(pvars + 3)) {
                    pvars[5] = func_L01_004AAE90(pvars[0], flags | 0x110, self, 0x400);
                    if (pvars[2] > 0) {
                        pvars[3] = (s32)((pvars[1] + rand_below(pvars[2] - pvars[1])) * 50.0f);
                    }
                }
            } else {
                sound_set_volume(idx, sound->fC);
            }
        }
        return;
    }
    distance_ratio = 1.0f;
    vec_rotate_by_matrix(&local, &local, self + 0x10);
    vec_add_ba(&local, &local, self + 0x40);
    vec_sub_ab(&from_nearest, camera_position, &local);
    distance = vec_length(&from_nearest);
    if (sound->f4 < distance) {
        {
            s32 idx = pvars[4];
            u8 *slot;

            if (idx != -1) {
                slot = sound_slots_base_003EEA08 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) sound_stop(idx);
            }
        }
        pvars[4] = -1;
        {
            s32 idx = pvars[5];
            u8 *slot;

            if (idx != -1) {
                slot = sound_slots_base_003EEA08 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) sound_stop(idx);
            }
        }
        pvars[5] = -1;
    } else {
        distance_ratio = distance * (distance_ratio / (sound->f4 - sound->f0));
    }
    if (distance_ratio < 0.2f) {
        f32 t = (0.2f - distance_ratio) * 5.0f;
        f32 u = 1.0f - t;
        f32 k = sound->fC / sqrt_asm(t * t + u * u);

        inner_volume = t * k;
        outer_volume = u * k;
        {
            s32 idx = pvars[5];
            u8 *slot;

            if (idx == -1 || (slot = sound_slots_base_003EEA08 + (idx << 7), *(u8 **)(slot + 0x100) != self) || slot[0xD0] == 0) {
                pvars[5] = func_L01_004AAE90(pvars[0], flags | 0x110, self, 0x400);
            }
        }
        sound_set_volume(pvars[5], inner_volume);
    } else {
        {
            s32 idx = pvars[5];
            u8 *slot;

            if (idx != -1) {
                slot = sound_slots_base_003EEA08 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) {
                    sound_stop(idx);
                    pvars[5] = -1;
                }
            }
        }
        outer_volume = sound->fC * (1.0f - distance_ratio);
    }
    {
        s32 idx = pvars[4];
        u8 *slot;

        if (idx == -1 || (slot = sound_slots_base_003EEA08 + (idx << 7), *(u8 **)(slot + 0x100) != self) || slot[0xD0] == 0) {
            if (outer_volume > 0) pvars[4] = func_L01_004AAE90(pvars[0], flags | 0x10, self, 0x400);
        }
    }
    if (pvars[4] != -1) {
        *(vu0_q *)(sound_slot_positions_003EEA08 + (pvars[4] << 7)) = *(vu0_q *)&local;
    }
    sound_set_volume(pvars[4], outer_volume);
}
/* localdecomp:end func_L01_003EEA08 */

/* localdecomp:start func_L01_003EEF30 */

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 wC;
    s32 w10;
} AmbientBoxRandomVars;
typedef struct { f32 x, y, z; s32 w; } __attribute__((aligned(16))) V_003EEF30;

extern u8 sound_slots_base_003EEF30[];
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 rand_range(f32, f32);

/* Update of a box that plays one-shot sounds: while the listener is inside and the slot is free,
   each time the timer runs out it plays the sound at a random point of the box. */
void ambient_box_random_update(u8 *self) {
    V_003EEF30 to_listener;
    V_003EEF30 extent;
    V_003EEF30 local_listener;
    V_003EEF30 local_extent;
    V_003EEF30 point;
    vu0_q qa, listener_q, qv, qp;
    AmbientBoxRandomVars *pvars;
    f32 radius;
    u8 *slot;
    s32 sound_slot;

    { __asm__("lqc2 %0, %1" : "=j"(listener_q) : "m"(*(vu0_v4 *)camera_position)); }
    pvars = *(AmbientBoxRandomVars **)(self + 8);
    radius = *(f32 *)(self + 0xC);
    extent.x = radius;
    extent.y = radius;
    extent.z = radius;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(self + 0x40)));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(listener_q) : "j"(listener_q), "j"(qa));
    __asm__("sqc2 %1, %0" : "=m"(to_listener) : "j"(listener_q));
    to_listener.w = 0;
    vec_rotate_by_matrix(&local_listener, &to_listener, self + 0x50);
    vec_rotate_by_matrix(&local_extent, &extent, self + 0x50);
    if (fabs_asm(local_extent.x) + 1.0f >= fabs_asm(local_listener.x)
        && fabs_asm(local_extent.y) + 1.0f >= fabs_asm(local_listener.y)
        && fabs_asm(local_extent.z) + 1.0f >= fabs_asm(local_listener.z)) {
        slot = sound_slots_base_003EEF30 + (pvars->w10 << 7);
        if (*(u8 **)(slot + 0x100) == self && *(slot + 0xD0) != 0) {
            return;
        }
        if (timer_tick(&pvars->wC) != 0) {
            sound_slot = func_L01_004AAE90(pvars->w0, 0, self, 0x400);
            pvars->w10 = sound_slot;
            if (sound_slot != -1) {
                point.x = rand_range(-1.0f, 1.0f);
                point.y = rand_range(-1.0f, 1.0f);
                point.z = rand_range(-1.0f, 1.0f);
                vec_rotate_by_matrix(&point, &point, self + 0x10);
                __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(*(vu0_v4 *)(self + 0x40)));
                __asm__("lqc2 %0, %1" : "=j"(qv) : "m"(point));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(qv) : "j"(qv), "j"(qp));
                __asm__("sqc2 %1, %0" : "=m"(point) : "j"(qv));
                *(vu0_q *)(sound_slots_base_003EEF30 + (pvars->w10 << 7) + 0xE0) = *(vu0_q *)&point;
            }
            if (pvars->w8 > 0) {
                pvars->wC = (s32)((f32)(pvars->w4 + rand_below(pvars->w8 - pvars->w4)) * 50.0f);
            }
        } else {
            pvars->w10 = -1;
        }
    }
}
/* localdecomp:end func_L01_003EEF30 */

/* localdecomp:start func_L01_003EF140 */
#include "vu0.h"
extern s32 level_current;
extern u8 hero_position[];
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void func_L01_004AB188(s32, s32, s32, s32, s32);
/* Update of a box that sets sound effect settings (probably reverb): inside it the depth ramps
   up across the box's first axis; on leaving it keeps full depth on the positive side and clears
   the settings on the other. Levels 0x15 and 0x30 apply them everywhere. */
void reverb_box_update(u8 *self) {
    f32 to_hero[4] __attribute__((aligned(16)));
    f32 local[4] __attribute__((aligned(16)));
    f32 ratchet_position[4] __attribute__((aligned(16)));
    u8 *pvars = *(u8 **)(self + 8);
    s32 scaled_depth, depth;
    f32 t;

    if (level_current == 0x30 || level_current == 0x15) {
        func_L01_004AB188(0, pvars[0], *(s32 *)(pvars + 4), pvars[1], pvars[2]);
        return;
    }
    *(vu0_q *)ratchet_position = *(vu0_q *)hero_position;
    vec_sub_ab(to_hero, ratchet_position, self + 0x40);
    to_hero[3] = 0.0f;
    vec_rotate_by_matrix(local, to_hero, self + 0x50);
    if (fabs_asm(local[0]) <= 1.0f && fabs_asm(local[1]) <= 1.0f && fabs_asm(local[2]) <= 1.0f) {
        depth = *(s32 *)(pvars + 4);
        t = (local[0] + 1.0f) * 0.5f;
        scaled_depth = (s32)((f32)depth * t);
        if (depth < scaled_depth) scaled_depth = depth;
        func_L01_004AB188((s32)self, pvars[0], scaled_depth, pvars[1], pvars[2]);
        pvars[3] = 1;
    } else if (pvars[3] != 0) {
        if (0.0f < local[0]) {
            func_L01_004AB188(0, pvars[0], *(s32 *)(pvars + 4), pvars[1], pvars[2]);
        } else {
            func_L01_004AB188((s32)self, 0, 0, 0, 0);
        }
        pvars[3] = 0;
    }
}
/* localdecomp:end func_L01_003EF140 */

/* localdecomp:start func_L01_003EF2D0 */
#include "vu0.h"

typedef struct {
    s32 w0;
    f32 f4;
    s32 w8;
} AmbientCoverageVars;

typedef struct {
    u8 pad0[0xD0];
    u8 bD0;
    u8 padD1[0xF];
    vu0_v4 posE0;
    u8 padF0[0x10];
    void *p100;
} SoundSlot;

extern u8 camera_position_003EF2D0[];
extern u8 sound_slots_base_003EF2D0[];
extern s32 func_L01_004AAE90(s32, s32, void *, s32);
__asm__(".extern D_L01_001DF730, 4");
__asm__(".extern D_001D5324, 4");
extern f32 D_L01_001DF730 __attribute__((section(".sdata")));
extern f32 frame_time_step;
typedef struct {
    u8 pad0[0x148];
    f32 f148;
} G_003EF2D0;
extern G_003EF2D0 game_camera;
extern void vec_rotate_axis(void *, void *, void *, f32);
extern f32 height_map_at(vu0_v4 *);
extern s32 sound_set_volume(u32, s32);

/* Update of a looping ambience: samples 20 points on a circle of radius 4 around the listener,
   sets the loop's volume from a smoothed share of the samples lying below a height at
   `game_camera`+0x148, and keeps the sound at the listener. */
void ambient_coverage_update(u8 *self) {
    vu0_v4 sample;
    vu0_v4 offset;
    vu0_v4 axis;
    AmbientCoverageVars *pvars;
    SoundSlot *slot;
    SoundSlot *cur;
    vu0_v4 *pos;
    vu0_q qp, qc;
    f32 coverage;
    f32 angle;

    pvars = *(AmbientCoverageVars **)(self + 8);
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
        if (height_map_at(&sample) < game_camera.f148) {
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
    slot = (SoundSlot *)(sound_slots_base_003EF2D0 + (pvars->w8 << 7));
    if (slot->p100 == self && slot->bD0 != 0) {
        sound_set_volume(pvars->w8, (s32)((pvars->f4 + D_L01_001DF730) / (pvars->f4 + 1.0f) * 1024.0f));
    }
    pos = &((SoundSlot *)(sound_slots_base_003EF2D0 + (pvars->w8 << 7)))->posE0;
    *(vu0_q *)pos = *(vu0_q *)camera_position_003EF2D0;
    cur = (SoundSlot *)(sound_slots_base_003EF2D0 + (pvars->w8 << 7));
    if (cur->p100 != self || cur->bD0 == 0) {
        pvars->w8 = func_L01_004AAE90(pvars->w0, 0x15, self, 0x400);
    }
}
/* localdecomp:end func_L01_003EF2D0 */

/* localdecomp:start func_L01_003EF560 */




extern u8 sound_slot_positions[];
extern s32 underwater_loop_sound_on[];
extern s32 func_L01_004AAE90(s32, s32, void *, s32);
extern void sound_stop(s32);

/* Keeps a looping sound at the listener's position while the flag at `underwater_loop_sound_on` is set, and
   stops it when the flag clears. */
void listener_loop_update(Obj_003ED620 *self) {
    H_003ED620 *pvars = self->h;
    u8 *slot;
    s32 playing;

    if (pvars->f4 != -1) {
        *(s128_003ED620 *)(sound_slot_positions + (pvars->f4 << 7)) = camera_position[0];
    }
    slot = (u8 *)&sound_slots_base[pvars->f4];
    playing = 0;
    if (*(void **)(slot + 256) == self) {
        playing = slot[208] != 0;
    }
    if (underwater_loop_sound_on[0] != 0) {
        if (!playing) {
            pvars->f4 = func_L01_004AAE90(pvars->f0, 21, self, 1024);
        }
    } else if (playing) {
        sound_stop(pvars->f4);
        pvars->f4 = -1;
    }
}
/* localdecomp:end func_L01_003EF560 */

/* localdecomp:start func_L01_003EF628 */
extern u8 hero_position[];
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void music_request_track(s32, s32);
/* Update of a music trigger box: when the hero leaves it, requests one of two music tracks
   depending on the side of the first axis he left by. */
void music_box_trigger_update(u8 *self) {
    vu0_v4 to_hero;
    vu0_v4 local;
    s32 *pvars;
    pvars = *(s32 **)(self + 8);
    vec_sub_ab(&to_hero, hero_position, self + 64);
    to_hero.w = 0;
    vec_rotate_by_matrix(&local, &to_hero, self + 80);
    if (fabs_asm(local.x) <= 1.0f && fabs_asm(local.y) <= 1.0f && fabs_asm(local.z) <= 1.0f) {
        pvars[2] = 1;
    } else if (pvars[2] != 0) {
        if (local.x < 0.0f)
            music_request_track(pvars[1], pvars[4]);
        else
            music_request_track(pvars[0], pvars[3]);
        pvars[2] = 0;
    }
}
/* localdecomp:end func_L01_003EF628 */

/* localdecomp:start func_L01_003EF708 */
#include "vu0.h"

typedef struct Ent_003EF708 {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[8];
    u8 f18;
    u8 pad19[7];
} Ent_003EF708;

extern s32 sound_definition_table_003EF708;
extern u8 camera_position_003EF708[];
extern u8 sound_slots_base_003EF708[];
extern u8 sound_slot_positions_003EF708[];
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec_length(void *);
extern s32 timer_tick(void *);
extern s32 sound_volume(void *, s32, f32, f32, f32);
extern s32 sound_set_volume(u32, s32);
extern s32 rand_below(s32);

/* Update of a box sound whose volume follows distance: full inside the box, falling off with the
   distance from the box outside it, and stopped beyond the box's bounding radius. */
void ambient_box_distance_update(u8 *self) {
    s32 *pvars = *(s32 **)(self + 8);
    vu0_v4 to_listener;
    vu0_v4 extent;
    vu0_v4 local;
    vu0_v4 local_extent;
    f32 extent_length;
    f32 listener_length;
    f32 nearest_length;
    s32 flags;
    s32 volume;
    u8 *slot;
    vu0_q qa, qb;

    extent.z = extent.y = extent.x = *(f32 *)(self + 0xC);
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)camera_position_003EF708));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(self + 0x40)));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(to_listener) : "j"(qa));
    to_listener.w = 0;
    vec_rotate_by_matrix(&local, &to_listener, self + 0x50);
    vec_rotate_by_matrix(&local_extent, &extent, self + 0x50);
    extent_length = vec_length(&local_extent);
    listener_length = vec_length(&local);
    if (listener_length < extent_length) {
        flags = 0x10;
        if (fabs_asm(local.x) <= 1.0f && fabs_asm(local.y) <= 1.0f && fabs_asm(local.z) <= 1.0f) {
            volume = ((Ent_003EF708 *)sound_definition_table_003EF708)[pvars[0]].fC;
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
            volume = sound_volume(&((Ent_003EF708 *)sound_definition_table_003EF708)[pvars[0]], 0, listener_length, nearest_length, extent_length);
        }
        if (((Ent_003EF708 *)sound_definition_table_003EF708)[pvars[0]].f18) {
            flags = 0x14;
        }
        slot = sound_slots_base_003EF708 + (pvars[4] << 7);
        if (*(u8 **)(slot + 0x100) != self || slot[0xD0] == 0) {
            if (timer_tick(pvars + 3)) {
                pvars[4] = func_L01_004AAE90(pvars[0], flags, self, volume);
                if (pvars[2] > 0) {
                    pvars[3] = (s32)((pvars[1] + rand_below(pvars[2] - pvars[1])) * 50.0f);
                }
            } else {
                pvars[4] = -1;
            }
        }
        if (pvars[4] != -1) {
            sound_set_volume(pvars[4], volume);
            vec_rotate_by_matrix(&to_listener, &local, self + 0x10);
            {
                vu0_q pa, pb, pr;

                __asm__("lqc2 %0, %1" : "=j"(pb) : "m"(*(vu0_v4 *)(self + 0x40)));
                __asm__("lqc2 %0, %1" : "=j"(pa) : "m"(to_listener));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(pr) : "j"(pa), "j"(pb));
                __asm__("sqc2 %1, %0" : "=m"(to_listener) : "j"(pr));
            }
            *(vu0_q *)(sound_slot_positions_003EF708 + (pvars[4] << 7)) = *(vu0_q *)&to_listener;
        }
    } else {
        s32 index = pvars[4];
        if (index != -1) {
            u8 *old_slot = sound_slots_base_003EF708 + (index << 7);
            if (*(u8 **)(old_slot + 0x100) == self && old_slot[0xD0]) {
                sound_stop(index);
            }
        }
        pvars[4] = -1;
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
    u8 f18;
    u8 pad19[7];
} Ent_003EFB38;

extern u8 sound_slots_base_003EFB38[];
extern Ent_003EFB38 *sound_definition_table_003EFB38;
extern AmbientVolumeGrid *ambient_grid_table;
extern vu0_v4 D_L01_001DF750 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DF750, 4");
extern f32 D_L01_001DF740;
__asm__(".extern D_L01_001DF740, 4");
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern s32 func_L01_004AAE90(s32, s32, void *, s32);
extern s32 sound_set_volume(u32, s32);
extern f32 lerp_float(f32, f32, f32);
extern f32 bilerp_corners(f32 *, f32, f32);

/* Update of a sound whose volume comes from a 3D grid of bytes spanning a box: while the
   listener is inside, it interpolates the eight surrounding cells and sets the volume, capped at
   0x400. */
void ambient_grid_update(u8 *self) {
    vu0_v4 to_listener;
    vu0_v4 local;
    f32 corners[4];
    vu0_v4 t;
    s32 *pvars;
    AmbientVolumeGrid *grid;
    s32 flags;
    u8 *slot;
    s32 x, y, z;
    s32 x1, y1, z1;
    f32 fx, fy, fz;
    f32 near_layer, far_layer;
    s32 volume;

    pvars = *(s32 **)(self + 8);
    vec_sub_ab(&to_listener, camera_position, self + 0x40);
    to_listener.w = 0.0f;
    vec_rotate_by_matrix(&local, &to_listener, self + 0x50);
    flags = 0x19;
    if (fabs_asm(local.x) <= 1.0f && fabs_asm(local.y) <= 1.0f && fabs_asm(local.z) <= 1.0f) {
        if (sound_definition_table_003EFB38[pvars[1]].f18) flags = 0x1D;
        slot = sound_slots_base_003EFB38 + (pvars[5] << 7);
        if (*(u8 **)(slot + 0x100) != self || slot[0xD0] == 0) {
            pvars[5] = func_L01_004AAE90(pvars[1], flags, self, 0x400);
        }
        grid = &ambient_grid_table[pvars[6]];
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
        sound_set_volume(pvars[5], volume > 0x400 ? 0x400 : volume);
    }
}
/* localdecomp:end func_L01_003EFB38 */

/* localdecomp:start func_L01_003F0140 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003EE200;
extern u8 sound_slots_base_003F0140[];
extern void sound_stop(s32);

/* Update of a box-shaped looping sound: plays it while the listener is inside, retrying after a
   random delay, and stops it outside. */
void ambient_box_loop_update(u8 *self) {
    s32 *pvars = *(s32 **)(self + 8);
    V4_003EE200 to_listener;
    V4_003EE200 local;
    s32 flags = 0x19;
    u8 *slot;

    vec_sub_ab(&to_listener, camera_position, self + 0x40);
    to_listener.w = 0.0f;
    vec_rotate_by_matrix(&local, &to_listener, self + 0x50);
    if (fabs_asm(local.x) <= 1.0f && fabs_asm(local.y) <= 1.0f && fabs_asm(local.z) <= 1.0f) {
        if (*(u8 *)(sound_definition_table + pvars[0] * 32 + 0x18)) flags |= 4;
        slot = sound_slots_base_003F0140 + (pvars[4] << 7);
        if (*(u8 **)(slot + 0x100) != self || !slot[0xD0]) {
            if (timer_tick(pvars + 3)) {
                pvars[4] = func_L01_004AAE90(pvars[0], flags, self, 0x400);
                if (pvars[2] > 0) {
                    pvars[3] = (s32)((pvars[1] + rand_below(pvars[2] - pvars[1])) * 50.0f);
                }
            } else {
                pvars[4] = -1;
            }
        } else {
            *(s32 *)(slot + 0x118) = flags;
        }
    } else {
        s32 index = pvars[4];
        if (index != -1) {
            u8 *slot2 = sound_slots_base_003F0140 + (index << 7);
            if (*(u8 **)(slot2 + 0x100) == self && slot2[0xD0]) sound_stop(index);
        }
        pvars[4] = -1;
    }
}
/* localdecomp:end func_L01_003F0140 */

/* localdecomp:start func_L01_003F02D8 */
typedef struct Ent_003F02D8 {
    f32 f0;
    f32 f4;
    u8 pad8[4];
    s32 fC;
    u8 pad10[8];
    u8 f18;
    u8 pad19[7];
} Ent_003F02D8;

typedef struct AmbientBoxSwitchVars {
    s32 ids[4];
    s32 s10;
    s32 s14;
    s32 s18;
    s32 sA;
    s32 sB;
    s32 k;
    s32 pad28;
    s32 w2C;
} AmbientBoxSwitchVars;

extern s32 sound_definition_table_003F02D8;
extern u8 sound_slots_base_003F02D8[];
extern u8 sound_slot_positions_003F02D8[];
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec_length(void *);
extern s32 timer_tick(void *);
extern s32 func_L01_004AAE90(s32, s32, void *, s32);
extern void sound_stop(s32);
extern s32 sound_set_volume(u32, s32);
extern s32 rand_below(s32);

/* Like the box ambient sound, but with four selectable sounds: when a switch is pending
   (pvars+0x2C) it stops both slots and changes to the new one before updating. */
void ambient_box_switch_update(u8 *self)
{
    AmbientBoxSwitchVars *pvars = *(AmbientBoxSwitchVars **)(self + 8);
    vu0_v4 to_listener;
    vu0_v4 local;
    vu0_v4 from_nearest;
    Ent_003F02D8 *sound;
    s32 inside;
    s32 flags;
    f32 distance_ratio;
    f32 distance;
    s32 outer_volume;
    s32 inner_volume;

    if (pvars->w2C != -1) {
        {
            s32 idx = pvars->sA;
            u8 *slot;

            if (idx != -1) {
                slot = sound_slots_base_003F02D8 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) sound_stop(idx);
            }
        }
        pvars->sA = -1;
        {
            s32 idx = pvars->sB;
            u8 *slot;

            if (idx != -1) {
                slot = sound_slots_base_003F02D8 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) sound_stop(idx);
            }
        }
        pvars->k = pvars->w2C;
        pvars->sB = -1;
        pvars->w2C = -1;
    }
    vec_sub_ba(&to_listener, camera_position, self + 0x40);
    to_listener.w = 0;
    inside = 1;
    vec_rotate_by_matrix(&local, &to_listener, self + 0x50);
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
    sound = (Ent_003F02D8 *)(pvars->ids[pvars->k] * 32 + sound_definition_table_003F02D8);
    flags = 0;
    if (sound->f18) flags |= 4;
    if (inside == 1) {
        {
            s32 idx = pvars->sA;
            u8 *slot;

            if (idx != -1) {
                slot = sound_slots_base_003F02D8 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) sound_stop(idx);
            }
        }
        pvars->sA = -1;
        {
            s32 idx = pvars->sB;
            u8 *slot;

            if (idx == -1 || (slot = sound_slots_base_003F02D8 + (idx << 7), *(u8 **)(slot + 0x100) != self) || slot[0xD0] == 0) {
                if (timer_tick(&pvars->s18)) {
                    pvars->sB = func_L01_004AAE90(pvars->ids[pvars->k], flags | 0x110, self, 0x400);
                    if (pvars->s14 > 0) {
                        pvars->s18 = (s32)((pvars->s10 + rand_below(pvars->s14 - pvars->s10)) * 50.0f);
                    }
                }
            }
        }
        return;
    }
    distance_ratio = 1.0f;
    vec_rotate_by_matrix(&local, &local, self + 0x10);
    vec_add_ba(&local, &local, self + 0x40);
    vec_sub_ab(&from_nearest, camera_position, &local);
    distance = vec_length(&from_nearest);
    if (sound->f4 < distance) {
        {
            s32 idx = pvars->sA;
            u8 *slot;

            if (idx != -1) {
                slot = sound_slots_base_003F02D8 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) sound_stop(idx);
            }
        }
        pvars->sA = -1;
        {
            s32 idx = pvars->sB;
            u8 *slot;

            if (idx != -1) {
                slot = sound_slots_base_003F02D8 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) sound_stop(idx);
            }
        }
        pvars->sB = -1;
    } else {
        distance_ratio = distance * (distance_ratio / (sound->f4 - sound->f0));
    }
    if (distance_ratio < 0.2f) {
        f32 t = (0.2f - distance_ratio) * 5.0f;
        f32 u = 1.0f - t;
        f32 k = sound->fC / sqrt_asm(t * t + u * u);

        inner_volume = t * k;
        outer_volume = u * k;
        {
            s32 idx = pvars->sB;
            u8 *slot;

            if (idx == -1 || (slot = sound_slots_base_003F02D8 + (idx << 7), *(u8 **)(slot + 0x100) != self) || slot[0xD0] == 0) {
                pvars->sB = func_L01_004AAE90(pvars->ids[pvars->k], flags | 0x110, self, 0x400);
            }
        }
        sound_set_volume(pvars->sB, inner_volume);
    } else {
        {
            s32 idx = pvars->sB;
            u8 *slot;

            if (idx != -1) {
                slot = sound_slots_base_003F02D8 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) {
                    sound_stop(idx);
                    pvars->sB = -1;
                }
            }
        }
        outer_volume = sound->fC * (1.0f - distance_ratio);
    }
    {
        s32 idx = pvars->sA;
        u8 *slot;

        if (idx == -1 || (slot = sound_slots_base_003F02D8 + (idx << 7), *(u8 **)(slot + 0x100) != self) || slot[0xD0] == 0) {
            if (outer_volume > 0) pvars->sA = func_L01_004AAE90(pvars->ids[pvars->k], flags | 0x10, self, 0x400);
        }
    }
    if (pvars->sA != -1) {
        *(vu0_q *)(sound_slot_positions_003F02D8 + (pvars->sA << 7)) = *(vu0_q *)&local;
    }
    sound_set_volume(pvars->sA, outer_volume);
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
typedef struct { u8 b0; u8 pad1[0xF]; s32 w10; u8 pad14[0xF0 - 0x14]; } Row_3F08C8;
typedef struct { u8 pad0[0x14]; s32 w14; u8 pad18[0x40 - 0x18]; s16 h40; } Obj142660_3F08C8;
typedef struct { u8 pad0[0x18]; s32 w18; u8 pad1C[0x26 - 0x1C]; s16 h26; s16 h28; s16 h2A; s16 h2C; u8 pad2E[2]; s32 w30; } Obj16C580_3F08C8;
typedef struct { u8 pad0[0x1228]; s32 w1228; u8 pad122C[0x25F2 - 0x122C]; u8 b25F2; } Obj1A4BE0_3F08C8;
extern s32 D_001D4B60;
extern s32 wrench_current_look;
extern s32 clank_texture_state;
extern s32 equipped_gun;
extern u8 cheat_big_clank[8];
extern u16 ship_paint_config;
extern s32 ship_config;
extern s32 D_001D4CF0_sda;
__asm__(".extern D_001D4CF0_sda, 4");
extern s32 level_current;
extern u8 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 1");
extern u8 level_visited[8];
extern Obj1A4BE0_3F08C8 hero;
extern Obj16C580_3F08C8 D_0016C580;
extern Obj142660_3F08C8 player_bolts;
extern u8 item_weapon_rows[];
extern Row_3F08C8 weapon_table_l01[];
extern s32 display_is_50hz[];
extern u8 map_record_buffers[];
extern u8 D_00142724[];
extern unsigned long frame_timer_total;
extern s32 game_mode_current;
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
extern void func_L01_003F26E0_003F08C8();
extern void func_L01_003F5808_003F08C8();
extern void func_L01_004027B0_003F08C8();
extern void func_L01_00403B68_003F08C8();
extern void func_L01_00403B90_003F08C8();
extern void func_L01_00403BB8_003F08C8();
extern void overlay_screen_draw_frame();
extern void draw_frame_blacked_out();
extern void func_L01_00403C88_003F08C8();
extern void func_L01_00404D80_003F08C8();
extern void func_L01_004054F0_003F08C8();
extern void func_L01_00407950_003F08C8();
extern void func_L01_004152F8_003F08C8();
extern void func_L01_00415410_003F08C8();
extern void func_L01_00415788_003F08C8();
extern void func_L01_00416DC8_003F08C8();
extern s32 item_9_level_tier();
extern void hud_widgets_init_003F08C8();
extern void level_state_reset();
extern void func_L01_00423020_003F08C8();
extern void func_L01_00423040_003F08C8();
extern void func_L01_004255E0_003F08C8();
extern void wrench_load(s32);
extern void func_L01_00425D48_003F08C8();
extern void func_L01_00425E10_003F08C8();
extern void clank_texture_load();
extern void level_load_core_003F08C8();
extern void func_L01_0042CBC0_003F08C8();
extern void map_init();
extern void func_L01_004309D0_003F08C8();
extern void func_L01_00431E88_003F08C8();
extern void func_L01_004334D0_003F08C8();
extern void func_L01_004361E0_003F08C8();
extern void hud_create();
extern void func_L01_00437560_003F08C8();
extern void hero_item_request();
extern void message_show();
extern void game_mode_apply_003F08C8();
extern void game_mode_cooldown_tick_003F08C8();
extern void func_L01_0045A590_003F08C8();
extern void func_L01_0045EEF0_003F08C8();
extern void music_Pause();
extern void func_L01_0045F360_003F08C8();
extern s32 func_L01_0045FDF0_003F08C8();
extern void pads_update_all_003F08C8();
extern void play_time_tick();
extern void gui_setup_003F08C8();
extern void func_L01_0047D148_003F08C8();
extern void pause_menu_frame_update();
extern void ship_sequence_update();
extern void ship_sequence_draw();
extern void func_L01_004B0298_003F08C8();
extern void func_L01_004B1020_003F08C8();
extern void func_L01_004B88B0_003F08C8();
extern void func_L01_004B8DC0_003F08C8();
extern void gameplay_update_003F08C8();
extern void game_mode_7_update();
extern void scripted_scene_update_003F08C8();
extern void vendor_frame();
extern void vendor_render();
extern void func_L01_004C5810_003F08C8();
extern void func_L01_004C5858_003F08C8();
extern void func_L01_004C58D8_003F08C8();
extern void func_L01_004C59F8_003F08C8();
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
    func_L01_004B1020_003F08C8();
    game_mode_current = 0;
    game_mode_requested = -2;
    game_mode_previous_l01 = 0;
    game_mode_frames = 0;
    level_state_reset();
    if (D_001D4B60 != player_bolts.h40) {
        func_L01_004255E0_003F08C8(player_bolts.h40);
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
    if (D_0016C580.w30 != (v & 0x1F)) {
        func_L01_00425E10_003F08C8(v & 0x1F);
    }
    level = ship_config & 3;
    if (D_0016C580.w18 != level) {
        func_L01_00425D48_003F08C8(level);
    }
    if (weapon_table_l01[item_weapon_rows[hero.w1228]].b0 == 0) {
        hero_item_request(9);
    }
    level_load_core_003F08C8(1, 0);
    map_init();
    hud_widgets_init_003F08C8();
    hud_create();
    gui_setup_003F08C8();
    rumble_clear_all_003F08C8();
    if (D_0016C580.h2C != 0) {
        func_L01_00404D80_003F08C8(8);
        D_0016C580.h2C = 0;
    }
    moby_update_step_003F08C8();
    D_0016C580.h2A = 1;
    if (D_0016C580.h28 != 0) {
        D_0016C580.h28 = 0;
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
        func_L01_0045A590_003F08C8(6, 1, 6, 0, 0);
    }
    D_0016C580.h26 = 0;
    D_001D52E8_sda = 0;
    if (level_current < 0x25) {
        if (level_visited[level_current] == 0) {
            level_visited[level_current] = 1;
            func_L01_00437560_003F08C8();
        }
    }
    func_L01_00404D80_003F08C8(4);
    frame_flip_count_003F08C8 = 0;
    func_L01_0045EEF0_003F08C8(0, 1, 0x400);
    music_Pause(0);
    func_0013CA20();
    func_L01_0045FDF0_003F08C8(1);
    {
        Row_3F08C8 *r = &weapon_table_l01[item_weapon_rows[equipped_gun]];
        func_L01_0042CBC0_003F08C8(r->w10);
    }
    func_L01_0045FDF0_003F08C8(1);
    {
        Row_3F08C8 *r = &weapon_table_l01[item_weapon_rows[player_bolts.w14]];
        func_L01_0042CBC0_003F08C8(r->w10);
    }
    func_L01_0045FDF0_003F08C8(1);
    game_mode_apply_003F08C8();
    if (game_mode_current == 0) {
        func_L01_0045F360_003F08C8();
    }
    while (level_exit_requested == 0) {
        frame_timer_total += *(volatile u32 *)0x10000800;
        *(volatile u32 *)0x10000800 = 0;
        D_L01_001DFB54 = 0;
        a = 0;
        b = 0;
        previous_mode = game_mode_current_003F08C8;
        func_L01_00407950_003F08C8();
        func_L01_004C58D8_003F08C8();
        func_L01_004C5858_003F08C8();
        func_L01_00415410_003F08C8();
        if (game_mode_current == 0 || game_mode_current == 2) {
            func_L01_00415788_003F08C8(1);
        } else {
            func_L01_00415788_003F08C8(1);
        }
        func_L01_004152F8_003F08C8();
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
                func_L01_00403B68_003F08C8();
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
            func_L01_00403B90_003F08C8();
            game_mode_frames = game_mode_frames + 1;
            break;
        case 18:
            func_L01_0047D148_003F08C8();
            game_mode_frames = game_mode_frames + 1;
            break;
        case 10:
        case 11:
        case 12:
        case 16:
            pads_update_all_003F08C8();
            func_L01_0045A590_003F08C8(0, 2, 0, 0, 0);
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
            func_L01_004361E0_003F08C8();
            func_L01_004B8DC0_003F08C8();
            func_L01_003F5808_003F08C8();
            func_L01_00403B68_003F08C8();
            game_mode_frames = game_mode_frames + 1;
            break;
        case 1:
            func_L01_004B88B0_003F08C8();
            game_mode_frames = game_mode_frames + 1;
            break;
        case 2:
            pads_update_all_003F08C8();
            scripted_scene_update_003F08C8();
            func_L01_00403BB8_003F08C8();
            func_L01_004054F0_003F08C8();
            game_mode_frames = game_mode_frames + 1;
            break;
        case 3:
            pads_update_all_003F08C8();
            pause_menu_frame_update();
            func_L01_00403C88_003F08C8();
            game_mode_frames = game_mode_frames + 1;
            break;
        case 4:
            pads_update_all_003F08C8();
            func_L01_00416DC8_003F08C8();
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
            func_L01_00423020_003F08C8();
            func_L01_00423040_003F08C8();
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
            func_L01_003F26E0_003F08C8();
        }
        func_L01_004334D0_003F08C8();
        func_L01_00431E88_003F08C8();
        memory_card_icon_update_003F08C8();
        func_L01_004C59F8_003F08C8(1);
        frame_load_ratio_l01 = (f32)*(volatile u32 *)0x10000800 / (display_is_50hz[0] != 0 ? 11520.0f : 9600.0f);
        if (hero.b25F2 == 0 && D_L01_001DFB54_003F08C8 == 0) {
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
        func_L01_004027B0_003F08C8();
        if (game_mode_current == 0 && hero.b25F2 != 0) {
            a = 1;
            if (hero.b25F2 != 2) {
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
                func_L01_004C5810_003F08C8();
            }
        }
    }
    func_L01_004309D0_003F08C8(map_record_buffers + (level_current << 11));
    if (travel_destination_level != level_current) {
        D_00142724[0] = D_001D545C_sda;
    }
    func_L01_004B0298_003F08C8();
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
    u8 pad0[0x10];
    s32 x10;
    u8 pad14[0x15C - 0x14];
    s32 x15C;
    u8 pad160[4];
    s32 x164;
    u8 pad168[4];
    s32 x16C;
    u8 pad170[0x17C - 0x170];
    s32 x17C;
} MemoryCardStatus;
typedef struct {
    u8 pad0[0x120];
    u16 x120;
} T_003F1218;
extern MemoryCardStatus memory_card_state;
extern T_003F1218 help_slots;
extern s32 save_card_step;
extern s32 save_screen_flags;
extern s32 game_mode_current_003F1218;
extern s32 frame_flip_count_003F1218;
extern s32 D_L01_001DF780_003F1218;
extern s32 game_mode_push(s32, s32, s32, s32, s32);
extern void begin_dma_section(s32);
extern void packet_set_gs_register(s32, unsigned long);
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

    if (!((u32)(memory_card_state.x15C - 15) < 2 || memory_card_state.x164 == 15 || D_L01_001DF780_003F1218 != 0)) {
        return;
    }
    if (memory_card_state.x16C != 0 || memory_card_state.x10 != 0) {
        memory_card_state.x17C = 0;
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
        if (help_slots.x120 == 0) {
            help_slots.x120 = 1;
        }
        D_L01_001DF780_003F1218 = 0;
        return;
    }
    if (game_mode_current_003F1218 == 0 && help_slots.x120 == 0) {
        game_mode_push(4, 1, 2, 0, 0);
        D_L01_001DF780_003F1218 = -1;
        return;
    }
    if ((u32)(memory_card_state.x15C - 15) < 2 || memory_card_state.x164 == 15) {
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
extern s32 display_is_50hz[];
extern s32 D_001D56C0_sda;
extern s32 D_001D56C4_sda;
__asm__(".extern D_001D56C0_sda, 4");
__asm__(".extern D_001D56C4_sda, 4");
extern s32 frame_flip_count;
extern s32 game_mode_current;
extern s8 D_L01_001E6DE1[];
extern void pads_update_all(void);
extern void gameplay_update(void);
extern void scripted_scene_update(void);
extern void func_L01_003F26E0(void);
extern s32 sce_gs_sync_v(s32);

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
        func_L01_003F26E0();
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
extern s32 display_is_50hz[];
extern s8 D_L01_001E6DE1[];
extern s32 frame_flip_count;
extern void pads_update_all(void);
extern void scripted_scene_update(void);
extern void func_L01_003F26E0(void);
extern s32 sce_gs_sync_v(s32);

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
    func_L01_003F26E0();
    result = sce_gs_sync_v(0);
    frame_flip_count++;
    return result;
}
/* localdecomp:end func_L01_003F1600 */

/* localdecomp:start func_L01_003F1680 */
extern void moby_update_step(void *a, s32 b, void *c);
extern G_3EF740 checkpoint_saved_record;
extern s16 music_primary_track[];
extern u8 camera_flythrough_active;
extern void packet_buffers_reset(void);
extern void func_0013CA28(void);
extern void snd_Pump(void);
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
    if (checkpoint_saved_record.x0 != 0) {
        n = checkpoint_saved_record.xC64;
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
extern void func_L01_003F5748(s32);

/* Split-screen setup callback for view 0: calls func_L01_003F5748(0), which probably selects
   that player's camera. */
void split_screen_setup_view0(void) {
    func_L01_003F5748(0);
}
/* localdecomp:end func_L01_003F1740 */

/* localdecomp:start func_L01_003F1760 */
extern void func_L01_003F5748_003F1760(s32);

/* Split-screen setup callback for view 1: calls func_L01_003F5748(1), which probably selects
   that player's camera. */
void split_screen_setup_view1(void) {
    func_L01_003F5748_003F1760(1);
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
extern void camera_publish_view();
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
extern s32 display_is_50hz[];
extern f32 frame_load;
extern f32 split_screen_view_time_left_003F1850[2];
extern void view_layout_apply_003F1850(s32);
extern void func_L01_00403440_003F1850(s32);
extern void func_L01_004C59F8_003F1850(s32);
extern void func_L01_004C58D8_003F1850(void);
extern void func_L01_004C5858_003F1850(void);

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
    func_L01_00403440_003F1850(view);
    split_screen_view_time_left_003F1850[view] = frame_load - elapsed;
    if (skip_flush == 0) {
        func_L01_004C59F8_003F1850(1);
        func_L01_004C58D8_003F1850();
        func_L01_004C5858_003F1850();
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
extern void func_L01_00407950_003F19B8(void);
extern void game_mode_cooldown_tick_003F19B8(void);
extern void game_mode_apply_003F19B8(void);
extern void packet_wait_flags(s32);
extern void packet_buffers_reset(void);
extern void snd_Pump(void);
extern void font_textures_invalidate(void);
extern void queue_frame_setup(void);
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);
extern void begin_dma_section(s32);
extern s32 screen_is_pending(s32);
extern void front_gui_draw_context(s32);
extern void dma_close_draw_section(void);
extern void packet_buffer_kick(void);
extern void packet_buffer_swap(void);
extern void gfx_queue_second_draw_env(void);
extern void gfx_queue_display_copy(s32);
extern void gfx_put_draw_env(void);
extern s32 sce_gs_sync_v(s32);
extern s32 game_mode_current;
extern s32 split_screen_extra_views;
extern s32 D_001D52F4;
extern s32 draw_layer_mask;
extern s32 frame_flip_count;
extern s32 game_mode_frames;
extern unsigned long frame_timer_total;
typedef struct {
    s32 w;
    s32 h;
} Screen_003F19B8;
extern Screen_003F19B8 screen_width;
extern s32 display_is_50hz[];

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
        func_L01_00407950_003F19B8();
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
void func_L01_003F1E98(s32 clear) {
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
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;
    unsigned short s4;
    unsigned short s6;
    unsigned short s8;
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
    u8 *step;
    for (i = 0; i < 8; i++) {
        step = rumble_pad_table_003F2000 + i * 128;
        for (j = 7; j >= 0; j--) {
            step[0] = 0;
            step[1] = 0;
            *(s16 *)(step + 0xa) = 0;
            *(s16 *)(step + 0xc) = 0;
            step[0xe] = 0;
            step += 16;
        }
    }
}
/* localdecomp:end func_L01_003F2000 */

/* localdecomp:start func_L01_003F2058 */
extern RumblePadSteps rumble_pad_table[];

/* Starts a rumble pattern on a pad: copies its steps (up to eight, ended by type 255) into free
   steps of the pad's record. Returns -1 if there is not room for all of them, 0 for a pad with
   no slot. */
int rumble_start(RumbleStep *pattern, Ctx_003F2058 *pad)
{
    int pad_index = 0;
    int step_count = 0;
    int i;
    int j;

    if (pad) {
        if (pad->b557 == 255)
            return 0;
        pad_index = pad->b54C * 4 + pad->b557;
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
    u8 *step;

    if (pad != 0) {
        u8 slot = ((u8 *)pad)[0x557];
        if (slot == 0xFF) {
            return;
        }
        pad_index = ((u8 *)pad)[0x54C] * 4 + slot;
    }
    n = 7;
    step = (u8 *)rumble_pad_table + (pad_index << 7);
    do {
        n -= 1;
        if (step[1] != 0) {
            step[1] = 0;
            *(s16 *)(step + 6) = 0;
        }
        step += 0x10;
    } while (n >= 0);
}
/* localdecomp:end func_L01_003F2278 */

/* localdecomp:start func_L01_003F22D8 */
extern RumblePadSteps rumble_pad_table[];
extern f32 fast_cos(f32);

/* Advances a pad's rumble steps one frame and writes the two motor levels to out: levels of
   additive steps are averaged per motor, then scaled by the average of the scaling steps (out of
   255). Returns the number of active steps. */
s32 rumble_mix_motors(s32 *motors, Ctx_003F2058 *pad) {
    s32 sums[3][4];
    s32 *scale_counts;
    s32 *add_counts;
    s32 i;
    s32 active;
    s32 pad_index;

    pad_index = 0;
    active = 0;
    if (pad) {
        if (pad->b557 == 255) {
            return 0;
        }
        pad_index = pad->b54C * 4 + pad->b557;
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
typedef struct RumblePadDevice {
    u8 pad0[0x188];
    u8 f188;
    u8 f189;
    u8 pad1[0x558 - 0x18A];
    u8 f558;
    u8 pad2[0x5C0 - 0x559];
} RumblePadDevice;
typedef struct RumbleLevels {
    s32 v;
    u8 b;
} RumbleLevels;
extern RumblePadDevice D_001CD0C0[8];
extern u8 pad_rumble_enabled[];
__asm__(".extern D_L01_001D5FC8_003F26E0, 4");
extern s32 D_L01_001D5FC8_003F26E0;
extern s32 rumble_mix_motors_003F26E0(RumbleLevels *, RumblePadDevice *);

/* Updates the rumble of every pad in use (and whose byte at `pad_rumble_enabled` is set), pulsing the
   first motor in proportion to its level and setting the second one's level directly. */
void func_L01_003F26E0(void)
{
    s32 i;
    s32 *pulse_sum = &D_L01_001D5FC8_003F26E0;
    for (i = 0; i < 8; i++) {
        RumblePadDevice *pad = &D_001CD0C0[i];
        if (pad->f558 != 0) {
            RumbleLevels levels;
            rumble_mix_motors_003F26E0(&levels, pad);
            if (pad_rumble_enabled[i] != 0) {
                s32 s = pulse_sum[i] + levels.v;
                pulse_sum[i] = s;
                if (s >= 0x100) {
                    pad->f188 = 1;
                    pulse_sum[i] = s - 0xFF;
                } else {
                    pad->f188 = 0;
                }
                pad->f189 = levels.b;
            }
        } else {
            pad->f188 = 0;
            pad->f189 = 0;
        }
    }
}
/* localdecomp:end func_L01_003F26E0 */
