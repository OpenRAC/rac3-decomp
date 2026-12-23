#include "common.h"

/* declared by functions of L39_0056F820.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 p0[0x200];
    u8 b200[0x30];
    u128_t q230;
    u8 p240[0x2A0 - 0x240];
    s16 h2A0;
    u8 p2A2[0x2C0 - 0x2A2];
    f32 f2C0;
    u8 p2C4[0x460 - 0x2C4];
} E_0056F820;
extern E_0056F820 D_L39_0024DE80[];

/* localdecomp:start func_L39_0056FA38 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0056FA38;
typedef struct {
    V_0056FA38 pos;
    u8 p10[0x7C - 0x10];
    u8 priority;
    u8 p7D[0x84 - 0x7D];
    s16 record_index;
    s16 cam_class;
    u8 p88[0x94 - 0x88];
    s32 player;
} M_0056FA38;
typedef struct {
    u8 p0[0xC0];
    V_0056FA38 vC0;
} T_0056FA38;
typedef struct {
    u8 p0[0x40];
    u128_t q40;
    u8 p50[0x58 - 0x50];
    f32 f58;
    u8 p5C[0xF0 - 0x5C];
    T_0056FA38 *pF0;
    u8 pF4[0xFC - 0xF4];
    s32 wFC;
} F_0056FA38;
typedef struct {
    u8 p0[0x50];
    M_0056FA38 *p50;
    M_0056FA38 *p54;
    u8 p58[0x90 - 0x58];
    V_0056FA38 v90;
    u8 pA0[0x150 - 0xA0];
    F_0056FA38 f150;
    u8 p250[0x460 - 0x250];
} E_0056FA38;
typedef struct {
    u8 p0[0x20];
    s16 frames_asked[4];
    s16 was_asked[4];
    s16 steer_frames[4];
    u8 p38[4];
    u8 b3C[4];
} R_0056FA38;
typedef struct {
    u8 p0[0x1C];
    R_0056FA38 *r;
} Row_0056FA38;
typedef struct {
    u8 p0[0x198];
    u16 h198;
    u16 p19A;
    u32 w19C;
    u32 w1A0;
} St_0056FA38;
typedef struct {
    u8 p0[0x18];
    s32 w18;
} H_0056FA38;


extern Row_0056FA38 *D_L39_0024B850;
extern s32 D_L39_0024B740[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B740, 4");
extern St_0056FA38 D_L39_002002A0;
extern s32 D_L39_00240388;
extern s32 D_L39_002412DC;
extern H_0056FA38 *func_L01_003F7350(void *, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D0C8(f32);
extern s32 func_0038CB00(void *);
extern void func_L01_003E9250(s32, f32 *, f32, f32);
extern void func_L39_0057B4C0(s32, s32);

/* Condition of the look camera (mode 4): returns 1 when it should take over. From the follow
   camera it first counts the frames the request is held, steering the follow camera behind the
   hero meanwhile; after a look it resets a follow camera that ended up far off the hero's
   facing. */
