#include "common.h"

/* localdecomp:start func_L33_0034D190 */
#include "vu0.h"

extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_00369C48(void *);
extern void func_0038D890(void *, void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void func_L01_00466F50(void *, void *, s32, f32, f32);
typedef struct { u8 pad[0x25C0]; void *f25C0; } S_1A4BE0_0034D190;
extern S_1A4BE0_0034D190 D_001A4BE0;
extern vu0_v4 D_L33_001E9620;
extern u8 D_L33_001E2700[];
extern u8 *D_L33_0021F598[];
extern f32 D_L33_001DD7B8;
__asm__(".extern D_L33_001DD7B8, 4");

/* Splatter burst of the vid-comic spitter: puffs gas where rays cast downward along its forward
   axis hit the ground, then sprays sprites and sparks from pos in randomly turned and scaled
   copies of velocity (which is modified). */
void func_L33_0034D190(u8 *moby, vu0_v4 *position, vu0_v4 *velocity) {
    vu0_v4 ray __attribute__((aligned(16)));
    vu0_v4 ray_start __attribute__((aligned(16)));
    vu0_v4 splash_point __attribute__((aligned(16)));
    vu0_v4 ray_end __attribute__((aligned(16)));
    s32 amount = 2;
    s32 i;
    s32 j, k;
    u8 *particle;
    f32 speed;

    *(vu0_q *)&ray = 0;
    ray_start = *position;
    ray.z = -5.0f;
    ray_start.x += *(f32 *)(moby + 0xC0) * 2.5f;
    ray_start.z += 1.5f;
    for (j = 0; j < 10; j++) {
        vec_add_ab(&ray_end, &ray_start, &ray);
        if (func_003D3CB0(&ray_start, &ray_end, 2, D_001A4BE0.f25C0, 0) != 0) {
            splash_point = D_L33_001E9620;
            splash_point.y += func_003824E0(-0.5f, 0.5f);
            func_L01_00369C48(&splash_point);
        }
        ray_start.x -= *(f32 *)(moby + 0xC0) * 0.5f;
    }

    for (i = 0; i < amount * 4 + 2; i++) {
        func_0038D890(velocity, velocity, D_L33_001E2700, func_003824E0(-2.0f, 1.0f) * 0.017453292f);
        func_0038D890(velocity, velocity, D_L33_001E2700 + 0x20, func_003824E0(-3.0f, 3.0f) * 0.017453292f);
        func_0038CF68(velocity, velocity, func_003824E0(D_L33_001DD7B8 * 0.25f, D_L33_001DD7B8));
        particle = func_L01_004713C8(position, velocity, (func_00382498(30, 50) * 5 + 2) / 6, 0x5A182, func_00382498(1, 4), 0x30, 0, 63000.004f, 42000.0f, 0.002f, 0);
        if (particle != 0) {
            particle[3] = func_00382468(2) ? 0x48 : 0x44;
            particle[2] = *D_L33_0021F598[0x1A4 / 4];
        }
    }

    for (i = 0; i < amount * 4; i++) {
        func_0038D890(velocity, velocity, D_L33_001E2700, func_003824E0(-0.5f, 1.0f) * 0.017453292f);
        func_0038D890(velocity, velocity, D_L33_001E2700 + 0x20, func_003824E0(-1.0f, 1.0f) * 0.017453292f);
        speed = D_L33_001DD7B8;
        func_0038CF68(velocity, velocity, func_003824E0(speed * 0.25f, speed - 0.1f));
        particle = func_L01_004713C8(position, velocity, (func_00382498(30, 50) * 5 + 2) / 6, 0x5A182, func_00382498(-1, -3), 0x20, 0, 84000.0f, 168000.0f, 0.002f, 0);
        if (particle != 0) {
            particle[3] = func_00382468(2) ? 0x48 : 0x44;
            particle[2] = *D_L33_0021F598[0x5C / 4];
        }
    }

    for (i = 0; i < amount * 2 + 2; i++) {
        func_0038D890(velocity, velocity, D_L33_001E2700, func_003824E0(-2.0f, 1.0f) * 0.017453292f);
        func_0038D890(velocity, velocity, D_L33_001E2700 + 0x20, func_003824E0(-3.0f, 3.0f) * 0.017453292f);
        func_0038CF68(velocity, velocity, func_003824E0(D_L33_001DD7B8 * 0.25f, D_L33_001DD7B8));
        particle = func_L01_004713C8(position, velocity, (func_00382498(30, 50) * 5 + 2) / 6, 0x5A182, -1, 0x30, 0, 63000.004f, 21000.0f, 0.00160000008f, 0);
        if (particle != 0) {
            particle[3] = func_00382468(2) ? 0x48 : 0x44;
            particle[2] = *D_L33_0021F598[0x88 / 4];
        }
        speed = D_L33_001DD7B8;
        func_0038CF68(velocity, velocity, func_003824E0(speed * 0.25f, speed - 0.1f));
    }

    for (k = 0; k < amount * 2 + 2; k++) {
        func_0038D890(velocity, velocity, D_L33_001E2700, func_003824E0(-2.0f, 1.0f) * 0.017453292f);
        func_0038D890(velocity, velocity, D_L33_001E2700 + 0x20, func_003824E0(-3.0f, 3.0f) * 0.017453292f);
        func_0038CF68(velocity, velocity, func_003824E0(D_L33_001DD7B8 * 0.25f, D_L33_001DD7B8 - 0.1f));
        func_L01_00466F50(position, velocity, 0x4005A182, -1.0f, -0.008f);
    }
}
/* localdecomp:end func_L33_0034D190 */

/* localdecomp:start func_L33_0034D838 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_0034D838;

typedef struct {
    u8 pad0[0x60];
    f32 velocity_x;
    u8 pad64[4];
    f32 velocity_z;
    u8 pad6C[0x14];
    V_0034D838 target_position;
    s32 trigger_cuboid;
    s32 patrol_cuboid;
    s32 alt_wake_cuboid;
    s32 starts_hidden;
    u8 padA0[4];
    s32 first_shot;
    s32 timer;
    f32 turn_speed;
    s32 charge_time;
    u8 padB4[4];
    f32 range_x;
    f32 range_z;
    u8 padC0[4];
    s32 sound_handle;
} Vars_0034D838;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x30];
    u16 f44;
} Ref_0034D838;

typedef struct {
    u8 pad0[0x10];
    V_0034D838 pos;
    u8 state;
    u8 pad21[3];
    Ref_0034D838 *f24;
    u8 pad28[0xC];
    u16 f34;
    u8 pad36[0x12];
    f32 f48;
    u8 pad4C[0x14];
    u8 flags;
    u8 pad61[7];
    Vars_0034D838 *vars;
    u8 pad6C[0x2C];
    s32 f98;
    u8 pad9C[0x24];
    V_0034D838 vC0;
    V_0034D838 vD0;
    u8 padE0[0x18];
    f32 yaw;
} Moby_0034D838;

extern s32 func_L31_00346798(void *, f32, f32, f32);
extern s32 func_L31_00346800(void *, void *, s32, f32);
extern void func_L31_00346470(f32, f32, f32, f32, f32, f32);
extern void func_L31_003464C0(f32, f32, f32, f32, f32, f32, f32);
extern void func_L31_00346B10(void *, void *, f32, f32, f32, f32, f32);
extern s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void func_L30_0034C8A8(void *, void *);
extern void func_L30_0034CCD0(void *, f32 *, f32 *, f32 *, f32 *);
extern s32 func_L32_00349630(u8 *, f32 *, f32, f32, f32, f32, f32, f32, f32);
extern void *func_L33_0034FEE8(void *, void *, void *, s32, f32, f32, f32, f32, f32, s32);
void func_L33_0034F9D8(u8 *, f32, f32, s32, s32, s32, f32, f32, f32);
void func_L33_0034EA80(u8 *);
void func_L33_0034EC28(u8 *, s32);
void func_L33_0034E8C0(u8 *);
extern s32 func_L01_004561B8(void *);
extern s32 func_L01_0044E1B8(void *, f32);
extern s32 func_L01_00456250(void *);
extern void func_L01_004AA7E8(void *, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *func_L01_00475C60(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038CF00(void *, void *);
extern s32 func_0038CAD0(void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D890(void *, void *, void *, f32);
extern s32 func_00382380(void *, s32, s32);
extern void func_00382580(void *, f32, f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern void func_003C2F58(void *, s32, void *);
extern void func_003C2880(void *);

typedef struct {
    u8 pad0[0x80];
    f32 pos[4];
    u8 pad90[0x10];
} Hero_0034D838;

extern f32 D_001A4C60[];
extern u8 D_001A30B0[];
extern u8 *D_001DFC00;
typedef struct {
    u8 pad0[0x88];
    u8 *p88;
    u8 pad8C[0x1A4 - 0x8C];
    u8 *p1A4;
} Tbl_0034D838;

extern Tbl_0034D838 D_0021F598;
extern u8 D_L33_001D66B0[8];
typedef struct {
    u8 pad0[8];
    f32 f8;
    u8 padC[4];
} H_0034D838;

typedef struct {
    u8 obj[0x10];
    s32 val;
} E_0034D838;

extern H_0034D838 D_L33_001E17A0_0034D838 __attribute__((section(".sdata")));
extern E_0034D838 D_L33_001E17D0_0034D838 __attribute__((section(".sdata")));

extern f32 D_L33_001DD580;
__asm__(".extern D_L33_001DD580, 4");
extern f32 D_L33_001DD584;
__asm__(".extern D_L33_001DD584, 4");
extern f32 D_L33_001DD590;
__asm__(".extern D_L33_001DD590, 4");
extern f32 D_L33_001DD594;
__asm__(".extern D_L33_001DD594, 4");
extern f32 D_L33_001DD5A4;
__asm__(".extern D_L33_001DD5A4, 4");
extern f32 D_L33_001DD5A8;
__asm__(".extern D_L33_001DD5A8, 4");
extern f32 D_L33_001DD5B0;
__asm__(".extern D_L33_001DD5B0, 4");
extern f32 D_L33_001DD5B4;
__asm__(".extern D_L33_001DD5B4, 4");
extern f32 D_L33_001DD5B8;
__asm__(".extern D_L33_001DD5B8, 4");
extern f32 D_L33_001DD5CC;
__asm__(".extern D_L33_001DD5CC, 4");
extern f32 D_L33_001DD5D0;
__asm__(".extern D_L33_001DD5D0, 4");
extern f32 D_L33_001DD5D4;
__asm__(".extern D_L33_001DD5D4, 4");
extern f32 D_L33_001DD5D8;
__asm__(".extern D_L33_001DD5D8, 4");
extern f32 D_L33_001DD5EC;
__asm__(".extern D_L33_001DD5EC, 4");
extern f32 D_L33_001DD5F0;
__asm__(".extern D_L33_001DD5F0, 4");
extern f32 D_L33_001DD5F8;
__asm__(".extern D_L33_001DD5F8, 4");
extern f32 D_L33_001DD5FC;
__asm__(".extern D_L33_001DD5FC, 4");
extern f32 D_L33_001DD600;
__asm__(".extern D_L33_001DD600, 4");
extern f32 D_L33_001DD60C;
__asm__(".extern D_L33_001DD60C, 4");
extern f32 D_L33_001DD614;
__asm__(".extern D_L33_001DD614, 4");
extern f32 D_L33_001DD618;
__asm__(".extern D_L33_001DD618, 4");
extern f32 D_L33_001DD61C;
__asm__(".extern D_L33_001DD61C, 4");
extern f32 D_L33_001DD620;
__asm__(".extern D_L33_001DD620, 4");
extern f32 D_L33_001DD624;
__asm__(".extern D_L33_001DD624, 4");
extern f32 D_L33_001DD630;
__asm__(".extern D_L33_001DD630, 4");
extern s32 D_L33_001DD760;
__asm__(".extern D_L33_001DD760, 4");
extern s32 D_L33_001DD764;
__asm__(".extern D_L33_001DD764, 4");
extern f32 D_L33_001DD768;
__asm__(".extern D_L33_001DD768, 4");
extern f32 D_L33_001DD76C;
__asm__(".extern D_L33_001DD76C, 4");
extern f32 D_L33_001DD770;
__asm__(".extern D_L33_001DD770, 4");
extern f32 D_L33_001DD77C;
__asm__(".extern D_L33_001DD77C, 4");
extern f32 D_L33_001DD780;
__asm__(".extern D_L33_001DD780, 4");
extern s32 D_L33_001DD784;
__asm__(".extern D_L33_001DD784, 4");
extern f32 D_L33_001DD788;
__asm__(".extern D_L33_001DD788, 4");
extern f32 D_L33_001DD78C;
__asm__(".extern D_L33_001DD78C, 4");
extern f32 D_L33_001DD790;
__asm__(".extern D_L33_001DD790, 4");
extern f32 D_L33_001DD794;
__asm__(".extern D_L33_001DD794, 4");
extern f32 D_L33_001DD798;
__asm__(".extern D_L33_001DD798, 4");
extern f32 D_L33_001DD79C;
__asm__(".extern D_L33_001DD79C, 4");
extern s32 D_L33_001DD7A0;
__asm__(".extern D_L33_001DD7A0, 4");
extern s32 D_L33_001DD7A4;
__asm__(".extern D_L33_001DD7A4, 4");
extern f32 D_L33_001DD7A8;
__asm__(".extern D_L33_001DD7A8, 4");
extern f32 D_L33_001DD7AC;
__asm__(".extern D_L33_001DD7AC, 4");
extern f32 D_L33_001DD7B0;
__asm__(".extern D_L33_001DD7B0, 4");
extern f32 D_L33_001DD7B4;
__asm__(".extern D_L33_001DD7B4, 4");
extern f32 D_L33_001DD7B8;
__asm__(".extern D_L33_001DD7B8, 4");
extern f32 D_L33_001DD7BC;
__asm__(".extern D_L33_001DD7BC, 4");
extern f32 D_L33_001DD7C0;
__asm__(".extern D_L33_001DD7C0, 4");

/* Update for the vid-comic spitter, an enemy that walks side to side, charges up and sprays
   globs (class 0x174B) along its facing direction. States: 0 set-up, 1 dying, 2 falling, 3
   charging, 4 recovering, 5 spraying, 6 hit, 7 idle, 8 walking to a point, 9 walking to the
   hero, 10 waiting to be activated. */
void func_L33_0034D838(Moby_0034D838 *moby) {
    Vars_0034D838 *pvars = moby->vars;
    f32 turn_anim_speed = D_L33_001DD76C * pvars->turn_speed / D_L33_001DD770;
    f32 walk_anim_speed = D_L33_001DD618 * fabs_asm(pvars->velocity_x) / D_L33_001DD620;
    s32 facing = func_L31_00346798(moby, D_L33_001DD580, D_L33_001DD584, D_L33_001DD5CC) != 0;
    s32 faces_left;
    s32 hero_level;
    s32 hero_near;
    s32 hero_in_zone;
    s32 on_ground;
    u8 *sound_slot;
    u8 *glob;
    s32 old_sound;
    s32 index;
    s32 i;
    u8 *particle;
    f32 facing_yaw;
    f32 speed;
    f32 angle;
    f32 scale;
    V_0034D838 v10;
    V_0034D838 v20;
    V_0034D838 v30;
    V_0034D838 drop_position;
    V_0034D838 drop_velocity;
    f32 x;
    f32 start_x;
    f32 edge_x;
    f32 yaw_error;
    f32 anim_speed;
    f32 splat_z;
    f32 x_min;
    f32 x_max;

    angle = fabs_asm(func_0038DB00(D_L33_001DD580, moby->yaw));
    faces_left = 1;
    if (!(angle < fabs_asm(func_0038DB00(D_L33_001DD584, moby->yaw)))) {
        faces_left = 0;
    }
    hero_level = 0;
    if (((Hero_0034D838 *)&D_001A4BE0)->pos[2] < pvars->range_z + moby->pos.z) {
        if (moby->pos.z - pvars->range_z < ((Hero_0034D838 *)&D_001A4BE0)->pos[2]) {
            hero_level = 1;
        }
    }
    hero_near = fabs_asm(((Hero_0034D838 *)&D_001A4BE0)->pos[0] - moby->pos.x) < pvars->range_x;
    hero_in_zone = 0;
    if (pvars->trigger_cuboid == -1 || func_00382380(((Hero_0034D838 *)&D_001A4BE0)->pos, pvars->trigger_cuboid, 0) != 0) {
        hero_in_zone = 1;
    }
    on_ground = func_L31_00346800(moby, &moby->pos, 0, D_L33_001DD61C) != 0;

    switch (moby->state) {
    case 1:
        D_L33_001E17A0_0034D838.f8 = 0.0f < pvars->velocity_z ? D_L33_001DD5B8 : D_L33_001DD5B4;
        if (func_L01_004561B8(moby)) {
            *(vu0_q *)&pvars->target_position = *(vu0_q *)&moby->vC0;
            pvars->target_position.w = moby->pos.z + 2.4f;
            func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity_x, &D_L33_001E17A0_0034D838, D_L33_001DD61C, D_L33_001DD61C,
                              D_L33_001DD5D0, 0.0f, 0.0f, D_L33_001DD5B0, 1, 1, 1, 1);
        }
        v10 = moby->pos;
        splat_z = v10.z;
        if (splat_z < pvars->target_position.w) {
            splat_z = pvars->target_position.w - 0.08f;
        }
        v10.z = splat_z;
        func_0038CE20(&v20, &moby->vD0, -1.0f);
        func_0038D890(&pvars->target_position, &pvars->target_position, &v20, D_L33_001DD7BC);
        func_0038CE20(&v30, &pvars->target_position, D_L33_001DD7B8 * 0.020000001f);
        func_L33_0034D190((u8 *)moby, (vu0_v4 *)&v10, (vu0_v4 *)&v30);
        pvars->target_position.w = v10.z;
        func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity_x, &D_L33_001E17A0_0034D838, D_L33_001DD61C, D_L33_001DD61C,
                          D_L33_001DD5D0, 0.0f, 0.0f, D_L33_001DD5B0, 1, 1, 1, 1);
        func_L32_00349630((u8 *)moby, &moby->pos.x, D_L33_001DD61C, pvars->velocity_z, D_L33_001DD5B8, D_L33_001DD5A8,
                          D_L33_001DD5A4, D_L33_001DD5B4, -1.0f);
        if (!(moby->flags & 2)) {
            break;
        }
        for (i = 0; i < 30; i++) {
            func_00382580(&drop_velocity, D_L33_001DD7C0 * 0.5f * 0.020000001f, D_L33_001DD7C0 * 0.020000001f);
            drop_velocity.y = -fabs_asm(drop_velocity.y);
            drop_velocity.z += D_L33_001DD7C0 * 0.4f * 0.020000001f;
            func_00382580(&drop_position, 0.0f, 0.016f);
            vec_add_ab(&drop_position, &drop_position, &moby->pos);
            particle = func_L01_00475C60(&drop_position, &drop_velocity, 0x19, func_00382498(-3, 3), 0x7F05A182, 0x1005A182, 0,
                                  252000.02f, 42000.0f, 20.0f);
            if (particle != 0) {
                particle[3] = func_00382468(2) ? 0x48 : 0x44;
                particle[2] = func_00382468(2) ? *D_0021F598.p1A4 : *D_0021F598.p88;
            }
        }
        func_L01_00451FE0(moby, 0xFF, D_L33_001D66B0, 2.5f, 5.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23,
                          1.0f, 1.0f, 0, 3);
        func_003A52A0(9, 0, moby);
        func_003C2880(moby);
        return;
    case 2:
        func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity_x, &D_L33_001E17A0_0034D838, D_L33_001DD61C, D_L33_001DD61C,
                          D_L33_001DD5D0, on_ground ? 0.0f : D_L33_001DD620, 0.0f, D_L33_001DD624, 1, 1, 1, 0);
        if (!on_ground) {
            break;
        }
        if (facing && hero_near && hero_level) {
            func_L33_0034EC28((u8 *)moby, 3);
        } else if (hero_in_zone && hero_level) {
            func_L33_0034EC28((u8 *)moby, 9);
        } else {
            func_L33_0034EC28((u8 *)moby, 7);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby)) {
            if (pvars->charge_time > 0) {
                pvars->timer = pvars->charge_time;
            } else {
                pvars->timer = D_L33_001DD760;
            }
            func_003A52A0(8, 0, moby);
        }
        func_L30_0034C8A8(D_L33_001E17D0_0034D838.obj, moby);
        if (!on_ground) {
            func_L33_0034EC28((u8 *)moby, 2);
        }
        if (func_0038CAD0(&pvars->timer)) {
            func_L33_0034EC28((u8 *)moby, 5);
        }
        break;
    case 4:
        if (!on_ground) {
            func_L33_0034EC28((u8 *)moby, 2);
        }
        if (facing && hero_near && hero_level) {
            func_L33_0034EC28((u8 *)moby, 3);
        } else if (moby->flags & 2) {
            if (hero_in_zone && hero_level) {
                func_L33_0034EC28((u8 *)moby, 9);
            } else {
                func_L33_0034EC28((u8 *)moby, 7);
            }
        }
        break;
    case 5:
        if (func_L01_004561B8(moby)) {
            pvars->timer = -1;
            pvars->first_shot = 1;
            pvars->turn_speed = 0.0f;
        }
        if (func_L01_0044E1B8(moby, D_L33_001DD5D4)) {
            moby->f48 = 0.0f;
            pvars->timer = D_L33_001DD764;
        }
        if (pvars->timer >= 0) {
            if (func_0038CAD0(&pvars->timer)) {
                moby->f48 = 1.0f;
                old_sound = pvars->sound_handle;
                if (old_sound != -1 && (sound_slot = D_001A30B0 + old_sound * 128, *(u8 **)(sound_slot + 0xDC) == (u8 *)moby) && sound_slot[0xD0] != 0) {
                    func_003A4F28(old_sound);
                }
                pvars->sound_handle = -1;
            } else if (pvars->timer % D_L33_001DD784 == 0) {
                index = pvars->sound_handle;
                if (index == -1 || (sound_slot = D_001A30B0 + index * 128, *(u8 **)(sound_slot + 0xDC) != (u8 *)moby) || sound_slot[0xD0] == 0) {
                    pvars->sound_handle = func_003A52A0(0, 4, moby);
                }
                func_003C2F58(moby, 1, &v10);
                if (fabs_asm(func_0038DB00(D_L33_001DD580, moby->yaw)) <
                    fabs_asm(func_0038DB00(D_L33_001DD584, moby->yaw))) {
                    angle = 3.1415927f;
                    v20.x = func_0038D098(angle) * D_L33_001DD7B4;
                    v20.z = func_0038D0B0(angle) * D_L33_001DD7B4;
                    v20.y = 0.0f;
                } else {
                    angle = 0.0f;
                    v20.x = func_0038D098(angle) * D_L33_001DD7B4;
                    v20.z = func_0038D0B0(angle) * D_L33_001DD7B4;
                    v20.y = 0.0f;
                }
                angle = func_003C4088(D_L33_001DD780, D_L33_001DD77C, (f32)pvars->timer / (f32)D_L33_001DD764);
                scale = func_003C4088(D_L33_001DD790, D_L33_001DD794, (f32)pvars->timer / (f32)D_L33_001DD764);
                glob = func_L33_0034FEE8(&v10, &v20, moby, 0, angle, 0.0f, D_L33_001DD788, scale, D_L33_001DD78C, pvars->first_shot);
                pvars->first_shot = 0;
                if (glob != 0) {
                    func_L33_0034F9D8(glob, D_L33_001DD798, D_L33_001DD79C, D_L33_001DD7A0, D_L33_001DD7A4, 0x174B,
                                      D_L33_001DD7A8, D_L33_001DD7AC, D_L33_001DD7B0);
                }
            }
        }
        ((void (*)(void *, void *, f32, f32, f32, f32, f32, f32))func_L31_00346470)(
            moby, &pvars->turn_speed, D_L33_001DD580, D_L33_001DD584, D_L33_001DD770, D_L33_001DD768, D_L33_001DD768, D_L33_001DD5CC);
        if (!on_ground) {
            func_L33_0034EC28((u8 *)moby, 2);
        }
        if (!(moby->flags & 2)) {
            break;
        }
        if (facing && hero_near && hero_level) {
            func_L33_0034EC28((u8 *)moby, 3);
        } else if (hero_in_zone && !facing && hero_level) {
            func_L33_0034EC28((u8 *)moby, 9);
        } else {
            func_L33_0034EC28((u8 *)moby, 4);
        }
        break;
    case 6:
        D_L33_001E17A0_0034D838.f8 = 0.0f < pvars->velocity_z ? D_L33_001DD600 : D_L33_001DD5FC;
        if (func_L01_004561B8(moby)) {
            func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity_x, &D_L33_001E17A0_0034D838, D_L33_001DD61C, D_L33_001DD61C,
                              D_L33_001DD5D0, 0.0f, 0.0f, D_L33_001DD5F8, 1, 1, 1, 1);
        }
        func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity_x, &D_L33_001E17A0_0034D838, D_L33_001DD61C, D_L33_001DD61C,
                          D_L33_001DD5D0, 0.0f, 0.0f, D_L33_001DD5F8, 1, 1, 1, 1);
        func_L32_00349630((u8 *)moby, &moby->pos.x, D_L33_001DD61C, pvars->velocity_z, D_L33_001DD600, D_L33_001DD5F0,
                          D_L33_001DD5EC, D_L33_001DD5FC, -1.0f);
        if (!(moby->flags & 2)) {
            break;
        }
        D_L33_001E17A0_0034D838.f8 = D_L33_001DD5D8;
        if (on_ground) {
            if (facing && hero_near && hero_level) {
                func_L33_0034EC28((u8 *)moby, 3);
            } else if (hero_in_zone && hero_level) {
                func_L33_0034EC28((u8 *)moby, 9);
            } else {
                func_L33_0034EC28((u8 *)moby, 7);
            }
        } else {
            func_L33_0034EC28((u8 *)moby, 2);
        }
        break;
    case 7:
        if (!on_ground) {
            func_L33_0034EC28((u8 *)moby, 2);
        } else if (facing && hero_near && hero_level) {
            func_L33_0034EC28((u8 *)moby, 3);
        } else if (hero_in_zone && hero_level) {
            func_L33_0034EC28((u8 *)moby, 9);
        } else if (moby->flags & 2) {
            func_L33_0034EC28((u8 *)moby, 8);
        }
        break;
    case 8:
        /* Walks to the stored point; the two angles are the yaws for facing -x and +x. */
        facing_yaw = pvars->target_position.x < moby->pos.x ? D_L33_001DD580 : D_L33_001DD584;
        if (func_L01_004561B8(moby)) {
            pvars->turn_speed = 0.0f;
            *(vu0_q *)&pvars->target_position = *(vu0_q *)&moby->pos;
            index = pvars->patrol_cuboid;
            if (index == -1) {
                x = pvars->target_position.x;
                if (faces_left) {
                    pvars->target_position.x = x + D_L33_001DD60C;
                } else {
                    pvars->target_position.x = x - D_L33_001DD60C;
                }
            } else {
                func_L30_0034CCD0(D_001DFC00 + index * 128, &x_min, &x_max, 0, 0);
                start_x = pvars->target_position.x;
                if (faces_left) {
                    edge_x = x_max;
                    pvars->target_position.x = start_x + func_003C4088(moby->pos.x, edge_x, func_003824E0(0.4f, 0.8f));
                } else {
                    edge_x = x_min;
                    pvars->target_position.x = start_x + func_003C4088(edge_x, moby->pos.x, func_003824E0(0.4f, 0.8f));
                }
            }
        }
        if (!((s32 (*)(void *, void *, f32, f32, f32, f32, f32, f32, f32))func_L31_003464C0)(
                moby, &pvars->turn_speed, pvars->target_position.x, D_L33_001DD580, D_L33_001DD584, D_L33_001DD770, D_L33_001DD768,
                D_L33_001DD768, D_L33_001DD5CC)) {
            f32 c = func_0038D098(func_0038DB48(func_0038DB00(
                pvars->target_position.x < moby->pos.x ? D_L33_001DD580 : D_L33_001DD584, moby->yaw)));
            if (c < 0.0f) {
                c = 0.0f;
            }
            speed = D_L33_001DD620 * fabs_asm(c);
        } else {
            speed = D_L33_001DD620;
        }
        func_L31_00346B10(moby, &pvars->velocity_x, pvars->target_position.x, 0.0f, speed, D_L33_001DD614, D_L33_001DD614);
        func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity_x, &D_L33_001E17A0_0034D838, D_L33_001DD61C, D_L33_001DD61C,
                          D_L33_001DD5D0, speed, 0.0f, D_L33_001DD624, 1, 1, 1, 0);
        yaw_error = fabs_asm(func_0038DB00(moby->yaw, facing_yaw));
        anim_speed = func_003C4088(walk_anim_speed, turn_anim_speed, yaw_error / fabs_asm(func_0038DB00(D_L33_001DD580, D_L33_001DD584)));
        moby->f48 = anim_speed;
        if (anim_speed < D_L33_001DD590) {
            moby->f48 = D_L33_001DD590;
        }
        if (!on_ground) {
            func_L33_0034EC28((u8 *)moby, 2);
        } else if (facing && hero_near && hero_level) {
            func_L33_0034EC28((u8 *)moby, 3);
        } else if (hero_in_zone && hero_level) {
            func_L33_0034EC28((u8 *)moby, 9);
        } else if (func_0038CF00(&pvars->target_position, &moby->pos) < D_L33_001DD594) {
            func_L33_0034EC28((u8 *)moby, 7);
        }
        break;
    case 0:
        func_L33_0034EA80((u8 *)moby);
        func_L33_0034EC28((u8 *)moby, 10);
        break;
    case 9:
        facing_yaw = ((Hero_0034D838 *)&D_001A4BE0)->pos[0] < moby->pos.x ? D_L33_001DD580 : D_L33_001DD584;
        if (func_L01_004561B8(moby)) {
            pvars->turn_speed = 0.0f;
        }
        if (!((s32 (*)(void *, void *, f32, f32, f32, f32, f32, f32))func_L31_00346470)(
                moby, &pvars->turn_speed, D_L33_001DD580, D_L33_001DD584, D_L33_001DD770, D_L33_001DD768, D_L33_001DD768,
                D_L33_001DD5CC)) {
            f32 c = func_0038D098(func_0038DB48(func_0038DB00(
                ((Hero_0034D838 *)&D_001A4BE0)->pos[0] < moby->pos.x ? D_L33_001DD580 : D_L33_001DD584,
                moby->yaw)));
            if (c < 0.0f) {
                c = 0.0f;
            }
            speed = D_L33_001DD620 * fabs_asm(c);
        } else {
            speed = D_L33_001DD620;
        }
        func_L31_00346B10(moby, &pvars->velocity_x, ((Hero_0034D838 *)&D_001A4BE0)->pos[0], 0.0f, speed, D_L33_001DD614, D_L33_001DD614);
        func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity_x, &D_L33_001E17A0_0034D838, D_L33_001DD61C, D_L33_001DD61C,
                          D_L33_001DD5D0, speed, 0.0f, D_L33_001DD624, 1, 1, 1, 0);
        yaw_error = fabs_asm(func_0038DB00(moby->yaw, facing_yaw));
        anim_speed = func_003C4088(walk_anim_speed, turn_anim_speed, yaw_error / fabs_asm(func_0038DB00(D_L33_001DD580, D_L33_001DD584)));
        moby->f48 = anim_speed;
        if (anim_speed < D_L33_001DD590) {
            moby->f48 = D_L33_001DD590;
        }
        if (!on_ground) {
            func_L33_0034EC28((u8 *)moby, 2);
        } else if (facing && hero_near && hero_level) {
            func_L33_0034EC28((u8 *)moby, 3);
        } else if (!hero_in_zone || (hero_near && !hero_level)) {
            func_L33_0034EC28((u8 *)moby, 7);
        }
        break;
    case 10:
        if (func_L01_004561B8(moby) && pvars->starts_hidden != 0) {
            moby->f98 = 0;
            moby->f34 = (moby->f34 | 0x41) & ~0x1000;
            func_L01_004AA7E8(moby, 1);
        }
        if (pvars->starts_hidden == 0) {
            func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity_x, &D_L33_001E17A0_0034D838, D_L33_001DD61C, D_L33_001DD61C, 1.0f,
                              0.0f, D_L33_001DD630, 0.0f, 1, 1, 0, 0);
        }
        if ((pvars->alt_wake_cuboid == -1 && func_00382380(D_001A4C60, pvars->trigger_cuboid, 0)) ||
            func_00382380(D_001A4C60, pvars->alt_wake_cuboid, 0)) {
            if (pvars->starts_hidden != 0) {
                if (!func_L01_00456250(moby)) {
                    break;
                }
                if (pvars->starts_hidden != 0) {
                    Ref_0034D838 *q;
                    moby->f34 &= 0xFFBE;
                    q = moby->f24;
                    moby->f34 |= q->f44 & 0x1000;
                    moby->f98 = q->f10;
                }
            }
            func_L33_0034EC28((u8 *)moby, 7);
        }
        break;
    }
    func_L33_0034E8C0((u8 *)moby);
}
/* localdecomp:end func_L33_0034D838 */
