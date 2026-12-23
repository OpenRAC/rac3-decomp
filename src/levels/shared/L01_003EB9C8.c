#include "common.h"
#include "vu0.h"

typedef struct { u8 pad[28]; u8 *p; } E_3EAB98;
typedef struct {
    u8 pad0[56];
    u8 started;
    u8 finished;
    u8 pad3A[8];
    s8 hero_state;
    s8 hero_state_type;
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
extern s128_003ED620 D_L01_001E29C0[];
extern E_003ED620 D_001A30B0[];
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
} Rec_003F2058;
typedef struct {
    u8 pad[0x54C];
    u8 b54C;
    u8 pad54D[0x557 - 0x54D];
    u8 b557;
} Ctx_003F2058;
typedef struct {
    Rec_003F2058 r[8];
} Tab_003F2058;

/* localdecomp:start func_L01_003EB9C8 */
extern void func_0038D328(void *, void *);
extern void func_0038D590(void *, void *);
/* Init for the scripted camera (mode 5): sets the default spring settings for position and
   angles, sets the camera's matrix from its angles and clears its ending state. */
void func_L01_003EB9C8(u8 *camera) {
    u8 rotation[64] __attribute__((aligned(16)));
    u8 *vars;
    u8 *angle_spring;
    *(s32 *)(*(u8 **)(camera + 112) + 192) = 4;
    angle_spring = *(u8 **)(camera + 112) + 48;
    *(f32 *)(angle_spring + 32) = 0.05f;
    *(f32 *)(angle_spring + 36) = 0.3f;
    *(f32 *)(angle_spring + 40) = 1.0f;
    *(s16 *)(angle_spring + 44) = 1;
    qzero(angle_spring);
    vars = *(u8 **)(camera + 112);
    qzero(vars);
    *(f32 *)(vars + 24) = 1.0f;
    *(s16 *)(vars + 28) = 1;
    *(f32 *)(vars + 16) = 0.3f;
    *(f32 *)(vars + 20) = 0.3f;
    func_0038D328(rotation, camera + 64);
    func_0038D590(camera, rotation);
    *(s16 *)(camera + 126) = 0;
}
/* localdecomp:end func_L01_003EB9C8 */

/* localdecomp:start func_L01_003EBA68 */
extern char *D_L01_001DF804_003EBA68;
extern u8 D_L01_001E2B90_003EBA68[];
extern s32 func_L01_0040DFC0_003EBA68(void *);
extern void func_L01_00445438_003EBA68(void *, void *, void *, f32);
extern void func_L01_00445510_003EBA68(void *, void *, void *, f32);
extern void func_L01_003F5FC0_003EBA68(void *, void *, void *);
extern f32 func_L01_0040F440_003EBA68(f32, f32);
extern f32 func_L01_00445320_003EBA68(f32, f32, f32);
extern f32 func_L01_004453B8_003EBA68(f32, f32, f32);
extern f32 func_L01_004451D0_003EBA68(f32, f32, f32, f32, f32);
extern void func_L01_003F5F10_003EBA68(void *, void *, void *);
extern f32 func_L01_003F3520_003EBA68(void *, f32, f32, f32, f32, f32);
extern f32 func_L01_003F35B0_003EBA68(void *, f32, f32, f32, f32, f32);
extern void func_L01_0040EB88_003EBA68(void *, void *);
extern void func_L01_0040EDF0_003EBA68(void *, void *);
extern void func_L01_00404AD8_003EBA68(void *, void *);
extern void func_L01_003EB750_003EBA68(void);

/* Moves the scripted camera towards its goal position and angles according to its kind: 1 and 4
   snap, 2 blends over a timer, 3 swings around the hero in polar coordinates, and any other
   springs towards it. It then rebuilds the camera's matrix and, if the record asks, queues the
   screen warp. */
void func_L01_003EBA68(u8 *camera) {
    f32 mtx[16] __attribute__((aligned(16)));
    u8 *vars = *(u8 **)(camera + 0x70);
    u8 *record = *(u8 **)(D_L01_001DF804_003EBA68 + *(s16 *)(camera + 0x84) * 32 + 28);
    u8 *angle_spring = vars + 0x30;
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
        func_L01_00445438_003EBA68(camera + 0x30, camera + 0x30, goal, t);
        func_L01_00445510_003EBA68(camera + 0x40, camera + 0x40, vars + 0x90, t);
    } else if (kind == 3) {
        f32 goal_turn, hero_turn, t, n;
        f32 *orbit;
        u8 *hero_data;
        u8 *hero;

        if (func_L01_0040DFC0_003EBA68(timer) != 0) {
            *(u128_t *)(camera + 0x30) = *(u128_t *)(vars + 0x80);
            *(u128_t *)(camera + 0x40) = *(u128_t *)(vars + 0x90);
        } else {
            orbit = (f32 *)timer;
            n = timer[1];
            t = (f32)(timer[1] - timer[0]) / n;
            hero_data = D_L01_001E2B90_003EBA68 + *(s32 *)(camera + 0x94) * 0x460;
            func_L01_003F5FC0_003EBA68(vars + 0xE8, goal, hero_data + 0x40);
            goal_turn = func_L01_0040F440_003EBA68(orbit[2], orbit[7]);
            hero_turn = func_L01_0040F440_003EBA68(goal[6], *(f32 *)(D_L01_001E2B90_003EBA68 + *(s32 *)(camera + 0x94) * 0x460 - 0x138));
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
            orbit[9] += (orbit[4] - orbit[9]) * func_L01_004451D0_003EBA68(orbit[17], 0.0f, 1.0f, orbit[18], t);
            orbit[8] = func_L01_004453B8_003EBA68(orbit[8], orbit[3], t);
            hero = D_L01_001E2B90_003EBA68 + *(s32 *)(camera + 0x94) * 0x460;
            func_L01_00445438_003EBA68(orbit + 12, orbit + 12, hero + 0x40, t);
            func_L01_003F5F10_003EBA68(camera + 0x30, orbit + 7, orbit + 12);
            func_L01_00445510_003EBA68(camera + 0x40, camera + 0x40, goal + 4, t);
        }
    } else {
        if (*(s16 *)(vars + 0x1C) == 1) {
            *(f32 *)(camera + 0x30) = func_L01_003F3520_003EBA68(vars, *(f32 *)(camera + 0x30), goal[0], *(f32 *)(vars + 0x10), *(f32 *)(vars + 0x14), *(f32 *)(vars + 0x18));
            *(f32 *)(camera + 0x34) = func_L01_003F3520_003EBA68(vars + 4, *(f32 *)(camera + 0x34), goal[1], *(f32 *)(vars + 0x10), *(f32 *)(vars + 0x14), *(f32 *)(vars + 0x18));
            *(f32 *)(camera + 0x38) = func_L01_003F3520_003EBA68(vars + 8, *(f32 *)(camera + 0x38), goal[2], *(f32 *)(vars + 0x10), *(f32 *)(vars + 0x14), *(f32 *)(vars + 0x18));
        }
        if (*(s16 *)(angle_spring + 0x2C) == 1) {
            *(f32 *)(camera + 0x40) = func_L01_003F35B0_003EBA68(angle_spring, *(f32 *)(camera + 0x40), goal[4], *(f32 *)(angle_spring + 0x20), *(f32 *)(angle_spring + 0x24), *(f32 *)(angle_spring + 0x28));
            *(f32 *)(camera + 0x44) = func_L01_003F35B0_003EBA68(vars + 0x34, *(f32 *)(camera + 0x44), goal[5], *(f32 *)(angle_spring + 0x20), *(f32 *)(angle_spring + 0x24), *(f32 *)(angle_spring + 0x28));
            *(f32 *)(camera + 0x48) = func_L01_003F35B0_003EBA68(vars + 0x38, *(f32 *)(camera + 0x48), goal[6], *(f32 *)(angle_spring + 0x20), *(f32 *)(angle_spring + 0x24), *(f32 *)(angle_spring + 0x28));
        }
    }
    func_L01_0040EB88_003EBA68(mtx, camera + 0x40);
    func_L01_0040EDF0_003EBA68(camera, mtx);
    if (record[0x20] != 0) {
        func_L01_00404AD8_003EBA68(func_L01_003EB750_003EBA68, 0);
    }
}
/* localdecomp:end func_L01_003EBA68 */

/* localdecomp:start func_L01_003EBED0 */
/* Activation condition of the scripted camera (mode 5): always 0, so the mode never switches
   itself on. */
s32 func_L01_003EBED0(void) {
    return 0;
}
/* localdecomp:end func_L01_003EBED0 */

/* localdecomp:start func_L01_003EBED8 */
extern s32 D_001A4E18[];
extern void func_L01_003EBA68(u8 *a0);
extern void func_L01_003F6048(void *a0, u8 *a1, f32 f12);
/* Per-frame update of the scripted camera (mode 5): keeps the no-look timer at 2 and moves the
   camera; if the flag at pvars+0x120 is set it also clears camera byte +0x89 and resolves the
   position against camera collision with radius 0.5. */
void func_L01_003EBED8(u8 *camera) {
    u8 *timer = *(u8 **)(camera + 112) + 224;
    D_001A4E18[0] = 2;
    func_L01_003EBA68(camera);
    if (*(s32 *)(timer + 64) != 0) {
        camera[137] = 0;
        func_L01_003F6048(*(void **)(camera + 148), camera + 48, 0.5f);
    }
}
/* localdecomp:end func_L01_003EBED8 */

/* localdecomp:start func_L01_003EBF38 */
/* Per-frame check slot of the scripted camera (mode 5); does nothing. */
void func_L01_003EBF38(void) {

}
/* localdecomp:end func_L01_003EBF38 */

/* localdecomp:start func_L01_003EBF40 */
typedef int q_3EBF40 __attribute__((mode(TI)));
typedef struct {
    s32 x0;
    f32 x4;
    f32 x8;
    s32 xC;
} S30_3EBF40_003EBF40;
typedef struct {
    q_3EBF40 x0;
    f32 x10;
    f32 x14;
    s32 x18;
    s16 h1C;
    s16 h1E;
    u8 pad20[0x10];
    S30_3EBF40_003EBF40 s;
} P0_3EBF40_003EBF40;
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
} Q_3EBF40_003EBF40;
typedef struct {
    f32 x0;
    f32 x4;
    u8 pad8[8];
    f32 x10;
    f32 x14;
} A_3EBF40_003EBF40;
typedef struct {
    f32 x0;
    s32 x4;
    void *x8;
} T_3EBF40_003EBF40;
typedef struct {
    P0_3EBF40_003EBF40 p0;
    Q_3EBF40_003EBF40 q;
    A_3EBF40_003EBF40 a;
    T_3EBF40_003EBF40 t;
} P_3EBF40_003EBF40;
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
} B_3EBF40_003EBF40;
typedef struct {
    u8 pad0[0x54];
    S_3EBF40_003EBF40 *x54;
    u8 pad58[0x150 - 0x58];
    B_3EBF40_003EBF40 b;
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
    P_3EBF40_003EBF40 *pv;
    u8 pad74[0x7E - 0x74];
    s16 h7E;
    u8 pad80[0x94 - 0x80];
    s32 w94;
} M_3EBF40_003EBF40;
extern Ent003EC730 D_L01_001E2A40_003EBF40[];
extern f32 func_L01_0040E8F8_003EBF40(f32);
extern f32 func_L01_0040E910_003EBF40(f32);
extern void func_L01_0040E620_003EBF40(void *, void *, f32);
extern f32 func_L01_0040E9C0_003EBF40(f32, f32);

/* Init for the swing and grapple camera (mode 7): sets spring and follow settings, takes over
   the current game camera's position and matrix, and aims the yaw along the hero's swing (states
   43 and 44) or towards the anchor. */
void func_L01_003EBF40(u8 *camera_object) {
    M_3EBF40_003EBF40 *camera = (M_3EBF40_003EBF40 *)camera_object;
    E_3EBF40_003EBF40 *player_camera = (E_3EBF40_003EBF40 *)&D_L01_001E2A40_003EBF40[camera->w94];
    P_3EBF40_003EBF40 *vars = camera->pv;
    Q_3EBF40_003EBF40 *swing = &vars->q;
    B_3EBF40_003EBF40 *hero_data = &player_camera->b;
    P_3EBF40_003EBF40 *pv2;
    T_3EBF40_003EBF40 *t;
    A_3EBF40_003EBF40 *follow;
    P0_3EBF40_003EBF40 *position_spring;
    S30_3EBF40_003EBF40 *angle_spring;
    P_3EBF40_003EBF40 *pb;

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
    angle_spring = &pb->p0.s;
    angle_spring->x4 = 0.02f;
    angle_spring->x8 = 0.2f;
    angle_spring->xC = 0;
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
    ((E_3EBF40_003EBF40 *)&D_L01_001E2A40_003EBF40[camera->w94])->x324 = 50;
}
/* localdecomp:end func_L01_003EBF40 */

