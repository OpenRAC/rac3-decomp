#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003DABC8 (src/levels/shared/L01_003D9510.c). */
#include "common.h"
#include "vu0.h"
extern u8 item_weapon_rows_us[];
extern u8 blitzer_duck_swarm_timer_us[] __attribute__((section(".sdata")));
extern f32 func_00388A28(f32, f32);
extern s32 func_0039FE80(s32, s32, void *);
extern f32 func_0037E250(f32, f32);
extern void func_00388830(void *, void *, f32);
extern f32 func_0037E250(f32, f32);

/* localdecomp:start func_L01_003D9008 */
typedef struct { u8 p0[0x140]; f32 x, y; } Camera_003DABC8;
typedef struct { u8 p0[0x6C]; f32 power; u8 p70[0xF0 - 0x70]; } Weapon_003DABC8;
typedef struct {
    vu0_v4 direction;
    u8 p10[8]; u8 kind, mode; u16 cls;
    s32 w1C, flags; u8 p24[12];
} Damage_003DABC8;
extern Camera_003DABC8 game_camera_us;
extern u8 item_weapon_rows_us[];
extern Weapon_003DABC8 weapon_table_l01_us[];
extern u8 *ball_touched_mobys_us[];
extern s32 carry_platform_us;
__asm__(".extern D_L01_001E24B0, 16");
extern s32 D_L01_001DDBF0_003D9008;
void qwack_duck_v5_explode_us(u8 *self) {
    extern f32 func_0037E250(f32, f32);
    extern f32 func_0037E2A8(void);
    extern void func_0037E4B8(void *, f32, f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern void particle_spawn_growing_puff(void *, void *, u32, u32, s32, f32);
    extern f32 func_00388A28(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 func_00389380(f32, f32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern void particle_spawn_ash_flake_us(void *, void *, s32);
    extern void func_L01_003D46A8(void *, s32, s32, s32, s32, f32, f32);
    extern void flutter_piece_spawn(void *, void *, void *);
    extern void *func_L01_0032FE90(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
        s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern s32 func_0039FE80(s32, s32, void *);
    extern s32 func_003CF790(void *, s32, f32, void *, s32);
    extern void func_00388830(void *, void *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void damage_queue(void *, void *);
    extern void light_remove(s32);
    extern void func_003BD360(void *);
    vu0_v4 velocity, position;
    Damage_003DABC8 damage;
    u8 *vars = *(u8 **)(self + 0x68);
    s32 i, count;

    u8 **list;
    for (i = 29; i >= 0; --i) {
        f32 speed, yaw, pitch;
        speed = func_0037E250(0.0f, 0.37f);
        yaw = func_0037E2A8();
        func_0037E4B8(&position, speed, yaw, func_0037E2A8());
        position.z += func_0037E250(0.35f, 0.6f);
        vec_add_ba(&position, &position, self + 0x10);
        speed = func_0037E250(0.00250000018f, 0.0200000014f);
        yaw = func_0037E2A8();
        func_0037E4B8(&velocity, speed, yaw, func_0037E2A8());
        particle_spawn_growing_puff(&position, &velocity, 0x4F7F7F7F, 0x202020, func_0037E208(30, 57), 150000.0f);
    }
    {
    u8 *place = self + 0x10;
    for (i = 49; i >= 0; --i) {
        f32 yaw, speed, pitch, angle;
        yaw = func_00388A28(game_camera_us.x - *(f32 *)(self + 0x10), game_camera_us.y - *(f32 *)(self + 0x14));
        rand_range_signed(1.0f, 2.0f);
        velocity.x = *(f32 *)(self + 0x10) + rand_range_signed(0.0f, 0.15f);
        velocity.y = *(f32 *)(self + 0x14) + rand_range_signed(0.0f, 0.15f);
        velocity.z = *(f32 *)(self + 0x18) + rand_range_signed(0.0f, 0.15f);
        speed = func_0037E250(3.0f, 7.0f);
        pitch = rand_range_signed(0.0f, 2.6179938316345215f);
        speed *= 0.0166666675f;
        angle = func_00389380(yaw, pitch);
        position.x = func_00388960(angle) * speed;
        position.y = func_00388978(angle) * speed;
        position.z = 0.0f;
        position.z = func_0037E250(5.0f, 10.0f) * 0.0166666675f;
        particle_spawn_ash_flake_us(&velocity, &position, 0xAA);
    }
    func_L01_003D46A8(self, 0x4E, 0x4F, 10, 1, 1.5f, 1.2f);
    for (i = 9; i >= 0; --i) {
        f32 speed, yaw, pitch;
        speed = func_0037E250(0.0f, 0.35f);
        yaw = func_0037E2A8();
        func_0037E4B8(&position, speed, yaw, func_0037E2A8());
        position.z += 0.25f;
        vec_add_ba(&position, &position, self + 0x10);
        { f32 next_speed = func_0037E250(0.0500000045f, 0.100000009f);
        f32 next_yaw = func_0037E2A8();
        func_0037E4B8(&velocity, next_speed, next_yaw, 1.2217304706573486f); }
        velocity.z = func_0037E250(3.0f, 5.0f) * 0.0166666675f;
        flutter_piece_spawn(self, &position, &velocity);
    }
    func_L01_0032FE90(place, 1, 25, 20, 20, 20, 45, 2, 0.8f, 0.0f, 0.0f, 0.0f,
        0, 1, 1, 0, 0, 0, 0x10000, carry_platform_us, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    func_0039FE80(3, 0, self);
    count = func_003CF790(place, 0, 3.0f, self, 0);
    if (count > 0) {
        s32 remaining;
        list = ball_touched_mobys_us;
        remaining = count;
        do {
            u8 *moby = *list;
            if ((*(u8 **)(moby + 0x24))[0x46] == 5 || (*(u16 *)(moby + 0x34) & 0x4000)) {
                vec_sub_ba(&velocity, moby + 0x10, self + 0x10);
                func_00388830(&velocity, &velocity, 1.0f);
                func_00388830(&damage, &damage, 1.0f);
                damage_info_fill(&damage, self, 0x1010000, ((Weapon_003DABC8 *)((u32)weapon_table_l01_us + item_weapon_rows_us[0x8F] * sizeof(Weapon_003DABC8)))->power * 0.2f, &velocity);
                damage.flags = 1;
                *(vu0_q *)&damage.direction = *(vu0_q *)&velocity;
                damage.direction.w = 5627.9248046875f;
                damage.kind = 5;
                damage.mode = 3;
                damage.cls = *(u16 *)(moby + 0xAA);
                damage_queue(moby, &damage);
            }
            --remaining;
            ++list;
        } while (remaining);
    }
    if (*(s32 *)(vars + 0x30) != -1) {
        light_remove(*(s32 *)(vars + 0x30));
        *(s32 *)(vars + 0x30) = -1;
    }
    D_L01_001DDBF0_003D9008 = 1;
    *(s32 *)blitzer_duck_swarm_timer_us = 60;
    func_003BD360(self);
    }
}
/* localdecomp:end func_L01_003D9008 */
