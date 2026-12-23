#include "common.h"

/* localdecomp:start func_L39_0057B060 */
typedef int u128_t __attribute__((mode(TI)));

typedef struct {
    u128_t pos;
    u128_t angles;
    u8 pad20[896 - 32];
    f32 forward[3];
    f32 pad38C;
    f32 left[3];
    f32 pad39C;
    f32 up[3];
    f32 pad3AC;
    f32 view_matrix[3][4];
    u128_t view_position;
    u8 pad3F0[1064 - 1008];
    f32 fov;
    u8 pad42C[1081 - 1068];
    u8 fov_easing;
    u8 pad43A[1120 - 1082];
} Cam_0057A0B8;

typedef struct {
    u128_t pos;
    u128_t angles;
    u8 rows[48];
} View_0057A0B8;

extern s32 *D_L39_00241120;
extern Cam_0057A0B8 D_L39_0024DE80[];
extern View_0057A0B8 D_L39_0024DE00;
extern f32 D_L39_0025D770[];
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern void func_0038CD28(void *, void *, s32);

/* Publishes a player's finished camera: sets the projection scale in split screen, builds the
   view matrix from the camera's rows and copies position, angles and rows to the shared view
   record. */
void func_L39_0057B060(s32 player)
{
    Cam_0057A0B8 *camera;
    f32 half_fov;

    if (*D_L39_00241120 >= 2) {
        if (D_L39_0024DE80[player].fov_easing == 1) {
            half_fov = D_L39_0024DE80[player].fov * 0.5f;
            D_L39_0025D770[0] = func_0038D0B0(half_fov) / func_0038D098(half_fov);
        } else {
            D_L39_0025D770[0] = 0.62f;
        }
    }
    camera = &D_L39_0024DE80[player];
    camera->view_matrix[0][0] = -camera->left[0];
    camera->view_matrix[1][0] = -camera->left[1];
    camera->view_matrix[2][0] = -camera->left[2];
    camera->view_matrix[0][1] = -camera->up[0];
    camera->view_matrix[1][1] = -camera->up[1];
    camera->view_matrix[2][1] = -camera->up[2];
    camera->view_matrix[0][2] = camera->forward[0];
    camera->view_matrix[1][2] = camera->forward[1];
    camera->view_matrix[2][2] = camera->forward[2];
    camera->view_position = camera->pos;
    D_L39_0024DE00.pos = camera->pos;
    D_L39_0024DE00.angles = D_L39_0024DE80[player].angles;
    func_0038CD28(D_L39_0024DE00.rows, D_L39_0024DE80[player].forward, 48);
}
/* localdecomp:end func_L39_0057B060 */

/* localdecomp:start func_L39_0057B1C0 */
#include "vu0.h"
typedef struct { u8 p0[0x20]; u8 state; u8 p21[3]; void *f24; u8 p28[0x98 - 0x28]; s32 collision; } P_0057B1C0;
typedef struct { u128_t forward, left, up, position; } Src_0057B1C0;
typedef struct {
    u128_t pos;
    u8 p10[0x50 - 0x10];
    Src_0057B1C0 *update_cur;
    s32 update_prev;
    u8 p58[0x2A0 - 0x58];
    s16 blend_state;
    u8 p2A2[0x380 - 0x2A2];
    u128_t forward;
    u128_t left;
    u128_t up;
    u8 p3B0[0x410 - 0x3B0];
    u128_t q410;
    u8 p420[0x454 - 0x420];
    s32 frame_count;
    s32 reset_timer;
    u8 p45C[0x460 - 0x45C];
} E_0057B1C0;
typedef struct { u8 p0[0xF4]; P_0057B1C0 *fF4; s32 pF8[2]; s32 hero_state; } R_0057B1C0;
extern P_0057B1C0 *D_L39_0024B940[16] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B940, 64");
extern u128_t D_L39_0024B900_0057B1C0[] __attribute__((section(".sdata")));
extern s32 D_L39_00242914;
extern s32 D_L39_00243200;
extern s32 D_001D7AE8_sda;
extern void func_00384AC8(s32);
extern void func_00384BB8(s32);
extern void func_00384498(s32, s32);
extern void func_00383830(s32);
extern void func_003841B8(void *);
extern void func_003C48A8(void *, void *);
extern void func_00384260(s32, void *, s32);
extern void func_00384778(s32);
extern void func_00385EF0(void *);
extern void func_0038CAD0(void *);
extern void func_L01_004B14C8(s32);
extern void func_L39_0057AC28(s32);
extern s32 func_L39_005796D0(s32);
extern void func_L39_00578AA8(s32);
void func_L39_0057B060(s32);