/* localdecomp:start func_L01_003EC1A0 */
extern u8 D_L01_001E2A40_003EC1A0[];
extern u16 *D_L01_0021DE20_003EC1A0[];
extern u8 *D_L01_001E001C_003EC1A0;
extern s32 D_L01_001D545C_003EC1A0;
extern f32 func_003C4138(void *, f32, f32);
extern f32 func_00382C58_003EC1A0(f32, f32, f32 *, f32, f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038D160(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_0038CB00(void *);

/* Places the swing and grapple camera. While swinging (hero state 43) it turns the yaw towards
   the next swing target in the anchor's moby group (in some levels only), otherwise along the
   hero's facing; then it puts the camera behind the hero at the follow distance and height. */
void func_L01_003EC1A0(u8 *camera)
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
    player_camera = D_L01_001E2A40_003EC1A0 + *(s32 *)(camera + 0x94) * 0x460;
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
    func_003C4138(*(u8 **)(*(u8 **)(player_camera + 0x50) + 0x70) + 0xA0, distance, 0.16000001f);
    func_003C4138(*(u8 **)(*(u8 **)(player_camera + 0x50) + 0x70) + 0xB0, height, 0.080000006f);
    func_003C4138(*(u8 **)(*(u8 **)(player_camera + 0x50) + 0x70) + 0x8C, height - 0.5f, 0.16000001f);
    if (*(s32 *)(hero_data + 0x100) == 0x2B) {
        if ((D_L01_001D545C_003EC1A0 != 0xE && D_L01_001D545C_003EC1A0 != 7 && D_L01_001D545C_003EC1A0 != 9)
            || ((anchor = *(u8 **)(hero_data + 0x138)) != 0 && anchor[0x21] == 0xFF)) {
            *yaw = func_00382C58_003EC1A0(*yaw, *(f32 *)(hero_data + 0x58), yaw + 1, 0.00125f, 0.175f, 0.0f);
        } else {
            next_node = 0;
            best_score = 1000.0f;
            node_list = D_L01_0021DE20_003EC1A0[anchor[0x21]];
            if (node_list != 0) {
                do {
                    node = D_L01_001E001C_003EC1A0 + ((*node_list & 0x7FFF) << 8);
                    if (node != anchor) {
                        /* Only these moby classes count as further swing targets. */
                        if (*(s16 *)(node + 0xAA) == 0x323 || *(s16 *)(node + 0xAA) == 0x2F6 || *(s16 *)(node + 0xAA) == 0x19C4) {
                            vec_sub_ab(&to_node, node + 0x10, anchor + 0x10);
                            func_0038CF68(&direction, &to_node, 1.0f);
                            facing.x = func_0038D098(*(f32 *)(hero_data + 0x58));
                            facing.y = func_0038D0B0(*(f32 *)(hero_data + 0x58));
                            facing.z = 0.0f;
                            ahead = func_0038CE68(&direction, &facing);
                            if (0.0f < ahead) {
                                score = func_0038CEA8(&to_node) - ahead * 10.0f;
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
                *yaw = func_00382C58_003EC1A0(*yaw, func_0038D160(to_node.x, to_node.y), yaw + 1, 0.00125f, 0.175f, 0.0f);
            } else if (*(s32 *)(swing + 0x40) == 1) {
                *yaw = func_00382C58_003EC1A0(*yaw, *(f32 *)(*(u8 **)(swing + 0x44) + 0xF8), yaw + 1, 0.00125f, 0.175f, 0.0f);
            } else {
                *yaw = func_00382C58_003EC1A0(*yaw, *(f32 *)(hero_data + 0x58), yaw + 1, 0.00125f, 0.175f, 0.0f);
            }
        }
    } else if (*(s32 *)(hero_data + 0x100) == 0x24) {
        if (*(s32 *)(swing + 0x40) == 1) {
            *yaw = func_00382C58_003EC1A0(*yaw, *(f32 *)(*(u8 **)(swing + 0x44) + 0xF8), yaw + 1, 0.00125f, 0.175f, 0.0f);
        } else {
            *yaw = func_00382C58_003EC1A0(*yaw, *(f32 *)(hero_data + 0x58), yaw + 1, 0.00125f, 0.175f, 0.0f);
        }
    }
    *(f32 *)(swing + 0x30) = func_0038D098(*yaw);
    *(f32 *)(swing + 0x34) = func_0038D0B0(*yaw);
    *(s32 *)(swing + 0x38) = 0;
    *(f32 *)(swing + 0x3C) = *(f32 *)(swing + 0x38);
    func_0038CF68(&position, swing + 0x30, -*follow);
    position.z = position.z + follow[4];
    vec_add_ba(&position, &position, hero_data + 0x40);
    if (func_0038CB00(vars + 0x1E) != 0) {
        *(vu0_q *)(camera + 0x30) = *(vu0_q *)&position;
    } else {
        *(vu0_q *)(camera + 0x30) = *(vu0_q *)&position;
    }
}
/* localdecomp:end func_L01_003EC1A0 */

/* localdecomp:start func_L01_003EC650 */
extern Ent003EC730 D_L01_001E2A40_003EC650[];
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D0C8(f32);
extern f32 func_00382C58(void *, f32, f32, f32, f32, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D890(void *, void *, void *, f32);

/* Turns the swing camera's matrix so that it pitches towards a point above the hero (eased in
   while he is in state 36), then re-squares the matrix against the player's up axis. */
void func_L01_003EC650(u8 *camera)
{
    u8 *player_camera = (u8 *)&D_L01_001E2A40_003EC650[*(s32 *)(camera + 0x94)];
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
    func_0038CF68(&to_target, &to_target, 1.0f);
    angle = 1.5707964f - func_0038D0C8(func_0038CE68(&to_target, camera));
    if (*(s32 *)(player_camera + 0x100) == 0x24) {
        *pitch_blend += 0.017f;
        if (1.0f < *pitch_blend) {
            *pitch_blend = 1.0f;
        }
        turn = angle * *pitch_blend;
    } else {
        turn = func_00382C58(pitch_blend, 0.0f, angle, 0.02f, 0.175f, 0.0f);
    }
    func_0038CE90(&axis, &to_target, camera + 0x40);
    func_0038D890(camera, camera + 0x40, &axis, turn);
    func_0038CF68(camera + 0x40, camera, 1.0f);
    *(vu0_v4 *)camera = *(vu0_v4 *)(camera + 0x40);
    func_0038CE90(camera + 0x10, camera, &D_L01_001E2A40_003EC650[*(s32 *)(camera + 0x94)].pad0[0x60] + 0x20);
    func_0038CF68(camera + 0x10, camera + 0x10, 1.0f);
    func_0038CE90(camera + 0x20, camera + 0x10, camera);
}
/* localdecomp:end func_L01_003EC650 */

/* localdecomp:start func_L01_003EC848 */
extern void func_L01_003EC650_003EC848(void *);
extern void func_L01_003EC848(void *);

extern void func_L01_003EC1A0_003EC848();
/* Runs the two halves of the swing and grapple camera: placing it, then aiming it. */
void func_L01_003EC848(void *camera) {
    func_L01_003EC1A0_003EC848(camera);
    func_L01_003EC650_003EC848(camera);
}
/* localdecomp:end func_L01_003EC848 */

LINKER_REMNANT("asm/levels", func_L01_003EC878);

/* localdecomp:start func_L01_003EC898 */
/* Activation condition of the swing and grapple camera (mode 7): always 0. */
s32 func_L01_003EC898(void) {
    return 0;
}
/* localdecomp:end func_L01_003EC898 */

/* localdecomp:start func_L01_003EC8A0 */
extern u8 D_L01_001E2A40_003EC8A0[];
extern void func_L01_003EBF40(u8 *);
extern void func_L01_003EC848_003EC8A0(void *);
extern void func_L01_003F6048(void *a0, u8 *a1, f32 f12);
/* Per-frame update of the swing and grapple camera (mode 7): re-initializes it when the hero
   swings to a different anchor, then places and aims it and resolves camera collision. */
void func_L01_003EC8A0(u8 *camera) {
    u8 *player_camera;
    u8 *hero_data;
    u8 *swing_state;
    s32 hero_state;
    player_camera = D_L01_001E2A40_003EC8A0 + *(s32 *)(camera + 148) * 1120;
    hero_data = player_camera + 336;
    swing_state = *(u8 **)(camera + 112) + 184;
    hero_state = *(s32 *)(hero_data + 256);
    if (hero_state == 43 || (u32)(hero_state - 35) < 3) {
        if (*(s32 *)(swing_state + 8) != *(s32 *)(hero_data + 312)) {
            *(u128_t *)(*(u8 **)(player_camera + 84) + 48) = *(u128_t *)(camera + 48);
            *(u128_t *)*(u8 **)(player_camera + 84) = *(u128_t *)camera;
            *(u128_t *)(*(u8 **)(player_camera + 84) + 16) = *(u128_t *)(camera + 16);
            *(u128_t *)(*(u8 **)(player_camera + 84) + 32) = *(u128_t *)(camera + 32);
            func_L01_003EBF40(camera);
            *(s32 *)(D_L01_001E2A40_003EC8A0 + *(s32 *)(camera + 148) * 1120 + 804) = 37;
        }
    }
    func_L01_003EC848_003EC8A0(camera);
    func_L01_003F6048(*(void **)(camera + 148), camera + 48, 0.5f);
    *(s32 *)(*(u8 **)(camera + 112) + 128) = 0;
}
/* localdecomp:end func_L01_003EC8A0 */

/* localdecomp:start func_L01_003EC990 */
extern Ent003EC730 D_L01_001E2A40[];

/* Per-frame check of the swing and grapple camera: when the requested camera mode is no longer
   this one (and the hero state is not 6), marks the camera as ending with state 3. */
void func_L01_003EC990(Obj_003EC990 *camera) {
    u8 *player_camera = (u8 *)D_L01_001E2A40 + camera->w94 * 0x460;
    Sub_003EC990 *hero_data = (Sub_003EC990 *)(player_camera + 0x150);
    if (hero_data->xFC != camera->mode && hero_data->x100 != 6) {
        camera->f7D = 0;
        camera->ending = 3;
    }
}
/* localdecomp:end func_L01_003EC990 */

/* localdecomp:start func_L01_003EC9E0 */
extern char * D_L01_001DF804 __attribute__((section(".sdata")));
extern char *D_L01_001DF804 __attribute__((section(".sdata")));

/* from rac2-decomp's func_L00_00429020, renamed */
void func_L01_003EC9E0(int record_index) {
    unsigned char *record;
    record = *(unsigned char **)(D_L01_001DF804 + record_index * 0x20 + 0x1C);
    record[0x38] = 1;
    record[0x39] = 0;
}
/* localdecomp:end func_L01_003EC9E0 */

/* localdecomp:start func_L01_003ECA10 */
extern char *D_L01_001DF804;
/* Returns 1 when a path camera's record has been initialized and is marked finished. */
int func_L01_003ECA10(int record_index) {
    unsigned char *record = *(unsigned char **)(D_L01_001DF804 + record_index * 32 + 28);
    int result = 0;
    if (record[68]) {
        result = record[57] != 0;
    }
    return result;
}
/* localdecomp:end func_L01_003ECA10 */

LINKER_REMNANT("asm/levels", func_L01_003ECA40);

/* localdecomp:start func_L01_003ECA48 */
extern char *D_L01_001DF804;
extern s32 D_001D545C;
extern u8 D_001BBC40[][16];
extern u8 D_001A4C60[];
extern u8 *D_L01_0021F6C0[];
extern s32 func_00382380(void *, s32, s32);
extern s32 func_L01_0044BFC8(void *, s32);
extern s32 func_L01_0044C078(void *, s32);
extern s32 func_L01_004463F8(void *, u8 *, s32);

/* Returns whether a path camera's trigger holds: never once its progress flag is set; otherwise
   the hero is inside its cuboid, cylinder, sphere or polygon, or (with none of these) the record
   was started and not finished. */
s32 func_L01_003ECA48(u8 *camera) {
    u8 *record = (*(E_3EAB98 * *)&D_L01_001DF804)[*(s16 *)(camera + 0x84)].p;
    u8 *polygon;

    if (*(s32 *)(record + 160) != -1) {
        if (D_001BBC40[D_001D545C][*(s32 *)(record + 160)] & 0x80) {
            return 0;
        }
    }
    if (*(s32 *)(record + 12) >= 0) {
        if (func_00382380(D_001A4C60, *(s32 *)(record + 12), 0)) {
            return 1;
        }
    } else if (*(s32 *)(record + 16) >= 0) {
        if (func_L01_0044BFC8(D_001A4C60, *(s32 *)(record + 16))) {
            return 1;
        }
    } else if (*(s32 *)(record + 8) >= 0) {
        if (func_L01_0044C078(D_001A4C60, *(s32 *)(record + 8))) {
            return 1;
        }
    } else if (*(s32 *)(record + 20) >= 0) {
        polygon = D_L01_0021F6C0[*(s32 *)(record + 20)];
        if (func_L01_004463F8(D_001A4C60, polygon + 16, *(s32 *)polygon)) {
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
/* after func_L01_0036DB78 (screen_warp_draw) in L01_0036B670.c */
typedef struct {
    u8 pad_0[0x150];
    s16 width;
    s16 height;
} Screen_003ECB58;
extern s32 D_001D5520;
extern Screen_003ECB58 D_001CFEC0;
__asm__(".extern D_L01_001DF71C, 4");
__asm__(".extern D_L01_001DF720, 4");
__asm__(".extern D_L01_001DF724, 4");
extern s32 D_L01_001DF71C;
extern s32 D_L01_001DF720;
extern s32 D_L01_001DF724;
extern void func_L01_004C5E28(void);
extern void func_003A9440(s32, unsigned long);
extern long func_00389598(s32);
extern void func_0038B4D0(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
/* Draws the screen warp used by the cameras: the frame redrawn in four mirrored quarters, then
   an effect texture blended over the whole screen. */
void func_L01_003ECB58(void) {
    long colour;
    long frame_tex;

    func_L01_004C5E28();
    if (D_001D5520) {
        D_L01_001DF724 = -1;
        D_L01_001DF71C = 0xEC;
        D_L01_001DF720 = 0xF0;
    }
    func_003A9440(0x47, 0x513F1);
    func_003A9440(0x42, 0x800000006A);
    frame_tex = func_00389598(0x42);
    colour = 0x6E7F7F7F;
    func_0038B4D0(0, 0, (s32)(D_001CFEC0.width * 0.5f), (s32)(D_001CFEC0.height * 0.5f), 0, 0, 0xFF, 0xFF, colour, frame_tex);
    func_0038B4D0(D_001CFEC0.width, 0, -(s32)(D_001CFEC0.width * 0.5f), (s32)(D_001CFEC0.height * 0.5f), 0, 0, 0xFF, 0xFF, colour, frame_tex);
    func_0038B4D0(0, D_001CFEC0.height, (s32)(D_001CFEC0.width * 0.5f), -(s32)(D_001CFEC0.height * 0.5f), 0, 0, 0xFF, 0xFF, colour, frame_tex);
    func_0038B4D0(D_001CFEC0.width, D_001CFEC0.height, -(s32)(D_001CFEC0.width * 0.5f), -(s32)(D_001CFEC0.height * 0.5f), 0, 0, 0xFF, 0xFF, colour, frame_tex);
    func_003A9440(0x42, 0x800000006A);
    func_003A9440(0x42, 0x8000000054);
    func_0038B4D0(0, 0, D_001CFEC0.width, D_001CFEC0.height, 10, 8, D_L01_001DF71C, D_L01_001DF720, 0x7F6F6F6F, func_00389598(D_L01_001DF724));
}
/* localdecomp:end func_L01_003ECB58 */

/* localdecomp:start func_L01_003ECDD0 */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 d;
} Pt_003ECDD0;
typedef struct {
    s32 n;
    u8 pad4[0xC];
    Pt_003ECDD0 pt[1];
} Path_003ECDD0;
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
} Info_003ECDD0;
typedef struct {
    s32 w0;
    s32 w4;
    f32 f8;
    f32 fC;
    s32 w10;
    s16 h14;
    s16 h16;
} Q_003ECDD0;
typedef struct {
    u8 pad0[0x70];
    u8 *p70;
    u8 pad74[0x84 - 0x74];
    s16 h84;
    u8 pad86[0x94 - 0x86];
    s32 w94;
} Obj_003ECDD0;
typedef struct {
    u8 pad0[0x54];
    u8 *p54;
    u8 pad58[0x460 - 0x58];
} Ent_003ECDD0;
typedef struct {
    u8 pad0[0xB0];
    f32 fB0;
} G_003ECDD0;

extern char *D_L01_001DF804;
extern Path_003ECDD0 *D_L01_0021F6C0_003ECDD0[];
extern Ent_003ECDD0 D_L01_001E2A40_003ECDD0[];
extern G_003ECDD0 D_L01_001E7580;
extern u8 D_L01_001D667B_003ECDD0;
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CF00(void *, void *);
extern void func_L01_005003D0(s32, s32);

/* Init for the path flythrough camera (mode 0x13): collects field-of-view keys from the camera
   path's points, stores each segment's length in the point's fourth word, works out the speed
   from the duration, copies the game camera's pose and puts the hero into state 0x74 unless the
   record says not to. */
void func_L01_003ECDD0(Obj_003ECDD0 *camera)
{
    Info_003ECDD0 *record;
    Q_003ECDD0 *motion;
    Path_003ECDD0 *camera_path;
    Path_003ECDD0 *look_path;
    s32 i;
    s32 j;
    s32 k;
    s32 key_count;
    s32 duration;
    s32 x;
    f32 d;
    f32 f;
    u8 *b;

    record = *(Info_003ECDD0 **)(D_L01_001DF804 + camera->h84 * 32 + 28);
    record->b38 = 1;
    motion = (Q_003ECDD0 *)(camera->p70 + 0x40);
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
    f = func_0038D160(1.0f, D_L01_001E7580.fB0);
    *(f32 *)(b + 0x30) = f + f;
    if (record->b44 == 0) {
        if (record->w20 >= 0) {
            camera_path = D_L01_0021F6C0_003ECDD0[record->w20];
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
                d = func_0038CF00(&camera_path->pt[i], &camera_path->pt[(i + 1) % camera_path->n]);
                *(f32 *)((u8 *)camera_path + (i << 4) + 0x1C) = d;
                if (i < camera_path->n - 1) {
                    motion->f8 += d;
                }
            }
        }
        D_L01_001D667B_003ECDD0 = 1;
    }
    duration = record->h3A;
    if (duration > 0) {
        record->f3C = motion->f8 / (f32)((duration * 5 + 2) / 6) * 60.0f;
    }
    if (record->w24 >= 0) {
        look_path = D_L01_0021F6C0_003ECDD0[record->w24];
        for (k = 0; k < look_path->n; k++) {
            d = func_0038CF00(&look_path->pt[k], &look_path->pt[(k + 1) % look_path->n]);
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
        Ent_003ECDD0 *e = &D_L01_001E2A40_003ECDD0[camera->w94];

        *(u128_t *)((u8 *)camera + 0x30) = *(u128_t *)(e->p54 + 0x30);
        *(u128_t *)((u8 *)camera + 0x00) = *(u128_t *)(e->p54 + 0x00);
        *(u128_t *)((u8 *)camera + 0x10) = *(u128_t *)(e->p54 + 0x10);
        *(u128_t *)((u8 *)camera + 0x20) = *(u128_t *)(e->p54 + 0x20);
    }
    if (record->b41 == 0) {
        func_L01_005003D0(0x74, 1);
    }
    record->b44 = 1;
}
/* localdecomp:end func_L01_003ECDD0 */

/* localdecomp:start func_L01_003ED1F8 */
/* rac3's cam_path_update_cinematic: rac2's PAL cam_path_update_cinematic_pal
 * (rac2 src/pal/levels/shared/L00_0042EA98-cc.c) with rac3's skip flags (0x54/0x55), the
 * end-of-run states 5 and 6 and the target moby's callback. */
typedef struct { s32 unused[4]; f32 vals[9]; } CamK_003ED1F8;
typedef struct { u8 pad[0x60]; f32 vals[8]; s32 ids[8]; } CamKeys_003ED1F8;
extern char *D_L01_001DF804;
extern s32 D_L01_001DFD38;
extern f32 D_L01_001DF950;
__asm__(".extern D_L01_001DF950, 16");
extern s32 D_L01_001DF95C;
extern u8 D_L01_001D667B_003ECDD0;
extern char *D_L01_001E001C;
extern u8 D_L01_001E2DC0[];
extern G_003ECDD0 D_L01_001E7580;
extern f32 D_L01_001E7630[];
extern u8 D_001A4EC0[];
extern u8 *D_L01_0021F6C0[];
extern void func_003873C0();
extern void func_L01_003ECB58(void);
extern s32 func_0038CB00(void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038CF00(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003C3BE8(f32, f32, f32);
extern s32 func_003A0EC0(s32, s32, s32, s32, s32);
extern void func_L01_003EC9E0(s32);
extern void func_L01_003F5498(s32, f32);
extern void func_L01_003F55D0(s32, s32, f32, f32);
extern void func_L01_00404AD8(void *, void *);
extern s32 (**func_L01_0043B568(s32, s32, s32))(void *);
extern s32 func_L01_00476498(void *, void *, s32 *, f32 *, s32, f32);
extern void func_L01_005003D0(s32, s32);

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
    record = *(u8 **)(D_L01_001DF804 + *(s16 *)(camera + 0x84) * 0x20 + 0x1C);
    D_L01_001DFD38 = 1;

    if (*(s16 *)(motion + 0x14) == 0) {
        char *start_point;
        char *look_point;
        char *position;
        char *target_moby;
        f32 *look_offset;
        if (record[0x54] == 0) {
            D_L01_001DF950 += 0.05f;
        }
        if (1.0f <= D_L01_001DF950 || record[0x54] != 0) {
            start_point = D_L01_0021F6C0[*(s32 *)(record + 0x20)];
            look_point = D_L01_0021F6C0[*(s32 *)(record + 0x24)];
            position = camera + 0x30;
            D_L01_001DF950 = 1.0f;
            start_point = start_point + 0x10;
            D_L01_001DF95C = record[0x56] == 0;
            *(s16 *)(motion + 0x14) = 1;
            *(vu0_q *)position = *(vu0_q *)start_point;
            if (*(s32 *)(record + 0x28) >= 0) {
                target_moby = D_L01_001E001C + (*(s32 *)(record + 0x28) << 8);
                look_offset = (f32 *)(record + 0x2C);
                v1[0] = look_offset[0];
                v1[1] = look_offset[1];
                v1[2] = look_offset[2];
                v1[3] = 0.0f;
                func_0038D000(v1, v1, D_L01_001E2DC0 + *(s32 *)(camera + 0x94) * 0x460);
                vec_add_ba(v2, target_moby + 0x10, v1);
                vec_sub_ab(va, v2, position);
            } else {
                vec_sub_ab(va, look_point + 0x10, position);
            }
            func_0038CE20(v1, D_001A4EC0, -1.0f);
            func_0038CF68(camera, va, 1.0f);
            func_0038CE90(camera + 0x10, camera, v1);
            func_0038CF68(camera + 0x10, camera + 0x10, 1.0f);
            func_0038CE90(camera + 0x20, camera + 0x10, camera);
        }
        return;
    }
    if (*(s16 *)(motion + 0x14) == 2) {
        f32 x;
        f32 sine;
        f32 cosine;
        if (record[0x55] == 0) {
            D_L01_001DF950 += 0.05f;
        }
        if (1.0f <= D_L01_001DF950 || record[0x55] != 0) {
            if (record[0x55] == 0) {
                D_L01_001DF950 = 1.0f;
            }
            *(s16 *)(motion + 0x14) = 3;
            x = saved->vals[8] * 0.5f;
            sine = func_0038D0B0(x);
            cosine = func_0038D098(x);
            D_L01_001E7630[0] = sine / cosine;
            func_003873C0();
            record[0x39] = 1;
            *(s16 *)(camera + 0x7E) = 4;
            if (record[0x41] == 0) {
                func_L01_005003D0(0, 1);
            }
            if (*(s16 *)(record + 0x46) != -1) {
                func_003A0EC0(0, 2, 0, 0, 0);
            }
            D_L01_001D667B_003ECDD0 = 0;
            if (*(s32 *)(record + 0x4C) != -1) {
                func_L01_003EC9E0(*(s32 *)(record + 0x4C));
            } else {
                if (record[0x55] == 0) {
                    func_L01_003F5498(0, 12.0f);
                }
                D_L01_001DF95C = 0;
            }
            if (record[0x55] != 0 && *(s32 *)(record + 0x58) != 0) {
                func_L01_003F55D0(0, 1, 3.0f, 10.0f);
            }
        }
        if (record[0x45] != 0) {
            func_L01_00404AD8(func_L01_003ECB58, 0);
        }
        if (record[0x40] == 0) {
            return;
        }
    } else if (*(s16 *)(motion + 0x14) == 3) {
        return;
    } else if (*(s16 *)(motion + 0x14) == 1) {
        if (record[0x54] == 0) {
            D_L01_001DF950 -= 0.05f;
        }
        if (D_L01_001DF950 < 0.0f) {
            D_L01_001DF950 = 0.0f;
        }
        if (*(s32 *)(record + 0x48) != 0 || *(s16 *)(record + 0x46) != -1) {
            *(s16 *)(motion + 0x14) = (*(s16 *)(record + 0x46) == -1 || *(s32 *)(record + 0x48) < *(s16 *)(record + 0x46)) ? 5 : 6;
        }
    } else if (*(s16 *)(motion + 0x14) == 5) {
        if (record[0x54] == 0) {
            D_L01_001DF950 -= 0.05f;
        }
        if (D_L01_001DF950 < 0.0f) {
            D_L01_001DF950 = 0.0f;
        }
        if (func_0038CB00(motion + 0x16) != 0) {
            if (*(s16 *)(record + 0x46) == -1 || *(s16 *)(record + 0x46) < *(s32 *)(record + 0x48)) {
                *(s16 *)(motion + 0x14) = 4;
                *(s16 *)(motion + 0x16) = (*(s16 *)(record + 0x3A) * 5 + 2) / 6;
            } else {
                *(s16 *)(motion + 0x14) = 6;
                *(s16 *)(motion + 0x16) = ((*(s16 *)(record + 0x46) - *(s32 *)(record + 0x48)) * 5 + 2) / 6;
            }
        }
        if (record[0x45] != 0) {
            func_L01_00404AD8(func_L01_003ECB58, 0);
        }
        if (*(s32 *)(record + 0x5C) != -1) {
            char *target = D_L01_001E001C + (*(s32 *)(record + 0x5C) << 8);
            s32 (**cb)(void *) = func_L01_0043B568(*(s16 *)(target + 0xAA), 0, 4);
            if (cb != 0) {
                (*cb)(target);
            }
        }
        return;
    } else if (*(s16 *)(motion + 0x14) == 6) {
        if (record[0x54] == 0) {
            D_L01_001DF950 -= 0.05f;
        }
        if (D_L01_001DF950 < 0.0f) {
            D_L01_001DF950 = 0.0f;
        }
        if (func_0038CB00(motion + 0x16) != 0) {
            func_L01_003F55D0(0, 1, 3.0f, 10.0f);
            func_003A0EC0(4, 2, 0xC, 0, 0);
            if (*(s32 *)(record + 0x48) < *(s16 *)(record + 0x46)) {
                *(s16 *)(motion + 0x14) = 4;
                *(s16 *)(motion + 0x16) = (*(s16 *)(record + 0x3A) * 5 + 2) / 6;
            } else {
                *(s16 *)(motion + 0x14) = 5;
                *(s16 *)(motion + 0x16) = ((*(s32 *)(record + 0x48) - *(s16 *)(record + 0x46)) * 5 + 2) / 6;
            }
        }
        if (record[0x45] != 0) {
            func_L01_00404AD8(func_L01_003ECB58, 0);
        }
        if (*(s16 *)(record + 0x46) < *(s32 *)(record + 0x48)) {
            if (*(s32 *)(record + 0x5C) != -1) {
                char *target = D_L01_001E001C + (*(s32 *)(record + 0x5C) << 8);
                s32 (**cb)(void *) = func_L01_0043B568(*(s16 *)(target + 0xAA), 0, 4);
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
        CamKeys_003ED1F8 *keys;

        path = D_L01_0021F6C0[*(s32 *)(record + 0x20)];
        *(vu0_q *)va = *(vu0_q *)(camera + 0x30);
        finished = func_L01_00476498(path, camera + 0x30, (s32 *)motion, (f32 *)(motion + 4), 0, *(f32 *)(record + 0x3C) * 0.020000001f);
        if (*(s16 *)(motion + 0x16) != 0) {
            if (func_0038CB00(motion + 0x16) != 0) {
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
        keys = (CamKeys_003ED1F8 *)record;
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
                r = func_003C3BE8(keys->vals[i], keys->vals[i + 1], sum / total);
                m = r * 0.017453292f;
                m = m * 0.5f;
                sine = func_0038D0B0(m);
                cosine = func_0038D098(m);
                D_L01_001E7580.fB0 = sine / cosine;
                func_003873C0();
            }
            i++;
        }
        d = func_0038CF00(va, camera + 0x30);
        travelled = *(f32 *)(motion + 0x10) + d;
        *(f32 *)(motion + 0x10) = travelled;
        if (*(s32 *)(record + 0x28) >= 0) {
            char *target_moby = D_L01_001E001C + (*(s32 *)(record + 0x28) << 8);
            f32 *look_offset = (f32 *)(record + 0x2C);
            v2[0] = look_offset[0];
            v2[1] = look_offset[1];
            v2[2] = look_offset[2];
            v2[3] = 0.0f;
            func_0038D000(v2, v2, D_L01_001E2DC0 + *(s32 *)(camera + 0x94) * 0x460);
            vec_add_ba(v3, target_moby + 0x10, v2);
            vec_sub_ab(v1, v3, camera + 0x30);
        } else {
            char *h;
            d = (travelled / *(f32 *)(motion + 8)) * *(f32 *)(motion + 0xC);
            h = D_L01_0021F6C0[*(s32 *)(record + 0x24)];
            ia = 0;
            ib = 0.0f;
            func_L01_00476498(h, v2, &ia, &ib, 0, d);
            vec_sub_ab(v1, v2, camera + 0x30);
        }
        func_0038CE20(v2, D_001A4EC0, -1.0f);
        func_0038CF68(camera, v1, 1.0f);
        func_0038CE90(camera + 0x10, camera, v2);
        func_0038CF68(camera + 0x10, camera + 0x10, 1.0f);
        func_0038CE90(camera + 0x20, camera + 0x10, camera);
    }
    if (record[0x45] != 0) {
        func_L01_00404AD8(func_L01_003ECB58, 0);
    }
    if (*(s32 *)(record + 0x5C) != -1) {
        char *target = D_L01_001E001C + (*(s32 *)(record + 0x5C) << 8);
        s32 (**cb)(void *) = func_L01_0043B568(*(s16 *)(target + 0xAA), 0, 4);
        if (cb != 0) {
            (*cb)(target);
        }
    }
}
/* localdecomp:end func_L01_003ED1F8 */

/* localdecomp:start func_L01_003EDC90 */
extern s32 func_L01_003ECA48(u8 *m);
extern char *D_L01_001DF804;
extern s32 D_001A71AC[];
extern s32 D_001A71A4[];
/* Activation condition of the path flythrough camera: -1 once finished, 1 while already started
   and not yet current, otherwise 1 only if it does not lose to the current camera's priority,
   its trigger holds and the hero's state and state type match the record. */
s32 func_L01_003EDC90(Obj_003EBD50 *camera, Obj_003EBD50 *current_camera) {
    Info_003EBD50 *record;
    record = (*(Ent_003EBD50 * *)&D_L01_001DF804)[camera->record_index].info;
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
    if (((s32 (*)(Obj_003EBD50 *))func_L01_003ECA48)(camera) == 0) {
        return 0;
    }
    if (record->hero_state_type >= 0 && D_001A71AC[0] != record->hero_state_type) {
        return 0;
    }
    if (record->hero_state >= 0 && D_001A71A4[0] != record->hero_state) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L01_003EDC90 */

/* localdecomp:start func_L01_003EDD80 */
/* from rac2-decomp's func_001203C0, renamed */
void func_L01_003EDD80(void) {
}
/* localdecomp:end func_L01_003EDD80 */

/* localdecomp:start func_L01_003EDD88 */
extern Ent003EC730 D_L01_001E2A40[];
extern char *D_L01_001E0100;
extern f32 func_0038CF38(void *, void *);

/* Returns 1 when the fixed-point camera should hold: the follow camera is current, the hero and
   the other conditions in the record allow it and he is inside its cuboid, cylinder or sphere.
   When he is outside all of them it sets the record's flag at +0x26. */
s32 func_L01_003EDD88(u8 *camera) {
    u8 *player_camera = (u8 *)&D_L01_001E2A40[*(s32 *)(camera + 0x94)];
    u8 *hero_data = player_camera + 0x150;
    u8 *follow_camera = *(u8 **)(player_camera + 0x50);
    u8 *follow_vars = *(u8 **)(follow_camera + 0x70);
    u8 *move = follow_vars + 0x180;
    u8 *rot = follow_vars + 0x1E0;
    u8 *record;
    u32 mode;
    s32 result;

    record = *(u8 **)(D_L01_001DF804 + *(s16 *)(camera + 0x84) * 32 + 28);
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
            if (*(s32 *)(hero_data + 0x100) == 0x66 && func_0038CF38(hero_data + 0x40,D_L01_001E0100 + *(s32 *)(record + 0xC) * 128 + 0x30) < 3.0f) return 1;
            if (func_00382380(hero_data + 0x40,*(s32 *)(record + 0xC), 0)) return 1;
        }
        if (*(s32 *)(record + 0x10) >= 0) {
            if (*(s32 *)(hero_data + 0x100) == 0x66 && func_0038CF38(hero_data + 0x40,D_L01_001E0100 + *(s32 *)(record + 0x10) * 128 + 0x30) < 3.0f) return 1;
            if (func_L01_0044BFC8(hero_data + 0x40,*(s32 *)(record + 0x10))) return 1;
        }
        if (*(s32 *)(record + 8) >= 0) {
            if (*(s32 *)(hero_data + 0x100) == 0x66 && func_0038CF38(hero_data + 0x40,D_L01_001E0100 + *(s32 *)(record + 8) * 128 + 0x30) < 3.0f) return 1;
            if (func_L01_0044C078(hero_data + 0x40,*(s32 *)(record + 8))) return 1;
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

extern Ent_H003EDFF0 D_L01_001E2A40_003EDFF0[];
extern Row_H003EDFF0 *D_L01_001DF804_003EDFF0;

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
} Info_003EDFF0;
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
extern u8 *D_001D52FC;
extern s32 D_L01_001DFB48_003EDFF0;
extern Tbl_003EDFF0 *D_L01_001DF804_003EDFF0_gp __attribute__((section(".sdata")));
extern u8 D_001A4BE0_003EDFF0[];
extern u8 D_001A4C00_003EDFF0[];
extern u8 D_001A6120_003EDFF0[];
extern void func_L01_00412FE0(void *, void *, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L01_003EDD88(u8 *);
extern s32 func_L01_003E8B28(u8 *);
extern s32 func_L01_003E8AD8(u8 *);
extern s32 func_003A3BB8(s32, s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern void func_L01_003E8BD0(s32, s32, f32, f32);
extern void func_L01_003E8E70(s32);
extern void func_L01_003E8C28(s32, f32, f32);
extern void func_L01_003E8C70(s32, s32, f32, f32);
extern void func_L01_003E8D48(s32, f32);
extern void func_L01_003E8D80(s32, s32);
extern void func_L01_003E8CE0(s32, f32, f32, f32);

/* Holds the camera at the fixed point of its record and sets the follow camera's distance,
   height, look height and yaw from the hero's position. It lets go when the hero leaves the
   volume or asks for the first-person view. */
void func_L01_003EDFF0(u8 *camera)
{
    u8 *player_camera = (u8 *)((s32)D_L01_001E2A40_003EDFF0 + *(s32 *)(camera + 0x94) * 0x460);
    Info_003EDFF0 *record = (Info_003EDFF0 *)D_L01_001DF804_003EDFF0[*(s16 *)(camera + 0x84)].info;
    u8 *hero_data = player_camera + 0x150;
    s32 frames_held;
    V4_003EDFF0 v0;
    V4_003EDFF0 to_point;
    V4_003EDFF0 along_up;
    V4_003EDFF0 across_up;
    Q_003EDFF0 q1, q2, q3;

    if (!func_L01_003EDD88(camera)) {
        u8 *p;
        u8 *c;

        if (record->x20 != 0) {
            record->x26 = 1;
        }
        record->x20 = 0;
        func_L01_003E8AD8(camera);
        p = D_001A4C00_003EDFF0;
        c = p - 0x20;
        func_0038CF68(&v0, p, *(f32 *)(c + 0x16CC));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(v0));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(V4_003EDFF0 *)(c + 0x80)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
        __asm__("sqc2 %1, %0" : "=m"(v0) : "j"(q2));
        func_L01_00412FE0(p + 0x1520, &v0, *(f32 *)(c + 0x98), 0.0f);
        return;
    }
    if (func_L01_003E8B28(camera) <= 0) {
        if (record->x20 != 0) {
            record->x26 = 1;
        }
        record->x20 = 0;
        return;
    }
    if ((*(u32 *)(D_001D52FC + 0x1A0) & func_003A3BB8(4, 0)) && D_L01_001DFB48_003EDFF0 >= 11) {
        u8 *q;

        if (record->x20 != 0) {
            record->x26 = 1;
        }
        record->x20 = 0;
        func_L01_003E8AD8(camera);
        q = D_001A6120_003EDFF0;
        func_L01_00412FE0(q, q - 0x14C0, *(f32 *)(q - 0x14A8), 0.0f);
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
            Tbl_003EDFF0 *tbl = D_L01_001DF804_003EDFF0_gp;
            record->x2C = tbl[*(s16 *)(camera + 0x84)].x14;
            record->x30 = tbl[*(s16 *)(camera + 0x84)].x18;
        }
        bearing = func_0038D160(*(f32 *)(hero_data + 0x40) - ((Tbl_003EDFF0 *)D_L01_001DF804_003EDFF0)[*(s16 *)(camera + 0x84)].x0,
                            *(f32 *)(hero_data + 0x44) - ((Tbl_003EDFF0 *)D_L01_001DF804_003EDFF0)[*(s16 *)(camera + 0x84)].x4);
        if (func_0038DBA0(record->x30, bearing) > 0.034906585f) {
            record->x44 = func_0038DB00(record->x30, bearing);
        }
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(V4_003EDFF0 *)(hero_data + 0x40)));
        v0.x = ((Tbl_003EDFF0 *)D_L01_001DF804_003EDFF0)[*(s16 *)(camera + 0x84)].x0;
        v0.y = ((Tbl_003EDFF0 *)D_L01_001DF804_003EDFF0)[*(s16 *)(camera + 0x84)].x4;
        v0.z = ((Tbl_003EDFF0 *)D_L01_001DF804_003EDFF0)[*(s16 *)(camera + 0x84)].x8;
        v0.w = 0.0f;
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(v0));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(to_point) : "j"(q3));
        height_along_up = func_0038CE68(&to_point, (hero_data + 0x80));
        func_0038CE20(&along_up, (hero_data + 0x80), height_along_up);
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(to_point));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(along_up));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(across_up) : "j"(q3));
        record->x38 = func_0038CEA8(&across_up);
        record->x3C = -height_along_up;
        t = record->x2C;
        if (__builtin_fabsf(t) == 1.5707964f) {
            record->x40 = 0.0f;
        } else {
            f32 tn = func_0038D0B0(t) / func_0038D098(t);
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
        func_0038CE20(&along_up, (hero_data + 0x80), -*(f32 *)(s180 + 0x30));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(along_up));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(V4_003EDFF0 *)(hero_data + 0x40)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(V4_003EDFF0 *)(follow_vars + 0xB0)) : "j"(q3));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(V4_003EDFF0 *)(follow_vars + 0xB0)));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(v0));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(V4_003EDFF0 *)(follow_vars + 0x180)) : "j"(q3));
        *(V4_003EDFF0 *)(follow_vars + 0x190) = *(V4_003EDFF0 *)(follow_vars + 0x180);
        func_0038CE20(&along_up, (hero_data + 0x80), -*(f32 *)(s60 + 0xD0));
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
        func_L01_003E8BD0(*(s32 *)(camera + 0x94), 0, record->x38, 0.003f);
        func_L01_003E8E70(*(s32 *)(camera + 0x94));
    }
    if (record->x3C != 0.0f) {
        func_L01_003E8C28(*(s32 *)(camera + 0x94), record->x3C, 0.003f);
    }
    if (record->x40 != 0.0f) {
        func_L01_003E8C70(*(s32 *)(camera + 0x94), 0, record->x40, 0.005f);
    }
    if (record->x28 != 0.0f) {
        func_L01_003E8D48(*(s32 *)(camera + 0x94), record->x28 * 0.017453292f);
    }
    if (record->x24 == 0) {
        func_L01_003E8D80(*(s32 *)(camera + 0x94), 0);
    }
    if (record->x44 != 0.0f) {
        func_L01_003E8CE0(*(s32 *)(camera + 0x94), record->x44, 60.0f, 60.0f);
    }
    *(s32 *)(D_001A4BE0_003EDFF0 + 0x238) = 10;
}
/* localdecomp:end func_L01_003EDFF0 */

