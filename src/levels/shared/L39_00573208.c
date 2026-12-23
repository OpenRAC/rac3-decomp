#include "common.h"

typedef struct Ent_00573C58 {
    u8 pad0[0x18];
    u8 f18;
    u8 pad19[7];
} Ent_00573C58;

/* localdecomp:start func_L39_00573208 */
typedef struct {
    u8 pad0[0x7E];
    s16 ending;
    u8 pad80[6];
    s16 cam_class;
    u8 pad88[0xC];
    s32 player;
} Obj_00573208;

typedef struct {
    u8 pad0[0xFC];
    s32 requested_class;
    s32 w100;
    s32 hero_state_type;
} Sub_00573208;

typedef struct {
    u8 pad0[0x150];
    Sub_00573208 sub;
    u8 pad25C[0x2A3 - 0x150 - 0x108];
    u8 blend_kind;
    u8 pad2A4[0x2B8 - 0x2A4];
    f32 next_rot_rate;
    u8 pad2BC[0x2C8 - 0x2BC];
    f32 next_pos_rate;
    u8 pad2CC[0x458 - 0x2CC];
    s32 reset_timer;
    u8 pad45C[4];
} Cam_00573208;

extern Cam_00573208 D_L39_0024DE80[];
extern s32 D_L39_00241128;
extern s32 D_L39_00242910;
extern f32 D_L39_0024B790;
extern f32 D_L39_0024B794;
__asm__(".extern D_L39_0024B790, 4");
__asm__(".extern D_L39_0024B794, 4");

/* Per-frame check of a camera mode: leaves it once another camera class is requested. Requests 4
   and 0x51 cut straight out; any other blends back, with a different ending kind for hero state
   type 0x1C. */
void func_L39_00573208(Obj_00573208 *camera_object) {
    Cam_00573208 *camera = &D_L39_0024DE80[camera_object->player];
    Sub_00573208 *hero_copy = &camera->sub;
    if (hero_copy->requested_class == camera_object->cam_class && D_L39_00241128 == 0 &&
        (D_L39_00242910 == 0 || D_L39_00242910 == -2)) return;
    if (hero_copy->requested_class != 4 && hero_copy->requested_class != 0x51) {
        camera->blend_kind = 0;
        if (hero_copy->hero_state_type == 0x1C) camera_object->ending = 3; else camera_object->ending = 2;
        (D_L39_0024DE80 + camera_object->player)->next_pos_rate = D_L39_0024B794;
        D_L39_0024DE80[camera_object->player].next_rot_rate = D_L39_0024B790;
    } else {
        camera->reset_timer = 2;
        camera_object->ending = 1;
    }
}
/* localdecomp:end func_L39_00573208 */

/* localdecomp:start func_L39_005732E0 */
typedef int Q_005732E0 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x84];
    s16 h84;
    u8 pad86[0x94 - 0x86];
    s32 w94;
} Obj_005732E0;

typedef struct {
    u8 pad0[0x1C];
    u8 *p1C;
    u8 pad20[0x20 - 0x20];
} Slot_005732E0;

typedef struct {
    u8 pad0[0x20];
    s32 arr[9];
    u8 pad44[0x44 - 0x44];
    s16 h44;
    s16 h46;
    s16 h48;
} Sub_005732E0;

extern Slot_005732E0 *D_L39_0024B850;
extern u8 *D_L39_0024C000;
extern s32 func_L39_005B43C8(s32 a, s32 b);
extern void func_0038CC88(void *, void *, s32);

/* Initialises the camera of class 0x21 (probably an overview shot) for player 0: picks one of
   its settings' cuboids at random, takes position and angles from it and starts a 25-frame
   fade-in timer. */
