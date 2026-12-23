#include "common.h"

typedef struct {
    u8 pad0[0x460];
} Ent_005718B8;
typedef struct {
    u8 pad0[0x30];
    u8 pos[0x50];
} Pt_005718B8;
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
} Info_005718B8;
typedef struct {
    u8 pad0[0x1C];
    Info_005718B8 *info;
} Row_005718B8;

/* declared by functions of L39_005718B8.c, which this file was cut from */
extern Ent_005718B8 D_L39_0024DE80[];
extern Row_005718B8 *D_L39_0024B850;

/* localdecomp:start func_L39_00571B00 */
typedef int Q_00571B00 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00571B00;
typedef struct {
    u8 pad0[0x20];
    s32 frames;
    s16 x24;
    s16 x26;
    f32 tilt_degrees;
    f32 pitch;
    f32 yaw;
    u8 pad34[0x38 - 0x34];
    f32 distance;
    f32 height;
    f32 look_height;
    f32 turn_yaw;
} Info_00571B00;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 padC[0x14 - 0xC];
    f32 pitch;
    f32 yaw;
    u8 pad1C[0x20 - 0x1C];
} Tbl_00571B00;

__asm__(".extern D_L39_00241164, 16");
extern u8 *D_L39_00241164;
extern s32 D_L39_0024BB44;
extern Tbl_00571B00 *D_L39_0024B850_00571B00 __attribute__((section(".sdata")));
extern s32 func_L39_005718B8(u8 *);
extern s32 func_L01_003E8B28(u8 *);
extern s32 func_L01_003E8AD8(u8 *);
extern s32 func_L39_005C42E8(s32, s32);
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

/* Update of a volume camera that reframes the follow camera from its own record: on entry it
   derives distance, height and look height from the record's position and angles, then each
   frame sets those targets on the follow camera. It drops out when the volume test fails or,
   after a few frames, the player presses a certain button. */