/* localdecomp:start func_L01_003EE568 */
extern char *D_L01_001DF804;
extern s32 D_L01_001D545C;
extern s32 D_L01_001D6694;
extern s32 func_L01_004BA800(void);
extern s32 func_L01_003EDD88(u8 *);
extern void func_L01_003EDFF0(u8 *);
/* Activation condition slot of the fixed-point camera (mode 0x17): runs the fixed camera while
   its record allows and always returns 0, so the mode never takes over. */
s32 func_L01_003EE568(u8 *camera) {
    u8 *record;
    record = *(u8 **)(D_L01_001DF804 + *(s16 *)(camera + 132) * 32 + 28);
    if (*(s16 *)(record + 38) != 0) {
        if (D_L01_001D545C != 28)
            return 0;
        if (func_L01_004BA800() != 0)
            *(s16 *)(record + 38) = 0;
        return 0;
    }
    if (D_L01_001D6694 != 0) {
        if (func_L01_003EDD88(camera) != 0) {
            *(s16 *)(record + 38) = 0;
            *(s32 *)(record + 32) = 0;
            return 0;
        }
    }
    if (D_L01_001D545C == 28 && func_L01_004BA800() != 0)
        return 0;
    func_L01_003EDFF0(camera);
    return 0;
}
/* localdecomp:end func_L01_003EE568 */