/* Updates every local player's camera for the frame: selects the camera mode, blends or copies
   the mode's result, applies shake and field of view, and records the position. The mobys in the
   ignore list have their collision switched off meanwhile. */
void func_L39_0057B1C0(void)
{
    s32 saved_collision[16];
    s32 k;
    s32 j;
    s32 i;
    E_0057B1C0 *camera;
    R_0057B1C0 *hero_copy;
    Src_0057B1C0 *update;
    P_0057B1C0 *moby;

    for (k = 0; k < 16; k++) {
        moby = D_L39_0024B940[k];
        if (moby != 0) {
            if (moby->state == 0xFE) {
                D_L39_0024B940[k] = 0;
            } else if (moby->state == 0xFD) {
                D_L39_0024B940[k] = 0;
            } else {
                saved_collision[k] = moby->collision;
                moby->collision = 0;
            }
        }
    }
    for (i = 0; i < *D_L39_00241120; i++) {
        camera = (E_0057B1C0 *)(i * 0x460 + (s32)D_L39_0024DE80);
        hero_copy = (R_0057B1C0 *)((u8 *)camera + 0x150);
        if (hero_copy->hero_state == 0x31) {
            if (hero_copy->fF4 != 0) {
                hero_copy->fF4->collision = 0;
            }
        }
        camera->frame_count = camera->frame_count + 1;
        func_00384AC8(i);
        func_00384BB8(i);
        func_L39_0057AC28(i);
        func_00384498(i, 0);
        func_L39_005796D0(i);
        update = camera->update_cur;
        if (camera->reset_timer > 0) {
            camera->blend_state = 0;
        }
        if ((u16)(camera->blend_state - 1) < 2) {
            func_00383830(camera->update_prev);
        }
        if (camera->blend_state == 3) {
            func_003841B8(update);
        } else {
            camera->pos = update->position;
            camera->forward = update->forward;
            camera->left = update->left;
            camera->up = update->up;
        }
        func_003C48A8(&camera->forward, (u8 *)camera + 0x10);
        func_00384260(i, (u8 *)camera + 0x20, 0);
        func_00384260(i, (u8 *)camera + 0x30, 1);
        func_00384260(i, (u8 *)camera + 0x40, 2);
        func_00384778(i);
        func_00385EF0(camera);
        func_L39_00578AA8(i);
        qzero(&camera->q410);
        if (hero_copy->hero_state == 0x31) {
            if (hero_copy->fF4 != 0) {
                hero_copy->fF4->collision = *(s32 *)((u8 *)hero_copy->fF4->f24 + 0x10);
            }
        }
        D_L39_0024B900_0057B1C0[i] = camera->pos;
        func_0038CAD0(&camera->reset_timer);
    }
    if (D_L39_00242914 == 0 || (((E_0057B1C0 *)D_L39_0024DE80)->update_cur != 0 && *(s16 *)((u8 *)((E_0057B1C0 *)D_L39_0024DE80)->update_cur + 0x86) == 0x21)) {
        D_001D7AE8_sda = D_L39_00243200;
        func_L01_004B14C8(0);
        func_L39_0057B060(0);
    }
    for (j = 0; j < 16; j++) {
        moby = D_L39_0024B940[j];
        if (moby != 0) {
            moby->collision = saved_collision[j];
        }
    }
}
/* localdecomp:end func_L39_0057B1C0 */
