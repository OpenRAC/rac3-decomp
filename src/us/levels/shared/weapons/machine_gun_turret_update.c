#include "common.h"
#include "names/us/levels/level_12.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L12_003D7BE8 (src/levels/shared/L12_003D7BE8.c) */
typedef struct { u8 pad[0x60]; u8 x60; } TurretShieldVars;
typedef struct { u8 pad[0x68]; TurretShieldVars *x68; } TurretShieldMoby;
typedef struct { u8 pad[0x70]; u8 x70[0x100]; s32 x170; u8 pad174[0x18C - 0x174]; TurretShieldMoby *x18C; } TurretHitVars;
typedef struct { u8 pad[0xA8]; u8 xA8; } HitTurretMoby;

/* localdecomp:start func_L12_003D5E08 */
#include "vu0.h"

typedef int u128_003D7BE8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003D7BE8;
typedef struct { V4_003D7BE8 r[4]; } TurretJointMatrix;
typedef struct {
    u8 pad0[0x130];
    V4_003D7BE8 x130;
    u8 pad140[0x14C - 0x140];
    s16 x14C;
    u8 pad14E[0x174 - 0x14E];
    s32 x174;
    u8 pad178[0x17C - 0x178];
    s32 x17C;
    u8 pad180[0x190 - 0x180];
    f32 x190;
    f32 x194;
    s32 x198;
    f32 x19C;
    u8 pad1A0[0x220 - 0x1A0];
    u8 x220[0x284 - 0x220];
    f32 x284;
} Vars_003D7BE8;
typedef struct {
    u8 pad0[0x20];
    u8 x20;
    u8 pad21[0x43 - 0x21];
    u8 x43;
    u8 pad44[0x60 - 0x44];
    u8 x60;
    u8 pad61[0x68 - 0x61];
    Vars_003D7BE8 *x68;
    u8 pad6C[0x96 - 0x6C];
    u16 x96;
} MachineGunTurretMoby;
typedef struct {
    u8 pad0[0xD0];
    u8 xD0;
    u8 padD1[0xDC - 0xD1];
    void *xDC;
} TurretSoundSlot;

extern u8 sound_slots_base_us[];
extern u8 D_L12_001D6700_003D5E08[] __attribute__((section(".sdata")));
extern f32 machine_gun_turret_max_spin_us;
extern f32 machine_gun_turret_spin_up_step_us;
extern f32 machine_gun_turret_spin_down_step_us;
extern s32 D_L12_001DF0D4_003D5E08;
extern s32 D_L12_001DF0D8_003D5E08;
extern s32 D_L12_001DF0DC_003D5E08;
extern s32 D_L12_001DF0E0_003D5E08;
extern s32 D_L12_001DF0E4_003D5E08;
extern s32 machine_gun_turret_smoke_size_us;
extern s32 machine_gun_turret_smoke_growth_us;
extern f32 machine_gun_turret_smoke_speed_us;
extern s32 machine_gun_turret_smoke_count_us;
extern s32 machine_gun_turret_smoke_additive_us;
extern f32 machine_gun_turret_smoke_spread_min_us;
extern f32 machine_gun_turret_smoke_spread_max_us;
extern f32 machine_gun_turret_smoke_rise_min_us;
extern f32 machine_gun_turret_smoke_rise_max_us;
extern f32 machine_gun_turret_bolt_speed_us;
extern f32 machine_gun_turret_bolt_max_step_us;
extern f32 machine_gun_turret_flash_scale_us;
extern f32 machine_gun_turret_muzzle_damage_radius_us;
extern s32 level_frame_counter_rilgar_us;
__asm__(".extern D_L12_001DF058, 4");
__asm__(".extern D_L12_001DF05C, 4");
__asm__(".extern D_L12_001DF060, 4");
__asm__(".extern D_L12_001DF0D4_003D5E08, 4");
__asm__(".extern D_L12_001DF0D8_003D5E08, 4");
__asm__(".extern D_L12_001DF0DC_003D5E08, 4");
__asm__(".extern D_L12_001DF0E0_003D5E08, 4");
__asm__(".extern D_L12_001DF0E4_003D5E08, 4");
__asm__(".extern D_L12_001DF0E8, 4");
__asm__(".extern D_L12_001DF0EC, 4");
__asm__(".extern D_L12_001DF0F0, 4");
__asm__(".extern D_L12_001DF0F4, 4");
__asm__(".extern D_L12_001DF0F8, 4");
__asm__(".extern D_L12_001DF0FC, 4");
__asm__(".extern D_L12_001DF100, 4");
__asm__(".extern D_L12_001DF104, 4");
__asm__(".extern D_L12_001DF108, 4");
__asm__(".extern D_L12_001DF10C, 4");
__asm__(".extern D_L12_001DF110, 4");
__asm__(".extern D_L12_001DF114, 4");
__asm__(".extern D_L12_001DF118, 4");