/* localdecomp:start func_L01_003EE638 */
/* from rac2-decomp's func_001203C0, renamed */
void func_L01_003EE638(void) {
}
/* localdecomp:end func_L01_003EE638 */

/* localdecomp:start func_L01_003EE640 */
/* from rac2-decomp's func_001203C0, renamed */
void func_L01_003EE640(void) {
}
/* localdecomp:end func_L01_003EE640 */

/* localdecomp:start func_L01_003EE648 */
/* from rac2-decomp's func_001203C0, renamed */
void func_L01_003EE648(void) {
}
/* localdecomp:end func_L01_003EE648 */

/* localdecomp:start func_L01_003EE650 */
extern char *D_L01_001DF804 __attribute__((section(".sdata")));

/* from rac2-decomp's func_L00_0042A500, renamed */
void func_L01_003EE650(int record_index)
{
    char *record = *(char **)(D_L01_001DF804 + record_index * 0x20 + 0x1C);
    *(short *)(record + 0x26) = 0;
    *(int *)(record + 0x20) = 0;
}
/* localdecomp:end func_L01_003EE650 */

/* localdecomp:start func_L01_003EE670 */


extern Ent003EC730 D_L01_001E2A40[];
extern void func_0038CC88(u8 *, void *, s32);

/* Init for the hero view camera (mode 0x20): takes the free-look camera's position and matrix
   and sets both blend rates to 0.075. */
void func_L01_003EE670(u8 *camera)
{
    Ent003EC730 *player_camera = &D_L01_001E2A40[*(s32 *)(camera + 148)];

    *(u128_t *)(camera + 48) = player_camera->look_position;
    func_0038CC88(camera, player_camera->look_matrix, 48);
    *(u16 *)(camera + 126) = 0;
    player_camera->b2A3 = 0;
    D_L01_001E2A40[*(s32 *)(camera + 148)].f2C8 = 0.075f;
    D_L01_001E2A40[*(s32 *)(camera + 148)].f2B8 = 0.075f;
}
/* localdecomp:end func_L01_003EE670 */

/* localdecomp:start func_L01_003EE708 */
extern u8 D_L01_001E2A40_003EE708[];
extern s32 D_L01_001D6694;
extern s32 D_001A4E18[];
/* Activation condition of the hero view camera (mode 0x20): 1 when that mode is requested, the
   current camera is the follow camera, the game is in normal play and the no-look timer has run
   out. */
s32 func_L01_003EE708(u8 *camera, u8 *current_camera) {
    u8 *player_camera;
    u8 *hero_data;
    player_camera = D_L01_001E2A40_003EE708 + *(s32 *)(camera + 148) * 1120;
    hero_data = player_camera + 336;
    if (D_L01_001D6694 == 0 && *(s32 *)(hero_data + 252) == 32 && *(s16 *)(current_camera + 134) == 0 && D_001A4E18[0] <= 0)
        return 1;
    return 0;
}
/* localdecomp:end func_L01_003EE708 */

/* localdecomp:start func_L01_003EE768 */
extern void func_0038CC88(u8 *, void *, s32);
extern Ent003EC730 D_L01_001E2A40[];

/* Per-frame update of the hero view camera (mode 0x20): copies the free-look camera's position
   and matrix. */
void func_L01_003EE768(M_3EC828 *camera) {
    E_3EC828 *player_camera = &((E_3EC828 *)&D_L01_001E2A40)[camera->w94];
    camera->q30 = player_camera->q230;
    ((void (*)(M_3EC828 *, u8 *, s32))func_0038CC88)(camera, player_camera->b200, 48);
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
extern Ent_003EE7B0 D_L01_001E2A40_003EE7B0[];
extern s32 D_L01_001D6694_003EE7B0;
extern s32 D_L01_001D6690_003EE7B0;
extern f32 D_L01_001DF728;
extern f32 D_L01_001DF72C;
/* Per-frame check of the hero view camera: once the request or game mode changes it ends the
   camera, restoring the blend rates, or for requests 4 and 0x51 handing over with ending state
   4. */
void func_L01_003EE7B0(Obj_003EE7B0 *camera) {
    Ent_003EE7B0 *player_camera;
    Sub_003EE7B0 *hero_data;
    player_camera = &D_L01_001E2A40_003EE7B0[camera->w94];
    hero_data = (Sub_003EE7B0 *)((u8 *)player_camera + 0x150);
    if (hero_data->xFC == camera->mode && D_L01_001D6694_003EE7B0 == 0 && (D_L01_001D6690_003EE7B0 == 0 || D_L01_001D6690_003EE7B0 == -2))
        return;
    if (hero_data->xFC != 4 && hero_data->xFC != 81) {
        player_camera->b2A3 = 0;
        camera->ending = 2;
        ((Ent_003EE7B0 *)((u8 *)D_L01_001E2A40_003EE7B0 + camera->w94 * 0x460))->f2C8 = D_L01_001DF72C;
        ((Ent_003EE7B0 *)((u8 *)D_L01_001E2A40_003EE7B0 + camera->w94 * 0x460))->f2B8 = D_L01_001DF728;
    } else {
        player_camera->f458 = 2;
        camera->ending = 4;
    }
}
/* localdecomp:end func_L01_003EE7B0 */

/* localdecomp:start func_L01_003EE880 */
extern u8 *D_L01_001DFB6C;
extern f32 func_0038CF00(void *, void *);
extern s32 func_0038CAD0(void *);
extern s32 func_00382468(s32);
extern s32 func_L01_004AAE90(s32, s32, void *, s32);
extern void func_003A4F28(s32);

/* Update of a spherical ambient sound: while the listener is within the radius (self+0xC) it
   plays the level sound, replaying it after a random delay; more than 1 unit outside, it stops
   it. */
void func_L01_003EE880(char *self) {
    int *pvars = *(int **)(self + 8);
    unsigned int flags;
    float distance;
    if (pvars[5] == 0) return;
    if (pvars[0] < 0) return;
    distance = func_0038CF00(D_L01_001E29C0, self + 0x40);
    if (distance < *(float *)(self + 0xc)) {
        char *slot;
        flags = 0;
        if (*(u8 *)(D_L01_001DFB6C + pvars[0] * 32 + 0x18)) flags |= 4;
        slot = (char *)D_001A30B0 + pvars[4] * 0x80;
        if (*(char **)(slot + 0x100) == self && *(u8 *)(slot + 0xD0)) return;
        if (func_0038CAD0(pvars + 3)) {
            pvars[4] = func_L01_004AAE90(pvars[0], flags, self, 0x400);
            if (pvars[2] > 0) pvars[3] = (int)((pvars[1] + func_00382468(pvars[2] - pvars[1])) * 50.0f);
        }
    } else if (*(float *)(self + 0xc) + 1.0f < distance) {
        char *slot;
        int index = pvars[4];
        if (index != -1) {
            slot = (char *)D_001A30B0 + index * 0x80;
            if (*(char **)(slot + 0x100) == self && *(u8 *)(slot + 0xD0)) func_003A4F28(index);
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

extern s32 D_L01_001DFB6C_003EEA08;
extern u8 D_001A30B0_003EEA08[];
extern u8 D_001A3190_003EEA08[];
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern s32 func_0038CAD0(void *);
extern s32 func_L01_004AAE90(s32, s32, void *, s32);
extern void func_003A4F28(s32);
extern s32 func_003A53E8(u32, s32);
extern s32 func_00382468(s32);

/* Update of a box-shaped ambient sound. Inside the box it plays the sound without position;
   outside, it plays it from the nearest point of the box, fading with distance, and near the
   walls it cross-fades between the two. */
void func_L01_003EEA08(u8 *self) {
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
    vec_sub_ba(&to_listener, D_L01_001E29C0, self + 0x40);
    to_listener.w = 0;
    inside = 1;
    func_0038D000(&local, &to_listener, self + 0x50);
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
    sound = (Ent_003EEA08 *)(pvars[0] * 32 + D_L01_001DFB6C_003EEA08);
    flags = 0;
    if (sound->f18) flags |= 4;
    if (inside == 1) {
        {
            s32 idx = pvars[4];
            u8 *slot;

            if (idx != -1) {
                slot = D_001A30B0_003EEA08 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) func_003A4F28(idx);
            }
        }
        pvars[4] = -1;
        {
            s32 idx = pvars[5];
            u8 *slot;

            if (idx == -1 || (slot = D_001A30B0_003EEA08 + (idx << 7), *(u8 **)(slot + 0x100) != self) || slot[0xD0] == 0) {
                if (func_0038CAD0(pvars + 3)) {
                    pvars[5] = func_L01_004AAE90(pvars[0], flags | 0x110, self, 0x400);
                    if (pvars[2] > 0) {
                        pvars[3] = (s32)((pvars[1] + func_00382468(pvars[2] - pvars[1])) * 50.0f);
                    }
                }
            } else {
                func_003A53E8(idx, sound->fC);
            }
        }
        return;
    }
    distance_ratio = 1.0f;
    func_0038D000(&local, &local, self + 0x10);
    vec_add_ba(&local, &local, self + 0x40);
    vec_sub_ab(&from_nearest, D_L01_001E29C0, &local);
    distance = func_0038CEA8(&from_nearest);
    if (sound->f4 < distance) {
        {
            s32 idx = pvars[4];
            u8 *slot;

            if (idx != -1) {
                slot = D_001A30B0_003EEA08 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) func_003A4F28(idx);
            }
        }
        pvars[4] = -1;
        {
            s32 idx = pvars[5];
            u8 *slot;

            if (idx != -1) {
                slot = D_001A30B0_003EEA08 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) func_003A4F28(idx);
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

            if (idx == -1 || (slot = D_001A30B0_003EEA08 + (idx << 7), *(u8 **)(slot + 0x100) != self) || slot[0xD0] == 0) {
                pvars[5] = func_L01_004AAE90(pvars[0], flags | 0x110, self, 0x400);
            }
        }
        func_003A53E8(pvars[5], inner_volume);
    } else {
        {
            s32 idx = pvars[5];
            u8 *slot;

            if (idx != -1) {
                slot = D_001A30B0_003EEA08 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) {
                    func_003A4F28(idx);
                    pvars[5] = -1;
                }
            }
        }
        outer_volume = sound->fC * (1.0f - distance_ratio);
    }
    {
        s32 idx = pvars[4];
        u8 *slot;

        if (idx == -1 || (slot = D_001A30B0_003EEA08 + (idx << 7), *(u8 **)(slot + 0x100) != self) || slot[0xD0] == 0) {
            if (outer_volume > 0) pvars[4] = func_L01_004AAE90(pvars[0], flags | 0x10, self, 0x400);
        }
    }
    if (pvars[4] != -1) {
        *(vu0_q *)(D_001A3190_003EEA08 + (pvars[4] << 7)) = *(vu0_q *)&local;
    }
    func_003A53E8(pvars[4], outer_volume);
}
/* localdecomp:end func_L01_003EEA08 */

/* localdecomp:start func_L01_003EEF30 */

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 wC;
    s32 w10;
} Sub_003EEF30;
typedef struct { f32 x, y, z; s32 w; } __attribute__((aligned(16))) V_003EEF30;