void func_L39_00571B00(u8 *camera_object)
{
    u8 *camera = (u8 *)((s32)D_L39_0024DE80 + *(s32 *)(camera_object + 0x94) * 0x460);
    Info_00571B00 *pvars = (Info_00571B00 *)D_L39_0024B850[*(s16 *)(camera_object + 0x84)].info;
    u8 *hero_copy = camera + 0x150;
    s32 frames;

    if (func_L39_005718B8(camera_object)) {
        if (func_L01_003E8B28(camera_object) <= 0) {
            if (pvars->frames != 0) {
                pvars->x26 = 1;
            }
            pvars->frames = 0;
            return;
        }
        if (!((*(u32 *)(D_L39_00241164 + 0x1A0) & func_L39_005C42E8(4, 0)) && D_L39_0024BB44 >= 11)) {
            goto on;
        }
    }
    if (pvars->frames != 0) {
        pvars->x26 = 1;
    }
    pvars->frames = 0;
    func_L01_003E8AD8(camera_object);
    return;

on:
    if (pvars->frames < 2) {
        V4_00571B00 record_pos;
        V4_00571B00 to_record;
        V4_00571B00 along_up;
        V4_00571B00 flat_offset;
        Q_00571B00 q1, q2, q3;
        f32 yaw_to_hero;
        f32 up_dot;
        f32 t;
        u8 *current;
        u8 *follow_data;
        u8 *s180;
        u8 *s20;
        u8 *s60;
        u8 *s210;

        if (pvars->pitch == 0.0f && pvars->yaw == 0.0f) {
            Tbl_00571B00 *tbl = D_L39_0024B850_00571B00;
            pvars->pitch = tbl[*(s16 *)(camera_object + 0x84)].pitch;
            pvars->yaw = tbl[*(s16 *)(camera_object + 0x84)].yaw;
        }
        yaw_to_hero = func_0038D160(*(f32 *)(hero_copy + 0x40) - ((Tbl_00571B00 *)D_L39_0024B850)[*(s16 *)(camera_object + 0x84)].x,
                            *(f32 *)(hero_copy + 0x44) - ((Tbl_00571B00 *)D_L39_0024B850)[*(s16 *)(camera_object + 0x84)].y);
        if (func_0038DBA0(pvars->yaw, yaw_to_hero) > 0.034906585f) {
            pvars->turn_yaw = func_0038DB00(pvars->yaw, yaw_to_hero);
        }
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(V4_00571B00 *)(hero_copy + 0x40)));
        record_pos.x = ((Tbl_00571B00 *)D_L39_0024B850)[*(s16 *)(camera_object + 0x84)].x;
        record_pos.y = ((Tbl_00571B00 *)D_L39_0024B850)[*(s16 *)(camera_object + 0x84)].y;
        record_pos.z = ((Tbl_00571B00 *)D_L39_0024B850)[*(s16 *)(camera_object + 0x84)].z;
        record_pos.w = 0.0f;
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(record_pos));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(to_record) : "j"(q3));
        up_dot = func_0038CE68(&to_record, (hero_copy + 0x80));
        func_0038CE20(&along_up, (hero_copy + 0x80), up_dot);
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(to_record));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(along_up));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(flat_offset) : "j"(q3));
        pvars->distance = func_0038CEA8(&flat_offset);
        pvars->height = -up_dot;
        t = pvars->pitch;
        if (__builtin_fabsf(t) == 1.5707964f) {
            pvars->look_height = 0.0f;
        } else {
            f32 tn = func_0038D0B0(t) / func_0038D098(t);
            pvars->look_height = pvars->height - pvars->distance * tn;
        }

        current = *(u8 **)(camera + 0x50);
        *(V4_00571B00 *)(current + 0x30) = record_pos;
        follow_data = *(u8 **)(current + 0x70);
        s180 = follow_data + 0x180;
        s20 = follow_data + 0x20;
        s60 = follow_data + 0x60;
        s210 = follow_data + 0x210;
        *(f32 *)(s180 + 0x2C) = pvars->distance;
        *(f32 *)(s180 + 0x30) = pvars->height;
        *(f32 *)(s20 + 0x28) = pvars->turn_yaw;
        *(f32 *)(s60 + 0xD0) = pvars->look_height;
        func_0038CE20(&along_up, (hero_copy + 0x80), -*(f32 *)(s180 + 0x30));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(along_up));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(V4_00571B00 *)(hero_copy + 0x40)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(V4_00571B00 *)(follow_data + 0xB0)) : "j"(q3));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(V4_00571B00 *)(follow_data + 0xB0)));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(record_pos));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(V4_00571B00 *)(follow_data + 0x180)) : "j"(q3));
        *(V4_00571B00 *)(follow_data + 0x190) = *(V4_00571B00 *)(follow_data + 0x180);
        func_0038CE20(&along_up, (hero_copy + 0x80), -*(f32 *)(s60 + 0xD0));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(V4_00571B00 *)(hero_copy + 0x40)));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(along_up));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(V4_00571B00 *)(follow_data + 0xA0)) : "j"(q3));
        *(V4_00571B00 *)(follow_data + 0x110) = *(V4_00571B00 *)(follow_data + 0xA0);
        *(V4_00571B00 *)(follow_data + 0xC0) = *(V4_00571B00 *)(follow_data + 0x60) = *(V4_00571B00 *)(hero_copy + 0x40);
        *(V4_00571B00 *)(follow_data + 0x0) = *(V4_00571B00 *)(current + 0x30);
        *(V4_00571B00 *)(follow_data + 0x230) = *(V4_00571B00 *)(current + 0x30);
        *(f32 *)(s210 + 0x30) = 0.0f;
        *(f32 *)(s20 + 0x14) = 0.0f;
        *(f32 *)(s20 + 0x4) = *(f32 *)(s60 + 0xD0);
        *(f32 *)(s20 + 0x8) = *(f32 *)(s180 + 0x30);
        *(s16 *)(s20 + 0x2) = 0;
        *(f32 *)(s20 + 0x18) = *(f32 *)(s20 + 0x14);
        *(f32 *)(s20 + 0x10) = *(f32 *)(s20 + 0x14);
        *(f32 *)(s20 + 0xC) = *(f32 *)(s20 + 0x14);
    }

    frames = pvars->frames + 1;
    pvars->frames = frames;
    if (frames >= 0xA8) {
        pvars->frames = 0xA7;
    }
    if (pvars->distance != 0.0f) {
        func_L01_003E8BD0(*(s32 *)(camera_object + 0x94), 0, pvars->distance, 0.003f);
        func_L01_003E8E70(*(s32 *)(camera_object + 0x94));
    }
    if (pvars->height != 0.0f) {
        func_L01_003E8C28(*(s32 *)(camera_object + 0x94), pvars->height, 0.003f);
    }
    if (pvars->look_height != 0.0f) {
        func_L01_003E8C70(*(s32 *)(camera_object + 0x94), 0, pvars->look_height, 0.005f);
    }
    if (pvars->tilt_degrees != 0.0f) {
        func_L01_003E8D48(*(s32 *)(camera_object + 0x94), pvars->tilt_degrees * 0.017453292f);
    }
    if (pvars->x24 == 0) {
        func_L01_003E8D80(*(s32 *)(camera_object + 0x94), 0);
    }
    if (pvars->turn_yaw != 0.0f) {
        func_L01_003E8CE0(*(s32 *)(camera_object + 0x94), pvars->turn_yaw, 60.0f, 60.0f);
    }
}
/* localdecomp:end func_L39_00571B00 */