extern s32 turret_l12_init(void *, void *);
extern void turret_remove(void *, s32);
extern void turret_find_target(void *, void *, s32);
extern void machine_gun_turret_aim(void *);
extern void turret_muzzle_flash_draw(void *);
extern s32 moby_state_entered(void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_0039FB08(s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern f32 func_00389380(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void draw_callback_add(void *, void *);
extern void func_003BDA38(void *, s32, void *);
extern f32 func_0037E250(f32, f32);
extern void func_00388830(void *, void *, f32);
extern u8 *particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_003BD9A0(void *, s32, void *);
extern void laser_bolt_spawn(void *, void *, void *, s32, void *, s32, u32, f32, f32);
extern void particle_spawn_sparkle(void *, f32, s32, f32, s32, s32, s32, void *, f32, s32);
extern void particle_spawn_burst(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
extern f32 vec_distance_squared(void *, void *);
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern void moby_set_triggered(void *, s32);

void machine_gun_turret_update_us(MachineGunTurretMoby *o) {
    Vars_003D7BE8 *v = o->x68;
    TurretSoundSlot *e;
    s32 h;
    f32 f;
    s32 i;
    V4_003D7BE8 pos;
    V4_003D7BE8 dir;
    V4_003D7BE8 rnd;
    TurretJointMatrix m;
    V4_003D7BE8 end;
    V4_003D7BE8 start;
    V4_003D7BE8 at;

    if (o->x20 == 0 && turret_l12_init(o, v) == 0) {
        return;
    }
    if (turret_take_hits((HitTurretMoby *)o, (TurretHitVars *)v) == 0) {
        turret_remove(o, 1);
        return;
    }
    switch (o->x20) {
    case 1:
        if (moby_state_entered(o)) {
            func_003BE4F0(o, 1, 0, 15);
        }
        h = v->x17C;
        if (h != -1) {
            e = (TurretSoundSlot *)(sound_slots_base_us + h * 0x80);
            if (e->xDC == o && e->xD0 != 0) {
                func_0039FB08(h);
            }
        }
        v->x17C = -1;
        turret_find_target(o, v, 0);
        machine_gun_turret_aim(o);
        if (v->x14C != 0) {
            moby_set_state(o, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(o)) {
            func_003BE4F0(o, 2, 0, 5);
        }
        turret_find_target(o, v, 1);
        if (o->x60 & 2) {
            func_003BE4F0(o, 3, 0, 5);
            moby_set_state(o, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(o)) {
            if (v->x17C == -1 || ((TurretSoundSlot *)(sound_slots_base_us + v->x17C * 0x80))->xDC != o
                || ((TurretSoundSlot *)(sound_slots_base_us + v->x17C * 0x80))->xD0 == 0) {
                v->x17C = func_0039FE80(0, 4, o);
            }
        }
        if (o->x43 != 3) {
            func_003BE4F0(o, 3, 0, 10);
        }
        turret_find_target(o, v, 1);
        machine_gun_turret_aim(o);
        v->x190 += machine_gun_turret_spin_up_step_us;
        if (machine_gun_turret_max_spin_us <= v->x190) {
            v->x190 = machine_gun_turret_max_spin_us;
            moby_set_state(o, 5, -1);
        }
        v->x284 = v->x194 = func_00389380(v->x194, v->x190);
        joint_layer_drive(o, v->x220, 2, 0.0299999993f, 0.300000012f);
        if (v->x14C == 0) {
            moby_set_state(o, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(o)) {
            func_003BE4F0(o, 1, 0, 15);
        }
        turret_find_target(o, v, 1);
        machine_gun_turret_aim(o);
        v->x190 -= machine_gun_turret_spin_down_step_us;
        if (v->x190 <= 0.0f) {
            v->x190 = 0.0f;
            moby_set_state(o, 1, -1);
        }
        v->x284 = v->x194 = func_00389380(v->x194, v->x190);
        joint_layer_drive(o, v->x220, 2, 0.0299999993f, 0.300000012f);
        h = v->x17C;
        if (h != -1) {
            e = (TurretSoundSlot *)(sound_slots_base_us + h * 0x80);
            if (e->xDC == o && e->xD0 != 0) {
                func_0039FB08(h);
            }
        }
        v->x17C = -1;
        if (v->x14C != 0) {
            moby_set_state(o, 3, -1);
        }
        break;
    case 5:
        o->x96++;
        if (o->x43 != 3) {
            func_003BE4F0(o, 3, 0, 10);
        }
        turret_find_target(o, v, 1);
        machine_gun_turret_aim(o);
        v->x284 = v->x194 = func_00389380(v->x194, v->x190);
        joint_layer_drive(o, v->x220, 2, 0.0299999993f, 0.300000012f);
        if (v->x198 != 0) {
            draw_callback_add(turret_muzzle_flash_draw, o);
        }
        if (v->x14C == 0) {
            moby_set_state(o, 4, -1);
        } else {
            func_003BDA38(o, 3, &pos);
            for (i = 0; i < machine_gun_turret_smoke_count_us; i++) {
                *(u128_003D7BE8 *)&rnd = 0;
                rnd.x = func_0037E250(machine_gun_turret_smoke_spread_min_us, machine_gun_turret_smoke_spread_max_us);
                rnd.y = func_0037E250(machine_gun_turret_smoke_spread_min_us, machine_gun_turret_smoke_spread_max_us);
                rnd.z = func_0037E250(machine_gun_turret_smoke_rise_min_us, machine_gun_turret_smoke_rise_max_us);
                dir = rnd;
                func_00388830(&dir, &dir, machine_gun_turret_smoke_speed_us * 0.0166666675f);
                particle_spawn_smoke_puff(&pos, &dir,
                                  (D_L12_001DF0E0_003D5E08 << 24) | (D_L12_001DF0DC_003D5E08 << 16) | (D_L12_001DF0D8_003D5E08 << 8) | D_L12_001DF0D4_003D5E08,
                                  (D_L12_001DF0DC_003D5E08 << 16) | (D_L12_001DF0D8_003D5E08 << 8) | D_L12_001DF0D4_003D5E08,
                                  D_L12_001DF0E4_003D5E08, machine_gun_turret_smoke_size_us, machine_gun_turret_smoke_growth_us, machine_gun_turret_smoke_additive_us);
            }
            if (o->x96 >= 11) {
                v->x198 = 5;
                o->x96 = 0;
                func_003BD9A0(o, 3, &m);
                dir = m.r[1];
                rnd = m.r[3];
                func_00388830(&dir, &dir, machine_gun_turret_bolt_speed_us * 0.0166666675f);
                start = m.r[3];
                at = m.r[3];
                vec_add_ab(&end, &start, &dir);
                laser_bolt_spawn(&start, &dir, o, 0, 0, -1, 0xFFFFFFFF, machine_gun_turret_bolt_max_step_us, v->x19C);
                particle_spawn_sparkle(&at, machine_gun_turret_flash_scale_us * 7.0f, 9, 0.1f, 0xBF204080, 2, 1, D_L12_001D6700_003D5E08, 0.0f, 1);
                particle_spawn_sparkle(&at, machine_gun_turret_flash_scale_us * 5.0f, 9, 0.1f, 0xBF2040A0, 2, -1, D_L12_001D6700_003D5E08, 0.0f, 1);
                particle_spawn_sparkle(&at, machine_gun_turret_flash_scale_us * 3.5f, 9, 0.1f, 0xC0FFFFFF, 2, 1, D_L12_001D6700_003D5E08, 0.0f, 1);
                particle_spawn_sparkle(&at, machine_gun_turret_flash_scale_us * 2.5f, 9, 0.1f, 0xB0FFFFFF, 2, -1, D_L12_001D6700_003D5E08, 0.0f, 1);
                particle_spawn_burst(&at, 7, 1.08f, 0.84000003f, 0x46787878, 2, 2, D_L12_001D6700_003D5E08, 0, 2, 6, 1);
                particle_spawn_burst(&at, 10, 2.0400002f, 0.84000003f, 0x46787878, 2, -1, D_L12_001D6700_003D5E08, 1, 2, 6, 1);
                particle_spawn_burst(&at, 10, 2.4f, 1.8000001f, 0x2D787878, 2, 1, D_L12_001D6700_003D5E08, 1, 2, 6, 1);
            }
            if ((level_frame_counter_rilgar_us & 0xF) == (((s32)o >> 8) & 0xF)) {
                f = machine_gun_turret_muzzle_damage_radius_us * machine_gun_turret_muzzle_damage_radius_us;
                if (vec_distance_squared(&pos, &v->x130) < f) {
                    ball_damage_pushed((u8 *)o, (u8 *)&v->x130, 0x10001, 1, 1, 0, 0.5f, v->x19C * 3.0f, 1.0f);
                }
            }
        }
        break;
    }
    if (v->x14C == 0 || v->x174 != 0) {
        moby_set_triggered(o, 1);
    } else {
        moby_set_triggered(o, 0);
    }
}
/* localdecomp:end func_L12_003D5E08 */