extern u8 D_001A30B0_003EEF30[];
extern void func_0038D000(void *, void *, void *);
extern f32 func_003824E0(f32, f32);

/* Update of a box that plays one-shot sounds: while the listener is inside and the slot is free,
   each time the timer runs out it plays the sound at a random point of the box. */
void func_L01_003EEF30(u8 *self) {
    V_003EEF30 to_listener;
    V_003EEF30 extent;
    V_003EEF30 local_listener;
    V_003EEF30 local_extent;
    V_003EEF30 point;
    vu0_q qa, listener_q, qv, qp;
    Sub_003EEF30 *pvars;
    f32 radius;
    u8 *slot;
    s32 sound_slot;

    { __asm__("lqc2 %0, %1" : "=j"(listener_q) : "m"(*(vu0_v4 *)D_L01_001E29C0)); }
    pvars = *(Sub_003EEF30 **)(self + 8);
    radius = *(f32 *)(self + 0xC);
    extent.x = radius;
    extent.y = radius;
    extent.z = radius;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(self + 0x40)));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(listener_q) : "j"(listener_q), "j"(qa));
    __asm__("sqc2 %1, %0" : "=m"(to_listener) : "j"(listener_q));
    to_listener.w = 0;
    func_0038D000(&local_listener, &to_listener, self + 0x50);
    func_0038D000(&local_extent, &extent, self + 0x50);
    if (fabs_asm(local_extent.x) + 1.0f >= fabs_asm(local_listener.x)
        && fabs_asm(local_extent.y) + 1.0f >= fabs_asm(local_listener.y)
        && fabs_asm(local_extent.z) + 1.0f >= fabs_asm(local_listener.z)) {
        slot = D_001A30B0_003EEF30 + (pvars->w10 << 7);
        if (*(u8 **)(slot + 0x100) == self && *(slot + 0xD0) != 0) {
            return;
        }
        if (func_0038CAD0(&pvars->wC) != 0) {
            sound_slot = func_L01_004AAE90(pvars->w0, 0, self, 0x400);
            pvars->w10 = sound_slot;
            if (sound_slot != -1) {
                point.x = func_003824E0(-1.0f, 1.0f);
                point.y = func_003824E0(-1.0f, 1.0f);
                point.z = func_003824E0(-1.0f, 1.0f);
                func_0038D000(&point, &point, self + 0x10);
                __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(*(vu0_v4 *)(self + 0x40)));
                __asm__("lqc2 %0, %1" : "=j"(qv) : "m"(point));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(qv) : "j"(qv), "j"(qp));
                __asm__("sqc2 %1, %0" : "=m"(point) : "j"(qv));
                *(vu0_q *)(D_001A30B0_003EEF30 + (pvars->w10 << 7) + 0xE0) = *(vu0_q *)&point;
            }
            if (pvars->w8 > 0) {
                pvars->wC = (s32)((f32)(pvars->w4 + func_00382468(pvars->w8 - pvars->w4)) * 50.0f);
            }
        } else {
            pvars->w10 = -1;
        }
    }
}
/* localdecomp:end func_L01_003EEF30 */

/* localdecomp:start func_L01_003EF140 */
#include "vu0.h"
extern s32 D_001D545C;
extern u8 D_001A4C60[];
extern void func_0038D000(void *, void *, void *);
extern void func_L01_004AB188(s32, s32, s32, s32, s32);
/* Update of a box that sets sound effect settings (probably reverb): inside it the depth ramps
   up across the box's first axis; on leaving it keeps full depth on the positive side and clears
   the settings on the other. Levels 0x15 and 0x30 apply them everywhere. */
void func_L01_003EF140(u8 *self) {
    f32 to_hero[4] __attribute__((aligned(16)));
    f32 local[4] __attribute__((aligned(16)));
    f32 hero_position[4] __attribute__((aligned(16)));
    u8 *pvars = *(u8 **)(self + 8);
    s32 scaled_depth, depth;
    f32 t;

    if (D_001D545C == 0x30 || D_001D545C == 0x15) {
        func_L01_004AB188(0, pvars[0], *(s32 *)(pvars + 4), pvars[1], pvars[2]);
        return;
    }
    *(vu0_q *)hero_position = *(vu0_q *)D_001A4C60;
    vec_sub_ab(to_hero, hero_position, self + 0x40);
    to_hero[3] = 0.0f;
    func_0038D000(local, to_hero, self + 0x50);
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
} Sub_003EF2D0;

typedef struct {
    u8 pad0[0xD0];
    u8 bD0;
    u8 padD1[0xF];
    vu0_v4 posE0;
    u8 padF0[0x10];
    void *p100;
} Slot_003EF2D0;

extern u8 D_L01_001E29C0_003EF2D0[];
extern u8 D_001A30B0_003EF2D0[];
extern s32 func_L01_004AAE90(s32, s32, void *, s32);
__asm__(".extern D_L01_001DF730, 4");
__asm__(".extern D_001D5324, 4");
extern f32 D_L01_001DF730 __attribute__((section(".sdata")));
extern f32 D_001D5324;
typedef struct {
    u8 pad0[0x148];
    f32 f148;
} G_003EF2D0;
extern G_003EF2D0 D_L01_001E2880;
extern void func_0038D890(void *, void *, void *, f32);
extern f32 func_L01_00451768(vu0_v4 *);
extern s32 func_003A53E8(u32, s32);

/* Update of a looping ambience: samples 20 points on a circle of radius 4 around the listener,
   sets the loop's volume from a smoothed share of the samples lying below a height at
   D_L01_001E2880+0x148, and keeps the sound at the listener. */
void func_L01_003EF2D0(u8 *self) {
    vu0_v4 sample;
    vu0_v4 offset;
    vu0_v4 axis;
    Sub_003EF2D0 *pvars;
    Slot_003EF2D0 *slot;
    Slot_003EF2D0 *cur;
    vu0_v4 *pos;
    vu0_q qp, qc;
    f32 coverage;
    f32 angle;

    pvars = *(Sub_003EF2D0 **)(self + 8);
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
        pos = (vu0_v4 *)D_L01_001E29C0_003EF2D0;
        func_0038D890(&sample, &offset, &axis, angle);
        __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(sample));
        __asm__("lqc2 %0, %1" : "=j"(qc) : "m"(*pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qc) : "j"(qc), "j"(qp));
        __asm__("sqc2 %1, %0" : "=m"(sample) : "j"(qc));
        if (func_L01_00451768(&sample) < D_L01_001E2880.f148) {
            coverage += 0.05f;
        }
        angle += 0.31415927f;
    } while (angle < 6.2831855f);
    if (D_L01_001DF730 < coverage) {
        D_L01_001DF730 = D_L01_001DF730 + D_001D5324 * 0.2f;
    } else {
        D_L01_001DF730 = D_L01_001DF730 - D_001D5324 * 0.75f;
    }
    if (1.0f < D_L01_001DF730) {
        D_L01_001DF730 = 1.0f;
    } else if (D_L01_001DF730 < 0.0f) {
        D_L01_001DF730 = 0.0f;
    }
    slot = (Slot_003EF2D0 *)(D_001A30B0_003EF2D0 + (pvars->w8 << 7));
    if (slot->p100 == self && slot->bD0 != 0) {
        func_003A53E8(pvars->w8, (s32)((pvars->f4 + D_L01_001DF730) / (pvars->f4 + 1.0f) * 1024.0f));
    }
    pos = &((Slot_003EF2D0 *)(D_001A30B0_003EF2D0 + (pvars->w8 << 7)))->posE0;
    *(vu0_q *)pos = *(vu0_q *)D_L01_001E29C0_003EF2D0;
    cur = (Slot_003EF2D0 *)(D_001A30B0_003EF2D0 + (pvars->w8 << 7));
    if (cur->p100 != self || cur->bD0 == 0) {
        pvars->w8 = func_L01_004AAE90(pvars->w0, 0x15, self, 0x400);
    }
}
/* localdecomp:end func_L01_003EF2D0 */

/* localdecomp:start func_L01_003EF560 */




extern u8 D_001A3190[];
extern s32 D_L01_001E2E90[];
extern s32 func_L01_004AAE90(s32, s32, void *, s32);
extern void func_003A4F28(s32);

/* Keeps a looping sound at the listener's position while the flag at D_L01_001E2E90 is set, and
   stops it when the flag clears. */
void func_L01_003EF560(Obj_003ED620 *self) {
    H_003ED620 *pvars = self->h;
    u8 *slot;
    s32 playing;

    if (pvars->f4 != -1) {
        *(s128_003ED620 *)(D_001A3190 + (pvars->f4 << 7)) = D_L01_001E29C0[0];
    }
    slot = (u8 *)&D_001A30B0[pvars->f4];
    playing = 0;
    if (*(void **)(slot + 256) == self) {
        playing = slot[208] != 0;
    }
    if (D_L01_001E2E90[0] != 0) {
        if (!playing) {
            pvars->f4 = func_L01_004AAE90(pvars->f0, 21, self, 1024);
        }
    } else if (playing) {
        func_003A4F28(pvars->f4);
        pvars->f4 = -1;
    }
}
/* localdecomp:end func_L01_003EF560 */

/* localdecomp:start func_L01_003EF628 */
extern u8 D_001A4C60[];
extern void func_0038D000(void *, void *, void *);
extern void func_L01_0045F1E8(s32, s32);
/* Update of a music trigger box: when the hero leaves it, requests one of two music tracks
   depending on the side of the first axis he left by. */
void func_L01_003EF628(u8 *self) {
    vu0_v4 to_hero;
    vu0_v4 local;
    s32 *pvars;
    pvars = *(s32 **)(self + 8);
    vec_sub_ab(&to_hero, D_001A4C60, self + 64);
    to_hero.w = 0;
    func_0038D000(&local, &to_hero, self + 80);
    if (fabs_asm(local.x) <= 1.0f && fabs_asm(local.y) <= 1.0f && fabs_asm(local.z) <= 1.0f) {
        pvars[2] = 1;
    } else if (pvars[2] != 0) {
        if (local.x < 0.0f)
            func_L01_0045F1E8(pvars[1], pvars[4]);
        else
            func_L01_0045F1E8(pvars[0], pvars[3]);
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

extern s32 D_L01_001DFB6C_003EF708;
extern u8 D_L01_001E29C0_003EF708[];
extern u8 D_001A30B0_003EF708[];
extern u8 D_001A3190_003EF708[];
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern s32 func_0038CAD0(void *);
extern s32 func_003A3CF0(void *, s32, f32, f32, f32);
extern s32 func_003A53E8(u32, s32);
extern s32 func_00382468(s32);

/* Update of a box sound whose volume follows distance: full inside the box, falling off with the
   distance from the box outside it, and stopped beyond the box's bounding radius. */
void func_L01_003EF708(u8 *self) {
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
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)D_L01_001E29C0_003EF708));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(self + 0x40)));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(to_listener) : "j"(qa));
    to_listener.w = 0;
    func_0038D000(&local, &to_listener, self + 0x50);
    func_0038D000(&local_extent, &extent, self + 0x50);
    extent_length = func_0038CEA8(&local_extent);
    listener_length = func_0038CEA8(&local);
    if (listener_length < extent_length) {
        flags = 0x10;
        if (fabs_asm(local.x) <= 1.0f && fabs_asm(local.y) <= 1.0f && fabs_asm(local.z) <= 1.0f) {
            volume = ((Ent_003EF708 *)D_L01_001DFB6C_003EF708)[pvars[0]].fC;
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
            nearest_length = func_0038CEA8(&local);
            volume = func_003A3CF0(&((Ent_003EF708 *)D_L01_001DFB6C_003EF708)[pvars[0]], 0, listener_length, nearest_length, extent_length);
        }
        if (((Ent_003EF708 *)D_L01_001DFB6C_003EF708)[pvars[0]].f18) {
            flags = 0x14;
        }
        slot = D_001A30B0_003EF708 + (pvars[4] << 7);
        if (*(u8 **)(slot + 0x100) != self || slot[0xD0] == 0) {
            if (func_0038CAD0(pvars + 3)) {
                pvars[4] = func_L01_004AAE90(pvars[0], flags, self, volume);
                if (pvars[2] > 0) {
                    pvars[3] = (s32)((pvars[1] + func_00382468(pvars[2] - pvars[1])) * 50.0f);
                }
            } else {
                pvars[4] = -1;
            }
        }
        if (pvars[4] != -1) {
            func_003A53E8(pvars[4], volume);
            func_0038D000(&to_listener, &local, self + 0x10);
            {
                vu0_q pa, pb, pr;

                __asm__("lqc2 %0, %1" : "=j"(pb) : "m"(*(vu0_v4 *)(self + 0x40)));
                __asm__("lqc2 %0, %1" : "=j"(pa) : "m"(to_listener));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(pr) : "j"(pa), "j"(pb));
                __asm__("sqc2 %1, %0" : "=m"(to_listener) : "j"(pr));
            }
            *(vu0_q *)(D_001A3190_003EF708 + (pvars[4] << 7)) = *(vu0_q *)&to_listener;
        }
    } else {
        s32 index = pvars[4];
        if (index != -1) {
            u8 *old_slot = D_001A30B0_003EF708 + (index << 7);
            if (*(u8 **)(old_slot + 0x100) == self && old_slot[0xD0]) {
                func_003A4F28(index);
            }
        }
        pvars[4] = -1;
    }
}
/* localdecomp:end func_L01_003EF708 */

/* localdecomp:start func_L01_003EFA80 */
/* Linear interpolation from a to b by t. */
f32 func_L01_003EFA80(f32 from, f32 to, f32 t) {
    return from * (1.0f - t) + to * t;
}
/* localdecomp:end func_L01_003EFA80 */

ASM_FUNC("asm/levels", func_L01_003EFAA0);

/* localdecomp:start func_L01_003EFB38 */
typedef struct {
    u32 x : 10;
    u32 y : 10;
    u32 z : 10;
} Dims_003EFB38;

typedef struct {
    Dims_003EFB38 d;
    u8 *data;
    u8 pad8[8];
} Grid_003EFB38;

typedef struct {
    u8 pad0[0x18];
    u8 f18;
    u8 pad19[7];
} Ent_003EFB38;