s32 func_L39_0056FA38(M_0056FA38 *camera_object, M_0056FA38 *current) {
    V_0056FA38 v;
    V_0056FA38 d1;
    V_0056FA38 d2;
    E_0056FA38 *camera;
    F_0056FA38 *hero_copy;
    R_0056FA38 *pvars;
    M_0056FA38 *current_camera;
    s32 *look_blocked;
    f32 length_product;
    s32 game_time;

    camera = (E_0056FA38 *)&D_L39_0024DE80[camera_object->player];
    look_blocked = &D_L39_0024B740[camera_object->player];
    pvars = D_L39_0024B850[camera_object->record_index].r;
    hero_copy = &camera->f150;
    if (*look_blocked != 0) {
        *look_blocked = 0;
        return 0;
    }
    *look_blocked = 0;
    if (hero_copy->wFC == camera_object->cam_class || hero_copy->wFC == 0x51) {
        current_camera = camera->p50;
        if ((current->cam_class == 0x20 || current->cam_class == 0 || current->cam_class == 10 || current->cam_class == 14 || current->cam_class == 2) &&
            (current->cam_class == 0x20 || current_camera->cam_class == 0 || current_camera->cam_class == 10 || current_camera->cam_class == 14 || current_camera->cam_class == 2)) {
            H_0056FA38 *h;
            *(u128_t *)&v = hero_copy->q40;
            h = func_L01_003F7350(&v, 0.25f);
            if (h != 0 && (h->w18 & 1)) {
                return 0;
            }
            pvars->was_asked[camera_object->player] = 1;
            pvars->steer_frames[camera_object->player] = 0;
            pvars->frames_asked[camera_object->player]++;
            if (pvars->frames_asked[camera_object->player] >= 6) {
                if ((camera->p54 != 0 && camera->p54->cam_class == 0x20) || current_camera->cam_class == 0x20) {
                    pvars->b3C[camera_object->player] = 1;
                    return 1;
                }
                if (current_camera->cam_class == 0) {
                    camera_object->priority = 5;
                }
                return 1;
            }
            if ((camera->p54 != 0 && camera->p54->cam_class == 0x20) || current_camera->cam_class == 0x20) {
                pvars->b3C[camera_object->player] = 1;
                return 1;
            }
            v.x = func_0038D098(hero_copy->f58);
            v.y = func_0038D0B0(hero_copy->f58);
            v.z = 0.0f;
            func_L01_003E9250(camera_object->player, &v.x, 0.06981317f, v.z);
        } else {
            pvars->frames_asked[camera_object->player] = 0;
            pvars->was_asked[camera_object->player] = 0;
        }
    } else {
        pvars->frames_asked[camera_object->player] = 0;
        if (pvars->was_asked[camera_object->player] != 0) {
            pvars->was_asked[camera_object->player] = 0;
            if (camera->p50->cam_class == 0) {
                if (D_L39_002002A0.h198 < 0xFFFF) {
                    D_L39_002002A0.h198++;
                }
                game_time = (D_L39_00240388 * 5 + 2) / 6;
                if (D_L39_002002A0.w19C < game_time) {
                    D_L39_002002A0.w19C = game_time;
                }
                D_L39_002002A0.w1A0 = D_L39_002002A0.w1A0 | (1 << D_L39_002412DC) | 0x80000000;
                func_0038CE20(&v, &camera->v90, func_0038CE68(&camera->v90, camera->p50));
                vec_sub_ba(&d1, &camera->p50->pos, &v);
                func_0038CE20(&v, &camera->v90, func_0038CE68(&camera->v90, &hero_copy->pF0->vC0));
                vec_sub_ba(&d2, &hero_copy->pF0->vC0, &v);
                length_product = func_0038CEA8(&d2);
                if (length_product != 0.0f) {
                    length_product *= func_0038CEA8(&d1);
                }
                if (length_product != 0.0f) {
                    /* 80 degrees or more between the two flattened directions: reset the camera. */
                    if (1.5707964f - func_0038D0C8(func_0038CE68(&d2, &d1) / length_product) >= 1.3962634f) {
                        func_L39_0057B4C0(camera_object->player, 1);
                        return 0;
                    }
                }
                pvars->steer_frames[camera_object->player] = 0x19;
            }
        }
    }
    if (pvars->steer_frames[camera_object->player] != 0 && camera->p50->cam_class != 0x20 && (camera->p54 == 0 || camera->p54->cam_class == 0x20)) {
        func_0038CB00(&pvars->steer_frames[camera_object->player]);
        v.x = func_0038D098(hero_copy->f58);
        v.y = func_0038D0B0(hero_copy->f58);
        v.z = 0.0f;
        func_L01_003E9250(camera_object->player, &v.x, 0.13962634f, v.z);
    }
    return 0;
}
/* localdecomp:end func_L39_0056FA38 */