void func_L39_005732E0(Obj_005732E0 *camera_object) {
    Sub_005732E0 *pvars;
    s32 *cuboids;
    u8 *q;
    u8 *cuboid;
    s32 count;
    s32 i;
    if (camera_object->w94 > 0) return;
    pvars = (Sub_005732E0 *)D_L39_0024B850[camera_object->h84].p1C;
    cuboids = pvars->arr;
    count = 0;
    q = (u8 *)camera_object + 0x74;
    for (i = 0; i < 9; i++) {
        if (cuboids[i] != -1) count++;
    }
    if (count == 1) {
        i = 0;
    } else {
        i = func_L39_005B43C8(0, count - 1);
    }
    if (*(s32 *)((u8 *)cuboids + (i << 2)) == -1) i = 0;
    if (*(s32 *)((u8 *)cuboids + (i << 2)) != -1) {
        cuboid = D_L39_0024C000 + (*(s32 *)((u8 *)cuboids + (i << 2)) << 7);
        *(Q_005732E0 *)((u8 *)camera_object + 0x30) = *(Q_005732E0 *)(cuboid + 0x30);
        *(Q_005732E0 *)((u8 *)camera_object + 0x40) = *(Q_005732E0 *)(cuboid + 0x70);
        func_0038CC88(camera_object, cuboid, 0x30);
    }
    *(s16 *)(q + 0xA) = 0;
    pvars->h44 = 0x19;
    pvars->h48 = 0;
    pvars->h46 = 0;
}
/* localdecomp:end func_L39_005732E0 */

/* localdecomp:start func_L39_005733F8 */
typedef struct { u8 p0[0x46]; s16 h46; } Info_005733F8;
extern u8 *func_L01_003F34E0(s32, s32);
/* Starts the 25-frame fade-out of player 0's class 0x21 camera. */
void func_L39_005733F8(void) {
    u8 *camera_object = func_L01_003F34E0(0, 0x21);
    ((Info_005733F8 *)D_L39_0024B850[*(s16 *)(camera_object + 0x84)].p1C)->h46 = 0x19;
}
/* localdecomp:end func_L39_005733F8 */

/* localdecomp:start func_L39_00573438 */
typedef struct {
    u8 pad00[0x46];
    s16 fade_out_frames;
    s16 frames_run;
} Info_00573438;
extern u8 *func_L01_003F34E0(s32, s32);

/* Returns 1 when player 0's class 0x21 camera has run for at least 126 frames; with a zero
   argument its fade-out must also have finished. */
s32 func_L39_00573438(s32 ignore_fade) {
    Info_00573438 *pvars = (Info_00573438 *)D_L39_0024B850[*(s16 *)(func_L01_003F34E0(0, 0x21) + 0x84)].p1C;
    s32 done = 0;
    if (ignore_fade != 0 ? pvars->frames_run >= 0x7E : (pvars->frames_run >= 0x7E && pvars->fade_out_frames <= 0)) done = 1;
    return done;
}
/* localdecomp:end func_L39_00573438 */

/* localdecomp:start func_L39_005734C0 */
extern s32 D_L39_00242914;
extern f32 D_L39_0024B9D0;

/* Condition of the class 0x21 camera for player 0: returns 1 while the game mode is non-zero,
   else -1; other players get -1. Without split screen it also advances the fade-in. */
s32 func_L39_005734C0(Obj_005732E0 *camera_object) {
    u8 *pvars;
    f32 fade;

    if (camera_object->w94 > 0) {
        return -1;
    }
    pvars = D_L39_0024B850[camera_object->h84].p1C;
    if (D_L39_00242914 == 0) {
        if (*(s16 *)(pvars + 0x44) > 0) {
            fade = (f32)*(s16 *)(pvars + 0x44) / 25.0f;
            if (1.0f < fade) {
                fade = 1.0f;
            }
            if (fade < 0.0f) {
                fade = 0.0f;
            }
            D_L39_0024B9D0 = fade;
            *(u16 *)(pvars + 0x44) -= 1;
        }
    }
    return D_L39_00241128 ? 1 : -1;
}
/* localdecomp:end func_L39_005734C0 */