extern u8 D_001A30B0_003EFB38[];
extern Ent_003EFB38 *D_L01_001DFB6C_003EFB38;
extern Grid_003EFB38 *D_L01_001DFC8C;
extern vu0_v4 D_L01_001DF750 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DF750, 4");
extern f32 D_L01_001DF740;
__asm__(".extern D_L01_001DF740, 4");
extern void func_0038D000(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_L01_004AAE90(s32, s32, void *, s32);
extern s32 func_003A53E8(u32, s32);
extern f32 func_L01_003EFA80(f32, f32, f32);
extern f32 func_L01_003EFAA0(f32 *, f32, f32);

/* Update of a sound whose volume comes from a 3D grid of bytes spanning a box: while the
   listener is inside, it interpolates the eight surrounding cells and sets the volume, capped at
   0x400. */
void func_L01_003EFB38(u8 *self) {
    vu0_v4 to_listener;
    vu0_v4 local;
    f32 corners[4];
    vu0_v4 t;
    s32 *pvars;
    Grid_003EFB38 *grid;
    s32 flags;
    u8 *slot;
    s32 x, y, z;
    s32 x1, y1, z1;
    f32 fx, fy, fz;
    f32 near_layer, far_layer;
    s32 volume;

    pvars = *(s32 **)(self + 8);
    vec_sub_ab(&to_listener, D_L01_001E29C0, self + 0x40);
    to_listener.w = 0.0f;
    func_0038D000(&local, &to_listener, self + 0x50);
    flags = 0x19;
    if (fabs_asm(local.x) <= 1.0f && fabs_asm(local.y) <= 1.0f && fabs_asm(local.z) <= 1.0f) {
        if (D_L01_001DFB6C_003EFB38[pvars[1]].f18) flags = 0x1D;
        slot = D_001A30B0_003EFB38 + (pvars[5] << 7);
        if (*(u8 **)(slot + 0x100) != self || slot[0xD0] == 0) {
            pvars[5] = func_L01_004AAE90(pvars[1], flags, self, 0x400);
        }
        grid = &D_L01_001DFC8C[pvars[6]];
        func_0038CE20(&t, &local, 0.5f);
        vec_add_ab(&t, &t, &D_L01_001DF750);
        func_0038CE20(&local, &t, (f32)grid->d.x);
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
        near_layer = func_L01_003EFAA0(corners, fx, fy);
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
        far_layer = func_L01_003EFAA0(corners, fx, fy);
        volume = (s32)(func_L01_003EFA80(near_layer, far_layer, fz) * D_L01_001DF740);
        func_003A53E8(pvars[5], volume > 0x400 ? 0x400 : volume);
    }
}
/* localdecomp:end func_L01_003EFB38 */

/* localdecomp:start func_L01_003F0140 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003EE200;
extern u8 D_001A30B0_003F0140[];
extern void func_003A4F28(s32);

/* Update of a box-shaped looping sound: plays it while the listener is inside, retrying after a
   random delay, and stops it outside. */
void func_L01_003F0140(u8 *self) {
    s32 *pvars = *(s32 **)(self + 8);
    V4_003EE200 to_listener;
    V4_003EE200 local;
    s32 flags = 0x19;
    u8 *slot;

    vec_sub_ab(&to_listener, D_L01_001E29C0, self + 0x40);
    to_listener.w = 0.0f;
    func_0038D000(&local, &to_listener, self + 0x50);
    if (fabs_asm(local.x) <= 1.0f && fabs_asm(local.y) <= 1.0f && fabs_asm(local.z) <= 1.0f) {
        if (*(u8 *)(D_L01_001DFB6C + pvars[0] * 32 + 0x18)) flags |= 4;
        slot = D_001A30B0_003F0140 + (pvars[4] << 7);
        if (*(u8 **)(slot + 0x100) != self || !slot[0xD0]) {
            if (func_0038CAD0(pvars + 3)) {
                pvars[4] = func_L01_004AAE90(pvars[0], flags, self, 0x400);
                if (pvars[2] > 0) {
                    pvars[3] = (s32)((pvars[1] + func_00382468(pvars[2] - pvars[1])) * 50.0f);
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
            u8 *slot2 = D_001A30B0_003F0140 + (index << 7);
            if (*(u8 **)(slot2 + 0x100) == self && slot2[0xD0]) func_003A4F28(index);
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

typedef struct Sub_003F02D8 {
    s32 ids[4];
    s32 s10;
    s32 s14;
    s32 s18;
    s32 sA;
    s32 sB;
    s32 k;
    s32 pad28;
    s32 w2C;
} Sub_003F02D8;

extern s32 D_L01_001DFB6C_003F02D8;
extern u8 D_001A30B0_003F02D8[];
extern u8 D_001A3190_003F02D8[];
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern s32 func_0038CAD0(void *);
extern s32 func_L01_004AAE90(s32, s32, void *, s32);
extern void func_003A4F28(s32);
extern s32 func_003A53E8(u32, s32);
extern s32 func_00382468(s32);

/* Like the box ambient sound, but with four selectable sounds: when a switch is pending
   (pvars+0x2C) it stops both slots and changes to the new one before updating. */
void func_L01_003F02D8(u8 *self)
{
    Sub_003F02D8 *pvars = *(Sub_003F02D8 **)(self + 8);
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
                slot = D_001A30B0_003F02D8 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) func_003A4F28(idx);
            }
        }
        pvars->sA = -1;
        {
            s32 idx = pvars->sB;
            u8 *slot;

            if (idx != -1) {
                slot = D_001A30B0_003F02D8 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) func_003A4F28(idx);
            }
        }
        pvars->k = pvars->w2C;
        pvars->sB = -1;
        pvars->w2C = -1;
    }
    vec_sub_ba(&to_listener, D_L01_001E29C0, self + 0x40);
    to_listener.w = 0;
    inside = 1;
    func_0038D000(&local, &to_listener, self + 0x50);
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
    sound = (Ent_003F02D8 *)(pvars->ids[pvars->k] * 32 + D_L01_001DFB6C_003F02D8);
    flags = 0;
    if (sound->f18) flags |= 4;
    if (inside == 1) {
        {
            s32 idx = pvars->sA;
            u8 *slot;

            if (idx != -1) {
                slot = D_001A30B0_003F02D8 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) func_003A4F28(idx);
            }
        }
        pvars->sA = -1;
        {
            s32 idx = pvars->sB;
            u8 *slot;

            if (idx == -1 || (slot = D_001A30B0_003F02D8 + (idx << 7), *(u8 **)(slot + 0x100) != self) || slot[0xD0] == 0) {
                if (func_0038CAD0(&pvars->s18)) {
                    pvars->sB = func_L01_004AAE90(pvars->ids[pvars->k], flags | 0x110, self, 0x400);
                    if (pvars->s14 > 0) {
                        pvars->s18 = (s32)((pvars->s10 + func_00382468(pvars->s14 - pvars->s10)) * 50.0f);
                    }
                }
            }
        }
        return;
    }
    distance_ratio = 1.0f;
    func_0038D000(&local, &local, self + 0x10);
    vec_add_ba(&local, &local, self + 0x40);
    vec_sub_ab(&from_nearest, D_L01_001E29C0, &local);
    distance = func_0038CEA8(&from_nearest);
    if (sound->f4 < distance) {
        {
            s32 idx = pvars->sA;
            u8 *slot;

            if (idx != -1) {
                slot = D_001A30B0_003F02D8 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) func_003A4F28(idx);
            }
        }
        pvars->sA = -1;
        {
            s32 idx = pvars->sB;
            u8 *slot;

            if (idx != -1) {
                slot = D_001A30B0_003F02D8 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) func_003A4F28(idx);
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

            if (idx == -1 || (slot = D_001A30B0_003F02D8 + (idx << 7), *(u8 **)(slot + 0x100) != self) || slot[0xD0] == 0) {
                pvars->sB = func_L01_004AAE90(pvars->ids[pvars->k], flags | 0x110, self, 0x400);
            }
        }
        func_003A53E8(pvars->sB, inner_volume);
    } else {
        {
            s32 idx = pvars->sB;
            u8 *slot;

            if (idx != -1) {
                slot = D_001A30B0_003F02D8 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == self && slot[0xD0]) {
                    func_003A4F28(idx);
                    pvars->sB = -1;
                }
            }
        }
        outer_volume = sound->fC * (1.0f - distance_ratio);
    }
    {
        s32 idx = pvars->sA;
        u8 *slot;

        if (idx == -1 || (slot = D_001A30B0_003F02D8 + (idx << 7), *(u8 **)(slot + 0x100) != self) || slot[0xD0] == 0) {
            if (outer_volume > 0) pvars->sA = func_L01_004AAE90(pvars->ids[pvars->k], flags | 0x10, self, 0x400);
        }
    }
    if (pvars->sA != -1) {
        *(vu0_q *)(D_001A3190_003F02D8 + (pvars->sA << 7)) = *(vu0_q *)&local;
    }
    func_003A53E8(pvars->sA, outer_volume);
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
extern s32 D_001D4B90;
extern s32 D_001D4BA0;
extern s32 D_001D4C40;
extern u8 D_001D5470[8];
extern u16 D_001D54D2;
extern s32 D_001D54D0;
extern s32 D_001D4CF0_sda;
__asm__(".extern D_001D4CF0_sda, 4");
extern s32 D_001D545C;
extern u8 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 1");
extern u8 D_001D5570[8];
extern Obj1A4BE0_3F08C8 D_001A4BE0;
extern Obj16C580_3F08C8 D_0016C580;
extern Obj142660_3F08C8 D_00142660;
extern u8 D_001425C0[];
extern Row_3F08C8 D_L01_002C5600[];
extern s32 D_00143950[];
extern u8 D_001A9318[];
extern u8 D_00142724[];
extern unsigned long D_001D4AC0;
extern s32 D_L01_001D6694;
extern s32 D_L01_001D6694_003F08C8;
__asm__(".extern D_L01_001D6694_003F08C8, 4");
extern s32 D_L01_001D6690;
extern s32 D_L01_001D668C;
extern s32 D_L01_001D6698;
extern s32 D_L01_001DFB44;
extern f32 D_L01_001DFB4C;
extern s32 D_L01_001DFB54;
extern s32 D_L01_001DFB54_003F08C8;
__asm__(".extern D_L01_001DFB54_003F08C8, 4");
extern s32 D_L01_001DFB48;
extern s32 D_L01_001D6674;
extern s32 D_L01_001DF948;
extern s32 D_L01_001DF948_003F08C8;
__asm__(".extern D_L01_001DF948_003F08C8, 4");
extern u8 D_L01_001D672E;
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
extern s32 func_0012C908(s32);
extern void func_0013B620(void);
extern void func_0013CA20();
extern void func_L01_003F1188_003F08C8();
extern void func_L01_003F1218_003F08C8();
extern void func_L01_003F1478_003F08C8();
extern void func_L01_003F1600_003F08C8();
extern void func_L01_003F1680_003F08C8();
extern void func_L01_003F19B8_003F08C8();
extern void func_L01_003F1E68_003F08C8();
extern void func_L01_003F2000_003F08C8();
extern void func_L01_003F26E0_003F08C8();
extern void func_L01_003F5808_003F08C8();
extern void func_L01_004027B0_003F08C8();
extern void func_L01_00403B68_003F08C8();
extern void func_L01_00403B90_003F08C8();
extern void func_L01_00403BB8_003F08C8();
extern void func_L01_00403BE8_003F08C8();
extern void func_L01_00403C48_003F08C8();
extern void func_L01_00403C88_003F08C8();
extern void func_L01_00404D80_003F08C8();
extern void func_L01_004054F0_003F08C8();
extern void func_L01_00407950_003F08C8();
extern void func_L01_004152F8_003F08C8();
extern void func_L01_00415410_003F08C8();
extern void func_L01_00415788_003F08C8();
extern void func_L01_00416DC8_003F08C8();
extern s32 func_L01_00419F70_003F08C8();
extern void func_L01_0041BFE8_003F08C8();
extern void func_L01_00422548_003F08C8();
extern void func_L01_00423020_003F08C8();
extern void func_L01_00423040_003F08C8();
extern void func_L01_004255E0_003F08C8();
extern void func_L01_00425B18_003F08C8(s32);
extern void func_L01_00425D48_003F08C8();
extern void func_L01_00425E10_003F08C8();
extern void func_L01_00425FE0_003F08C8();
extern void func_L01_0042B4F8_003F08C8();
extern void func_L01_0042CBC0_003F08C8();
extern void func_L01_0042DB70_003F08C8();
extern void func_L01_004309D0_003F08C8();
extern void func_L01_00431E88_003F08C8();
extern void func_L01_004334D0_003F08C8();
extern void func_L01_004361E0_003F08C8();
extern void func_L01_00436740_003F08C8();
extern void func_L01_00437560_003F08C8();
extern void func_L01_0044CD60_003F08C8();
extern void func_L01_00451F60_003F08C8();
extern void func_L01_00459F60_003F08C8();
extern void func_L01_0045A550_003F08C8();
extern void func_L01_0045A590_003F08C8();
extern void func_L01_0045EEF0_003F08C8();
extern void func_L01_0045F328_003F08C8();
extern void func_L01_0045F360_003F08C8();
extern s32 func_L01_0045FDF0_003F08C8();
extern void func_L01_00461818_003F08C8();
extern void func_L01_004781D0_003F08C8();
extern void func_L01_00478608_003F08C8();
extern void func_L01_0047D148_003F08C8();
extern void func_L01_0047E738_003F08C8();
extern void func_L01_004AD9A0_003F08C8();
extern void func_L01_004AF178_003F08C8();
extern void func_L01_004B0298_003F08C8();
extern void func_L01_004B1020_003F08C8();
extern void func_L01_004B88B0_003F08C8();
extern void func_L01_004B8DC0_003F08C8();
extern void func_L01_004B8ED0_003F08C8();
extern void func_L01_004B96E8_003F08C8();
extern void func_L01_004BA278_003F08C8();
extern void func_L01_004BDF78_003F08C8();
extern void func_L01_004C0888_003F08C8();
extern void func_L01_004C5810_003F08C8();
extern void func_L01_004C5858_003F08C8();
extern void func_L01_004C58D8_003F08C8();
extern void func_L01_004C59F8_003F08C8();
extern void func_L01_004CA8C8_003F08C8();
extern void func_L01_004CA928_003F08C8();
/* The game loop for a loaded level: loads anything the player's equipment changed, resets the
   level's systems, then runs one frame per iteration according to the game mode until a level
   change is asked for, and shuts the level down. */
