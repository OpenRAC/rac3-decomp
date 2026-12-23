#include "common.h"
#include "names/us/levels/level_18.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L18_0033F208 (src/levels/shared/L18_0033F208.c) */
#include "vu0.h"

/* localdecomp:start func_L18_0033E9A8 */
typedef struct VehicleMissileMoby VehicleMissileMoby;
typedef struct {
    u8 pad0[4];
    f32 pitch_rate, yaw_rate;
    u8 padC[0x18];
    s32 timer;
    VehicleMissileMoby *target;
    f32 speed;
} VehicleMissileVars;
struct VehicleMissileMoby {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0x48];
    VehicleMissileVars *vars;
    u8 pad6C[0x4C];
    VehicleMissileMoby *owner;
    u8 hit;
    u8 padBD[3];
    vu0_v4 direction;
    u8 padD0[0x24];
    f32 pitch, yaw;
};
typedef struct { u8 pad0[0x10]; f32 height; } VehicleMissileAimInfo;
typedef struct {
    u8 pad0[0x18];
    VehicleMissileMoby *moby;
    s32 count;
    vu0_v4 pos;
} VehicleMissileCollResult;
extern u8 *vehicle_shot_trail_texture_us[];
extern s32 hero_moby[];
extern VehicleMissileCollResult collision_result_l18_us;
extern u8 D_L18_001D6700_0033E9A8;
__asm__(".extern D_L18_001D6700_0033E9A8, 64");
void vehicle_missile_update_us(VehicleMissileMoby *moby) {
    extern void func_003BEBF8(f32 *, f32, f32);
    extern void func_00388830(void *, void *, f32);
    extern VehicleMissileAimInfo *func_0037E0B8(void *);
    extern f32 func_00388A28(f32, f32);
    extern f32 func_00388800(void *, void *);
    extern void angle_approach(f32 *, f32 *, f32, f32, f32, f32, s32);
    extern f32 func_0037E250(f32, f32);
    extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, u32, s32, f32, f32, f32, f32, f32);
    extern void func_003888C8(void *, void *, void *);
    extern f32 func_0037E2A8(void);
    extern void func_00389158(void *, void *, void *, f32);
    extern s32 particle_spawn_trailing_spark(void *, void *, u32, u32, s32, s32, f32);
    extern s32 func_003CE740(void *, void *, s32, s32, s32);
    extern s32 func_00388398(void *);
    extern void func_003BD360(void *);
    extern void blast_pieces_spawn_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
        f32, f32, f32, f32, f32, f32, f32);
    vu0_v4 velocity;
    vu0_v4 v;
    vu0_v4 temp;
    vu0_v4 rotation;
    vu0_v4 *temp_ptr;
    vu0_v4 *pos;
    VehicleMissileVars *vars;
    VehicleMissileAimInfo *target;
    f32 yaw, pitch;
    f32 scale;
    u8 *particle;
    vars = moby->vars;
    func_003BEBF8(&vars->speed, 1.1666667461395264f, 0.02777777798473835f);
    func_00388830(&velocity, &moby->direction, vars->speed);
    if (vars->target) {
        target = func_0037E0B8(vars->target);
        if (target) {
            *(vu0_q *)&v = *(vu0_q *)&vars->target->pos;
            v.z += target->height;
            yaw = func_00388A28(v.x - moby->pos.x, v.y - moby->pos.y);
            scale = func_00388800(&v, &moby->pos);
            pitch = func_00388A28(scale, moby->pos.z - v.z);
            angle_approach(&moby->yaw, &vars->yaw_rate, yaw, 0.0053329505026340485f, 0.0053329505026340485f, 0.0581776462495327f, 0);
            angle_approach(&moby->pitch, &vars->pitch_rate, pitch, 0.0053329505026340485f, 0.0053329505026340485f, 0.0581776462495327f, 0);
        }
    }
    pos = &moby->pos;
    *(vu0_q *)&temp = 0;
    temp.x = func_0037E250(-1.0f, 1.0f);
    temp.y = func_0037E250(-1.0f, 1.0f);
    temp.z = func_0037E250(-1.0f, 1.0f);
    *(vu0_q *)&v = *(vu0_q *)&temp;
    scale = func_0037E250(0.1f, 0.2f) * 0.01666666753590107f;
    func_00388830(&v, &v, scale);
    temp_ptr = &temp;
    scale = -func_0037E250(0.0016666668234393f, 0.01666666753590107f);
    func_00388830(temp_ptr, &velocity, scale);
    vec_add_ab(&v, &v, &temp);
    scale = func_0037E250(0.0f, 1.0f) * vars->speed;
    func_00388830(temp_ptr, &velocity, scale);
    vec_add_ab(&temp, &temp, &moby->pos);
    particle = particle_spawn_ember_us(temp_ptr, &v, 60, 127, 0x606060, 3, 40000.0f, 1000.0f, 1.0f, -0.00019999999494757503f, 0.0f);
    if (particle) {
        particle[2] = vehicle_shot_trail_texture_us[0][0];
        particle[3] = 0x44;
    }
    particle_spawn_ember_us(pos, &v, 6, 127, 0xB0B0B0, 3, 40000.0f, 1000.0f, 1.0f, -0.00039999998989515007f, 0.0f);
    *(vu0_q *)&rotation = 0;
    rotation.z = 0.02f;
    func_003888C8(&rotation, &rotation, &moby->direction);
    scale = func_0037E2A8();
    func_00389158(&rotation, &rotation, &moby->direction, scale);
    particle_spawn_trailing_spark(temp_ptr, &rotation, 0x4F007FFF, 0x1FFFFFFF, 5, 1, 20000.0f);
    *(vu0_q *)&v = *(vu0_q *)&moby->pos;
    vec_add_ab(&moby->pos, &moby->pos, &velocity);
    if (moby->pos.x < 0.0f || moby->pos.y < 0.0f || moby->pos.z < 0.0f) {
        func_003BD360(moby);
        return;
    }
    if (func_003CE740(&v, &moby->pos, 0, hero_moby[0], 0)) {
        if (collision_result_l18_us.moby) {
            if (collision_result_l18_us.moby != moby->owner) {
                moby->hit = 2;
                *(vu0_q *)&moby->pos = *(vu0_q *)&collision_result_l18_us.pos;
            }
        } else if (collision_result_l18_us.count > 0) {
            moby->hit = 1;
            *(vu0_q *)&moby->pos = *(vu0_q *)&collision_result_l18_us.pos;
        }
    } else if (func_00388398(&vars->timer)) {
        func_003BD360(moby);
        return;
    }
    if (moby->hit) {
        blast_pieces_spawn_us(moby, &D_L18_001D6700_0033E9A8, 0, 0, 3, 16, -1, 0, 0, -1, 0, 0x1010000,
            2.0f, 6.0f, 1.0f, 0.5f, 9.0f, 1.0f, 15.0f);
        func_003BD360(moby);
    }
}
/* localdecomp:end func_L18_0033E9A8 */