void func_L01_003F08C8(void) {
    s32 a;
    s32 b;
    s32 previous_mode;
    s32 level;
    s32 flag;
    s32 v;
    func_L01_003F1188_003F08C8();
    func_L01_004B1020_003F08C8();
    D_L01_001D6694 = 0;
    D_L01_001D6690 = -2;
    D_L01_001D668C = 0;
    D_L01_001DFB48 = 0;
    func_L01_00422548_003F08C8();
    if (D_001D4B60 != D_00142660.h40) {
        func_L01_004255E0_003F08C8(D_00142660.h40);
    }
    {
        s32 status = func_L01_00419F70_003F08C8();
        if (D_001D4B90 != status) {
            func_L01_00425B18_003F08C8(status);
        }
    }
    if (D_001D4BA0 != D_001D5470[5]) {
        func_L01_00425FE0_003F08C8(D_001D5470[5]);
    }
    v = D_001D54D2;
    if (D_0016C580.w30 != (v & 0x1F)) {
        func_L01_00425E10_003F08C8(v & 0x1F);
    }
    level = D_001D54D0 & 3;
    if (D_0016C580.w18 != level) {
        func_L01_00425D48_003F08C8(level);
    }
    if (D_L01_002C5600[D_001425C0[D_001A4BE0.w1228]].b0 == 0) {
        func_L01_0044CD60_003F08C8(9);
    }
    func_L01_0042B4F8_003F08C8(1, 0);
    func_L01_0042DB70_003F08C8();
    func_L01_0041BFE8_003F08C8();
    func_L01_00436740_003F08C8();
    func_L01_00478608_003F08C8();
    func_L01_003F2000_003F08C8();
    if (D_0016C580.h2C != 0) {
        func_L01_00404D80_003F08C8(8);
        D_0016C580.h2C = 0;
    }
    func_L01_003F1E68_003F08C8();
    D_0016C580.h2A = 1;
    if (D_0016C580.h28 != 0) {
        D_0016C580.h28 = 0;
    }
    level = D_001D545C;
    flag = 1;
    if (level == 1 || level >= 0x17 || level == 0xC || level == 0x12 || level == 0x14) {
        flag = 0;
    }
    if (D_001D5570[level] == 0) {
        if (level == 9 || level == 0xD) {
            flag = 0;
        }
    }
    if (level == 3) {
        if (D_001D5570[3] == 0 || (u32)(D_001D4CF0_sda - 0x1F) < 5) {
            flag = 0;
        }
    }
    if (flag != 0) {
        func_L01_0045A590_003F08C8(6, 1, 6, 0, 0);
    }
    D_0016C580.h26 = 0;
    D_001D52E8_sda = 0;
    if (D_001D545C < 0x25) {
        if (D_001D5570[D_001D545C] == 0) {
            D_001D5570[D_001D545C] = 1;
            func_L01_00437560_003F08C8();
        }
    }
    func_L01_00404D80_003F08C8(4);
    D_L01_001DF948_003F08C8 = 0;
    func_L01_0045EEF0_003F08C8(0, 1, 0x400);
    func_L01_0045F328_003F08C8(0);
    func_0013CA20();
    func_L01_0045FDF0_003F08C8(1);
    {
        Row_3F08C8 *r = &D_L01_002C5600[D_001425C0[D_001D4C40]];
        func_L01_0042CBC0_003F08C8(r->w10);
    }
    func_L01_0045FDF0_003F08C8(1);
    {
        Row_3F08C8 *r = &D_L01_002C5600[D_001425C0[D_00142660.w14]];
        func_L01_0042CBC0_003F08C8(r->w10);
    }
    func_L01_0045FDF0_003F08C8(1);
    func_L01_00459F60_003F08C8();
    if (D_L01_001D6694 == 0) {
        func_L01_0045F360_003F08C8();
    }
    while (D_L01_001D6674 == 0) {
        D_001D4AC0 += *(volatile u32 *)0x10000800;
        *(volatile u32 *)0x10000800 = 0;
        D_L01_001DFB54 = 0;
        a = 0;
        b = 0;
        previous_mode = D_L01_001D6694_003F08C8;
        func_L01_00407950_003F08C8();
        func_L01_004C58D8_003F08C8();
        func_L01_004C5858_003F08C8();
        func_L01_00415410_003F08C8();
        if (D_L01_001D6694 == 0 || D_L01_001D6694 == 2) {
            func_L01_00415788_003F08C8(1);
        } else {
            func_L01_00415788_003F08C8(1);
        }
        func_L01_004152F8_003F08C8();
        func_0013B620();
        v = D_L01_001D6694;
        switch (v) {
        case -1:
        case 0:
            switch (D_L01_001D6698) {
            case 0:
                D_001D52F4_sda = 0;
                D_001D52F0_sda = 0;
                func_L01_00461818_003F08C8();
                func_L01_004B8ED0_003F08C8();
                if (D_001D56C0_sda == 1) {
                    D_001D4AC0 += *(volatile u32 *)0x10000800;
                    *(volatile u32 *)0x10000800 = 0;
                    func_L01_00461818_003F08C8();
                    func_L01_004B8ED0_003F08C8();
                }
                func_L01_00403B68_003F08C8();
                break;
            case 1:
            case 2:
            case 3:
                func_L01_003F19B8_003F08C8();
                break;
            }
            D_L01_001DFB48 = D_L01_001DFB48 + 1;
            break;
        case 8:
            func_L01_00461818_003F08C8();
            func_L01_004CA928_003F08C8();
            func_L01_004CA8C8_003F08C8();
            D_L01_001DFB48 = D_L01_001DFB48 + 1;
            break;
        case 14:
            func_L01_00461818_003F08C8();
            func_L01_004B8ED0_003F08C8();
            func_L01_00403B90_003F08C8();
            D_L01_001DFB48 = D_L01_001DFB48 + 1;
            break;
        case 18:
            func_L01_0047D148_003F08C8();
            D_L01_001DFB48 = D_L01_001DFB48 + 1;
            break;
        case 10:
        case 11:
        case 12:
        case 16:
            func_L01_00461818_003F08C8();
            func_L01_0045A590_003F08C8(0, 2, 0, 0, 0);
            D_L01_001DFB48 = D_L01_001DFB48 + 1;
            break;
        case 7:
            func_L01_00461818_003F08C8();
            func_L01_004B96E8_003F08C8();
            func_L01_00403C48_003F08C8();
            D_L01_001DFB48 = D_L01_001DFB48 + 1;
            break;
        case 17:
            if (D_L01_001DFB48 >= 0x1A2) {
                func_L01_00451F60_003F08C8(0x1DB2, 2, 0);
            }
            func_L01_004361E0_003F08C8();
            func_L01_004B8DC0_003F08C8();
            func_L01_003F5808_003F08C8();
            func_L01_00403B68_003F08C8();
            D_L01_001DFB48 = D_L01_001DFB48 + 1;
            break;
        case 1:
            func_L01_004B88B0_003F08C8();
            D_L01_001DFB48 = D_L01_001DFB48 + 1;
            break;
        case 2:
            func_L01_00461818_003F08C8();
            func_L01_004BA278_003F08C8();
            func_L01_00403BB8_003F08C8();
            func_L01_004054F0_003F08C8();
            D_L01_001DFB48 = D_L01_001DFB48 + 1;
            break;
        case 3:
            func_L01_00461818_003F08C8();
            func_L01_0047E738_003F08C8();
            func_L01_00403C88_003F08C8();
            D_L01_001DFB48 = D_L01_001DFB48 + 1;
            break;
        case 4:
            func_L01_00461818_003F08C8();
            func_L01_00416DC8_003F08C8();
            func_L01_00403BE8_003F08C8();
            D_L01_001DFB48 = D_L01_001DFB48 + 1;
            break;
        case 5:
            func_L01_00461818_003F08C8();
            func_L01_004BDF78_003F08C8();
            func_L01_004C0888_003F08C8();
            D_L01_001DFB48 = D_L01_001DFB48 + 1;
            break;
        case 6:
            func_L01_00461818_003F08C8();
            func_L01_004AD9A0_003F08C8();
            func_L01_004AF178_003F08C8();
            D_L01_001DFB48 = D_L01_001DFB48 + 1;
            break;
        case 9:
            func_L01_00461818_003F08C8();
            func_L01_00423020_003F08C8();
            func_L01_00423040_003F08C8();
            D_L01_001DFB48 = D_L01_001DFB48 + 1;
            break;
        case -2:
        case 13:
        case 15:
        case 19:
            D_L01_001DFB48 = D_L01_001DFB48 + 1;
            break;
        default:
            D_L01_001DFB48 = D_L01_001DFB48 + 1;
            break;
        }
        func_L01_0045A550_003F08C8();
        if (D_L01_001D6694 == 0) {
            func_L01_003F26E0_003F08C8();
        }
        func_L01_004334D0_003F08C8();
        func_L01_00431E88_003F08C8();
        func_L01_003F1218_003F08C8();
        func_L01_004C59F8_003F08C8(1);
        D_L01_001DFB4C = (f32)*(volatile u32 *)0x10000800 / (D_00143950[0] != 0 ? 11520.0f : 9600.0f);
        if (D_001A4BE0.b25F2 == 0 && D_L01_001DFB54_003F08C8 == 0) {
            if (D_L01_001D6694_003F08C8 == 0) {
                func_L01_003F1478_003F08C8();
                func_L01_004781D0_003F08C8();
            } else if (D_L01_001D6694_003F08C8 == 2) {
                func_L01_003F1600_003F08C8();
                func_L01_004781D0_003F08C8();
            } else {
                func_0012C908(0);
                D_001D56C0_sda = 0;
                D_001D56C4_sda = 0;
                D_L01_001DF948_003F08C8 = D_L01_001DF948 + 1;
                func_L01_004781D0_003F08C8();
            }
            if (D_L01_001D6694 != 3) {
                D_L01_001D672E = 0;
            }
        }
        func_L01_004027B0_003F08C8();
        if (D_L01_001D6694 == 0 && D_001A4BE0.b25F2 != 0) {
            a = 1;
            if (D_001A4BE0.b25F2 != 2) {
                b = a;
            }
        }
        if (a != 0) {
            func_L01_003F1680_003F08C8(b);
        } else {
            func_L01_00459F60_003F08C8();
            if (D_L01_001D6694 != previous_mode) {
                D_L01_001DFB48 = 0;
            }
            if (D_L01_001DFB54 != 0) {
                func_L01_004C5810_003F08C8();
            }
        }
    }
    func_L01_004309D0_003F08C8(D_001A9318 + (D_001D545C << 11));
    if (D_L01_001DFB44 != D_001D545C) {
        D_00142724[0] = D_001D545C_sda;
    }
    func_L01_004B0298_003F08C8();
}
/* localdecomp:end func_L01_003F08C8 */

/* localdecomp:start func_L01_003F1188 */
extern u8 D_L01_002A43C0[];
extern u8 D_L01_001DF780[];
extern void func_0038CBA0(void *, s32);
/* Zeroes the memory from D_L01_001DF780 up to D_L01_002A43C0, with the fast routine when both
   ends allow it. */
void func_L01_003F1188(void) {
    s32 length = D_L01_002A43C0 - D_L01_001DF780;
    if ((length & 0xF) == 0 && ((u32)D_L01_001DF780 & 0xF) == 0) {
        func_0038CBA0(D_L01_001DF780, length);
    } else {
        s32 i;
        for (i = 0; i < D_L01_002A43C0 - D_L01_001DF780; i++) {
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
} S_003F1218;
typedef struct {
    u8 pad0[0x120];
    u16 x120;
} T_003F1218;
extern S_003F1218 D_00142430;
extern T_003F1218 D_001A7E18;
extern s32 D_001D4CE8;
extern s32 D_001D4CEC;
extern s32 D_L01_001D6694_003F1218;
extern s32 D_L01_001DF948_003F1218;
extern s32 D_L01_001DF780_003F1218;
extern s32 func_003A0EC0(s32, s32, s32, s32, s32);
extern void func_00389240(s32);
extern void func_003A9440(s32, unsigned long);
extern s32 func_00396968(s32, s32);
extern void func_00396C60(s32, s32, s32, s32, s32, s32);
extern unsigned long func_00396A38(s32);
extern void func_00397638(f32, f32, f32, f32, f32, s32, s32, unsigned long);
extern void func_00389370(void);

/* While a request in D_00142430 (states 15 and 16, probably a memory card save) is active, shows
   help message 12 once and draws a rotating icon; confirming or cancelling it changes the game
   mode. */
void func_L01_003F1218(void) {
    s32 previous_state;
    s32 steps_per_turn;
    f32 angle;

    if (!((u32)(D_00142430.x15C - 15) < 2 || D_00142430.x164 == 15 || D_L01_001DF780_003F1218 != 0)) {
        return;
    }
    if (D_00142430.x16C != 0 || D_00142430.x10 != 0) {
        D_00142430.x17C = 0;
        D_001D4CE8 = 0x18;
        D_001D4CEC = 0x40;
        D_L01_001DF780_003F1218 = 0;
        if (D_L01_001D6694_003F1218 == 0) {
            func_003A0EC0(4, 1, 1, 0, 0);
        } else {
            func_003A0EC0(4, 2, 1, 0, 0);
        }
        return;
    }
    previous_state = D_L01_001DF780_003F1218;
    if (previous_state == -1) {
        if (D_L01_001D6694_003F1218 != 0) {
            return;
        }
        if (D_001A7E18.x120 == 0) {
            D_001A7E18.x120 = 1;
        }
        D_L01_001DF780_003F1218 = 0;
        return;
    }
    if (D_L01_001D6694_003F1218 == 0 && D_001A7E18.x120 == 0) {
        func_003A0EC0(4, 1, 2, 0, 0);
        D_L01_001DF780_003F1218 = -1;
        return;
    }
    if ((u32)(D_00142430.x15C - 15) < 2 || D_00142430.x164 == 15) {
        D_L01_001DF780_003F1218 = 25;
    } else {
        D_L01_001DF780_003F1218 = previous_state - 1;
    }
    func_00389240(0);
    steps_per_turn = 55;
    func_003A9440(0x47, 0x2004B);
    func_00396C60(func_00396968(0x755D, 0), 0x1A9, 0xFA, 0x40, 0x40, 0x80);
    angle = (f32)(D_L01_001DF948_003F1218 % steps_per_turn) * -6.28318548f / (f32)steps_per_turn;
    func_00397638(7312.0f, 4512.0f, 272.0f, 272.0f, angle, 0x40, 0x40, func_00396A38(func_00396968(0x755D, 1)));
    func_00389370();
    if (D_001D4CE8 == 3) {
        D_L01_001DF780_003F1218 = 0;
    }
}
/* localdecomp:end func_L01_003F1218 */

/* localdecomp:start func_L01_003F1478 */
/* Timer count read as a volatile hardware register. */
extern s32 D_00143950[];
extern s32 D_001D56C0_sda;
extern s32 D_001D56C4_sda;
__asm__(".extern D_001D56C0_sda, 4");
__asm__(".extern D_001D56C4_sda, 4");
extern s32 D_L01_001DF948;
extern s32 D_L01_001D6694;
extern s8 D_L01_001E6DE1[];
extern void func_L01_00461818(void);
extern void func_L01_004B8ED0(void);
extern void func_L01_004BA278(void);
extern void func_L01_003F26E0(void);
extern s32 func_0012C908(s32);

/* Ends a frame of normal play with frame pacing: watches the EE timer for overruns and moves
   through four pacing states that decide whether to wait for vertical sync and whether to draw
   an extra frame. */
void func_L01_003F1478(void) {
    s32 timer = *(volatile s32 *)0x10000800;
    s32 limit = 0x2580;
    if (D_00143950[0] != 0) {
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
        func_0012C908(0);
        D_L01_001DF948++;
    } else if (D_001D56C0_sda == 1) {
        D_L01_001DF948++;
    } else if (D_001D56C0_sda == 2) {
        if (limit < timer) {
            D_001D56C4_sda = 0;
        }
        if (D_L01_001D6694 == 0) {
            func_L01_00461818();
            func_L01_004B8ED0();
        } else if (D_L01_001D6694 == 2) {
            if (D_L01_001E6DE1[0] == 0) {
                func_L01_00461818();
                func_L01_004BA278();
            }
        }
        func_L01_003F26E0();
        func_0012C908(0);
        D_L01_001DF948++;
    } else if (D_001D56C0_sda == 3) {
        func_0012C908(0);
        func_0012C908(0);
        D_L01_001DF948++;
    }
}
/* localdecomp:end func_L01_003F1478 */

/* localdecomp:start func_L01_003F1600 */
extern s32 D_00143950[];
extern s8 D_L01_001E6DE1[];
extern s32 D_L01_001DF948;
extern void func_L01_00461818(void);
extern void func_L01_004BA278(void);
extern void func_L01_003F26E0(void);
extern s32 func_0012C908(s32);

/* Ends a frame in game mode 2: draws an extra frame if the frame ran over its time budget, then
   waits for vertical sync. */
s32 func_L01_003F1600(void) {
    s32 limit = 9600;
    s32 result;

    if (D_00143950[0] != 0) {
        limit = 11520;
    }
    if (limit < *(volatile s32 *)0x10000800 && D_L01_001E6DE1[0] == 0) {
        func_L01_00461818();
        func_L01_004BA278();
    }
    func_L01_003F26E0();
    result = func_0012C908(0);
    D_L01_001DF948++;
    return result;
}
/* localdecomp:end func_L01_003F1600 */

/* localdecomp:start func_L01_003F1680 */
extern void func_L01_003F1E68(void *a, s32 b, void *c);
extern G_3EF740 D_L01_00237800;
extern s16 D_001CD018[];
extern u8 D_L01_001D667B;
extern void func_003A9108(void);
extern void func_0013CA28(void);
extern void func_0013B620(void);
extern void func_003A5430(void);
extern void func_003A1C28(void);
extern void func_L01_0041A6E0(void);
extern void func_L01_0042B4F8(s32, s32);
extern void func_L01_00430110(s32);
extern void func_L01_0045A720(s32);
extern void func_003A1930(s32, s32, s32);
extern void func_L01_0041BFE8(void);
extern void func_L01_00478608(void);
/* Reloads the level's core data and restarts, restoring from the checkpoint record when it is
   valid. */
void func_L01_003F1680(s32 option) {
    s32 n;
    func_003A9108();
    func_0013CA28();
    func_0013B620();
    func_003A5430();
    func_003A1C28();
    n = D_001CD018[0];
    if (D_L01_00237800.x0 != 0) {
        n = D_L01_00237800.xC64;
    }
    func_L01_0041A6E0();
    func_L01_0042B4F8(0, option);
    func_L01_00430110(0);
    func_L01_0045A720(0);
    func_003A1930(n, 1, 1024);
    func_L01_0041BFE8();
    func_L01_00478608();
    ((void (*)(void))func_L01_003F1E68)();
    D_L01_001D667B = 0;
}
/* localdecomp:end func_L01_003F1680 */

/* localdecomp:start func_L01_003F1740 */
extern void func_L01_003F5748(s32);

/* Split-screen setup callback for view 0: calls func_L01_003F5748(0), which probably selects
   that player's camera. */
void func_L01_003F1740(void) {
    func_L01_003F5748(0);
}
/* localdecomp:end func_L01_003F1740 */

/* localdecomp:start func_L01_003F1760 */
extern void func_L01_003F5748_003F1760(s32);

/* Split-screen setup callback for view 1: calls func_L01_003F5748(1), which probably selects
   that player's camera. */
void func_L01_003F1760(void) {
    func_L01_003F5748_003F1760(1);
}
/* localdecomp:end func_L01_003F1760 */

/* localdecomp:start func_L01_003F1780 */
extern void func_00384CC8();
/* Split-screen setup callback for view 2: makes player 2's camera the view. */
void func_L01_003F1780(void) {
    ((s32 * (*)(s32))func_00384CC8)(2);
}
/* localdecomp:end func_L01_003F1780 */

/* localdecomp:start func_L01_003F17A0 */
extern void func_00384CC8();
/* Split-screen setup callback for view 3: makes player 3's camera the view. */
void func_L01_003F17A0(void) {
    func_00384CC8(3);
}
/* localdecomp:end func_L01_003F17A0 */

/* localdecomp:start func_L01_003F17C0 */
extern f32 D_L01_001DF788[2];

/* Writes the indices of the four values at D_L01_001DF788 to out in ascending order, overwriting
   each value with 1000000 as it is taken. */
void func_L01_003F17C0(void *a0, s32 *order) {
    s32 i;
    f32 big = 1000000.0f;
    for (i = 0; i < 4; i++) {
        f32 best = big;
        s32 best_index = -1;
        s32 j;
        for (j = 0; j < 4; j++) {
            if (D_L01_001DF788[j] < best) {
                best = D_L01_001DF788[j];
                best_index = j;
            }
        }
        order[i] = best_index;
        D_L01_001DF788[best_index] = big;
    }
}
/* localdecomp:end func_L01_003F17C0 */

/* localdecomp:start func_L01_003F1850 */
extern s32 D_001D52F0;
extern void (*D_L01_001DF9C0_003F1850[])(void);
extern void (*D_L01_001DF9D0_003F1850[])(void);
extern s32 D_L01_001E0054_003F1850;
extern s32 D_00143950[];
extern f32 D_L01_001DFB50_003F1850;
extern f32 D_L01_001DF788_003F1850[2];
extern void func_L01_00403168_003F1850(s32);
extern void func_L01_00403440_003F1850(s32);
extern void func_L01_004C59F8_003F1850(s32);
extern void func_L01_004C58D8_003F1850(void);
extern void func_L01_004C5858_003F1850(void);

/* Draws one split-screen view: runs its setup callback, sets its screen area, renders it,
   records how much of the frame's time budget is left for it and runs its finish callback. */
void func_L01_003F1850(s32 view, s32 layout, s32 keep_flag, s32 skip_flush) {
    f32 now;
    f32 elapsed;

    D_001D52F0 = view;
    if (D_L01_001DF9C0_003F1850[view] != 0) {
        D_L01_001DF9C0_003F1850[view]();
    }
    func_L01_00403168_003F1850(layout);
    if (keep_flag == 0) {
        D_L01_001E0054_003F1850 = 1;
    }
    now = *(volatile u32 *)0x10000800;
    elapsed = now / (D_00143950[0] != 0 ? 11520.0f : 9600.0f);
    func_L01_00403440_003F1850(view);
    D_L01_001DF788_003F1850[view] = D_L01_001DFB50_003F1850 - elapsed;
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
extern void func_L01_003F1740_003F19B8(void);
extern void func_L01_003F1760_003F19B8(void);
extern void func_L01_003F1780_003F19B8(void);
extern void func_L01_003F17A0_003F19B8(void);
extern void func_L01_003F17C0_003F19B8(s32, s32 *);
extern void func_L01_003F1850_003F19B8(s32, s32, s32, s32);
extern void func_L01_003F19B0_003F19B8(void);
extern void func_L01_003F6F10_003F19B8(s32);
extern void func_L01_00403168_003F19B8(s32);
extern void func_L01_00407950_003F19B8(void);
extern void func_L01_0045A550_003F19B8(void);
extern void func_L01_00459F60_003F19B8(void);
extern void func_003A92F0(s32);
extern void func_003A9108(void);
extern void func_0013B620(void);
extern void func_0038E138(void);
extern void func_00387F68(void);
extern void func_003A9440(s32, unsigned long);
extern void func_0038AF30(s32, s32, s32, s32, unsigned long);
extern void func_00389240(s32);
extern s32 func_003A0EA8(s32);
extern void func_003B3158(s32);
extern void func_00389370(void);
extern void func_003A91D0(void);
extern void func_003A9150(void);
extern void func_003923D0(void);
extern void func_00392748(s32);
extern void func_003922B8(void);
extern s32 func_0012C908(s32);
extern s32 D_L01_001D6694;
extern s32 D_L01_001D6698;
extern s32 D_001D52F4;
extern s32 D_L01_001DF944;
extern s32 D_L01_001DF948;
extern s32 D_L01_001DFB48;
extern unsigned long D_001D4AC0;
typedef struct {
    s32 w;
    s32 h;
} Screen_003F19B8;
extern Screen_003F19B8 D_001D4BC0;
extern s32 D_00143950[];

/* The split-screen frame loop: each frame draws two, three or four views in the order of their
   remaining time, draws the black dividers and waits for vertical sync, until split screen or
   normal play ends. */
void func_L01_003F19B8(void) {
    s32 order[8];
    s32 timer;

    D_L01_001DF9C0_003F19B8[0] = func_L01_003F1740_003F19B8;
    D_L01_001DF9C0_003F19B8[1] = func_L01_003F1760_003F19B8;
    D_L01_001DF9C0_003F19B8[2] = func_L01_003F1780_003F19B8;
    D_L01_001DF9C0_003F19B8[3] = func_L01_003F17A0_003F19B8;
    D_L01_001DF9D0_003F19B8[0] = 0;
    D_L01_001DF9D0_003F19B8[1] = 0;
    D_L01_001DF9D0_003F19B8[2] = 0;
    D_L01_001DF9D0_003F19B8[3] = 0;
    func_003A92F0(1);
    func_003A9108();
    while (D_L01_001D6694 == 0 && D_L01_001D6698 != 0) {
        D_001D4AC0 += *(volatile u32 *)0x10000800;
        *(volatile u32 *)0x10000800 = 0;
        D_001D52F4 = 1;
        func_0013B620();
        func_L01_00407950_003F19B8();
        D_L01_001DF944 = 0xBF;
        switch (D_L01_001D6698) {
        case 1:
            func_L01_003F17C0_003F19B8(2, &order[0]);
            func_L01_003F1850_003F19B8(order[0], order[0] + 1, 1, 0);
            func_0038E138();
            func_L01_003F1850_003F19B8(order[1], order[1] + 1, 0, 1);
            break;
        case 2:
            func_L01_003F17C0_003F19B8(3, &order[4]);
            func_L01_003F1850_003F19B8(order[4], order[4] + 3, 1, 0);
            func_0038E138();
            func_L01_003F1850_003F19B8(order[5], order[5] + 3, 0, 0);
            func_0038E138();
            func_L01_003F1850_003F19B8(order[6], order[6] + 3, 0, 1);
            break;
        case 3:
        default:
            func_L01_003F17C0_003F19B8(4, &order[0]);
            func_L01_003F1850_003F19B8(order[0], order[0] + 6, 1, 0);
            func_0038E138();
            func_L01_003F1850_003F19B8(order[1], order[1] + 6, 0, 0);
            func_0038E138();
            func_L01_003F1850_003F19B8(order[2], order[2] + 6, 0, 0);
            func_0038E138();
            func_L01_003F1850_003F19B8(order[3], order[3] + 6, 0, 1);
            break;
        }
        func_L01_003F6F10_003F19B8(0);
        func_L01_00403168_003F19B8(0);
        func_00387F68();
        func_003A9440(0x47, 0x33001);
        if (D_L01_001D6698 == 1) {
            func_0038AF30(0, D_001D4BC0.h >> 1, 0x155, 0x200, 0x80000000UL);
            func_0038AF30(D_001D4BC0.h >> 1, D_001D4BC0.h, 0, 0xAA, 0x80000000UL);
            func_0038AF30((D_001D4BC0.h >> 1) - 1, D_001D4BC0.h >> 1, 0, 0x200, 0x80000000UL);
        } else if (D_L01_001D6698 == 2) {
            func_0038AF30(D_001D4BC0.h >> 1, D_001D4BC0.h, 0x100, 0x200, 0x80000000UL);
            func_0038AF30(0, D_001D4BC0.h, 0xFF, 0x100, 0x80000000UL);
            func_0038AF30((D_001D4BC0.h >> 1) - 1, D_001D4BC0.h >> 1, 0, 0x200, 0x80000000UL);
        } else {
            func_0038AF30(0, D_001D4BC0.h, 0xFF, 0x100, 0x80000000UL);
            func_0038AF30((D_001D4BC0.h >> 1) - 1, D_001D4BC0.h >> 1, 0, 0x200, 0x80000000UL);
        }
        func_00389240(0);
        if (func_003A0EA8(3) == 0) {
            func_003A9440(0x47, 0x33001);
            func_0038E138();
            func_003B3158(4);
        }
        func_00389370();
        func_003A92F0(1);
        func_003A91D0();
        func_003A9150();
        func_L01_0045A550_003F19B8();
        func_L01_003F19B0_003F19B8();
        func_L01_003F6F10_003F19B8(0);
        {
            s32 limit = 0x2580;
            s32 c = D_00143950[0];
            timer = *(volatile s32 *)0x10000800;
            if (c != 0) {
                limit = 0x2D00;
            }
            if (timer < limit) {
                func_0012C908(0);
            }
        }
        func_L01_003F19B0_003F19B8();
        {
            s32 limit = 0x4B00;
            s32 c = D_00143950[0];
            timer = *(volatile s32 *)0x10000800;
            if (c != 0) {
                limit = 0x5A00;
            }
            if (limit < timer) {
                D_001D52F4 = 2;
                func_L01_003F6F10_003F19B8(0);
                func_L01_003F19B0_003F19B8();
            }
        }
        D_L01_001DFB48 += 1;
        func_L01_00459F60_003F19B8();
        func_003923D0();
        func_00392748(1);
        func_003922B8();
        func_003A92F0(1);
        func_0012C908(0);
        D_L01_001DF948 += 1;
        func_003A91D0();
        func_003A9150();
    }
}
/* localdecomp:end func_L01_003F19B8 */

/* localdecomp:start func_L01_003F1E68 */
extern void func_L01_0045E4B0();
extern s32 D_L01_001DFB40;

/* Runs the moby update loop with the given arguments and advances the frame counter. */
void func_L01_003F1E68(void *a, s32 b, void *c) {
    func_L01_0045E4B0(a, b, c);
    D_L01_001DFB40 += 1;
}
/* localdecomp:end func_L01_003F1E68 */

/* localdecomp:start func_L01_003F1E98 */
extern void func_0038CBC8(char *, s32);
extern char D_L01_001D5480[] __attribute__((section(".sdata")));
extern u8 D_L01_001D5477 __attribute__((section(".sdata")));
extern u8 D_L01_001D548F __attribute__((section(".sdata")));
extern u8 *D_L01_001E0ED4;
extern s32 D_L01_001E0EE0;

/* Optionally clears 19 bytes at D_L01_001D5480; if bytes D_L01_001D5477 and D_L01_001D548F
   differ, flips bit 3 of byte 0x1E in every 0x20-byte entry of the table at D_L01_001E0ED4. */
void func_L01_003F1E98(s32 clear) {
    s32 i;
    u8 *entry;
    if (clear != 0) {
        func_0038CBC8(D_L01_001D5480, 0x13);
    }
    if (D_L01_001D5477 != D_L01_001D548F) {
        entry = D_L01_001E0ED4;
        for (i = 0; i < D_L01_001E0EE0; i++) {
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
extern struct Rac2Native_5f824a0e369ccf7b_src_record *D_L01_002BF4A0[];
int func_L01_003F2058();

/* from rac2-decomp's func_L00_002D6900, renamed */
int func_L01_003F1F20(unsigned int pattern_id)
{
    if (pattern_id < 0x62)
        return func_L01_003F2058(D_L01_002BF4A0[pattern_id]);
    return -1;
}
/* localdecomp:end func_L01_003F1F20 */

/* localdecomp:start func_L01_003F1F60 */
extern u8 D_L01_001E2480_003F1F60[];

/* Stops all rumble for a pad (or the first one if null): clears the type byte of its eight
   steps. */
void func_L01_003F1F60(u8 *pad) {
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
    offset = (offset << 7) + (s32)D_L01_001E2480_003F1F60;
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
extern u8 D_L01_001E2480_003F1FC0[];

/* Returns whether rumble step a0 of the pad's record is in use. */
s32 func_L01_003F1FC0(s32 step_index, u8 *pad) {
    s32 pad_index;
    u8 *step;

    pad_index = 0;
    if (pad != 0) {
        pad_index = pad[0x54c] * 4 + pad[0x557];
    }
    step = D_L01_001E2480_003F1FC0 + (step_index * 16 + pad_index * 128);
    return *step != 0;
}
/* localdecomp:end func_L01_003F1FC0 */

/* localdecomp:start func_L01_003F2000 */
extern u8 D_L01_001E2480_003F2000[];

/* Clears the rumble steps of all eight pads. */
void func_L01_003F2000(void) {
    s32 i;
    s32 j;
    u8 *step;
    for (i = 0; i < 8; i++) {
        step = D_L01_001E2480_003F2000 + i * 128;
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
extern Tab_003F2058 D_L01_001E2480[];

/* Starts a rumble pattern on a pad: copies its steps (up to eight, ended by type 255) into free
   steps of the pad's record. Returns -1 if there is not room for all of them, 0 for a pad with
   no slot. */
int func_L01_003F2058(Rec_003F2058 *pattern, Ctx_003F2058 *pad)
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
        if (D_L01_001E2480[pad_index].r[i].wave == 0)
            j++;
    }

    if (j != step_count)
        return -1;

    for (j = 0; j < step_count; j++) {
        for (i = 0; i < 8 && D_L01_001E2480[pad_index].r[i].wave != 0; i++)
            ;
        if (i < 8) {
            D_L01_001E2480[pad_index].r[i].wave = pattern[j].wave;
            D_L01_001E2480[pad_index].r[i].sustained = pattern[j].sustained;
            D_L01_001E2480[pad_index].r[i].motor = pattern[j].motor;
            D_L01_001E2480[pad_index].r[i].scales = pattern[j].scales;
            D_L01_001E2480[pad_index].r[i].delay = pattern[j].delay;
            D_L01_001E2480[pad_index].r[i].frames_left = pattern[j].frames_left;
            D_L01_001E2480[pad_index].r[i].elapsed = pattern[j].elapsed;
            D_L01_001E2480[pad_index].r[i].rise_frames = pattern[j].rise_frames;
            D_L01_001E2480[pad_index].r[i].fall_frames = pattern[j].fall_frames;
            D_L01_001E2480[pad_index].r[i].range = pattern[j].range - pattern[j].base_level;
            D_L01_001E2480[pad_index].r[i].base_level = pattern[j].base_level;
            if (D_L01_001E2480[pad_index].r[i].rise_frames + D_L01_001E2480[pad_index].r[i].fall_frames == 0)
                D_L01_001E2480[pad_index].r[i].rise_frames++;
        }
    }
    return i;
}
/* localdecomp:end func_L01_003F2058 */

/* localdecomp:start func_L01_003F2278 */

/* Releases a pad's sustained rumble steps: clears their sustain flag and remaining time so they
   end. */
void func_L01_003F2278(s32 unused, void *pad) {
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
    step = (u8 *)D_L01_001E2480 + (pad_index << 7);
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
extern Tab_003F2058 D_L01_001E2480[];
extern f32 func_0038D098(f32);

/* Advances a pad's rumble steps one frame and writes the two motor levels to out: levels of
   additive steps are averaged per motor, then scaled by the average of the scaling steps (out of
   255). Returns the number of active steps. */
s32 func_L01_003F22D8(s32 *motors, Ctx_003F2058 *pad) {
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
        Rec_003F2058 *step;
        s32 phase;
        s32 level;

        step = &D_L01_001E2480[pad_index].r[i];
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
            f = func_0038D098(f);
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
typedef struct E_003F26E0 {
    u8 pad0[0x188];
    u8 f188;
    u8 f189;
    u8 pad1[0x558 - 0x18A];
    u8 f558;
    u8 pad2[0x5C0 - 0x559];
} E_003F26E0;
typedef struct R_003F26E0 {
    s32 v;
    u8 b;
} R_003F26E0;
extern E_003F26E0 D_001CD0C0[8];
extern u8 D_001439FE[];
__asm__(".extern D_L01_001D5FC8_003F26E0, 4");
extern s32 D_L01_001D5FC8_003F26E0;
extern s32 func_L01_003F22D8_003F26E0(R_003F26E0 *, E_003F26E0 *);

/* Updates the rumble of every pad in use (and whose byte at D_001439FE is set), pulsing the
   first motor in proportion to its level and setting the second one's level directly. */
void func_L01_003F26E0(void)
{
    s32 i;
    s32 *pulse_sum = &D_L01_001D5FC8_003F26E0;
    for (i = 0; i < 8; i++) {
        E_003F26E0 *pad = &D_001CD0C0[i];
        if (pad->f558 != 0) {
            R_003F26E0 levels;
            func_L01_003F22D8_003F26E0(&levels, pad);
            if (D_001439FE[i] != 0) {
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
