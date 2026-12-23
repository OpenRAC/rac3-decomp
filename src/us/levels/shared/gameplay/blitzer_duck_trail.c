#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_003DB200 (src/levels/shared/L01_003D9510.c): 0.02 -> 0.0166667, frame count not scaled by 5/6 */
#include "vu0.h"

typedef int s128_3D8F20 __attribute__((mode(TI)));
typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 pad[0x6C]; f32 scale; u8 pad70[0x80]; } Row_003DD9C8;

typedef struct BlitzerDuckMoby BlitzerDuckMoby;
typedef struct {
    u8 pad0[0x46];
    u8 type;
} Class_003D9548;
struct BlitzerDuckMoby {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[3];
    Class_003D9548 *cls;
    u8 pad28[0x34 - 0x28];
    u16 flags;
    u8 pad36[0x42 - 0x36];
    u8 anim_state;
    u8 anim;
    u8 pad44[0x68 - 0x44];
    struct BlitzerDuckVars *vars;
    u8 pad6C[0x98 - 0x6C];
    s32 w98;
    u8 pad9C[0xC0 - 0x9C];
    u128_t m[3];
    u8 padF0[8];
    f32 rot;
};
typedef struct BlitzerDuckVars {
    u8 pad0[0x14];
    f32 speed;
    BlitzerDuckMoby *home;
    f32 turn;
    u8 pad20[0x28 - 0x20];
    BlitzerDuckMoby *target;
    u8 pad2C[0x3C - 0x2C];
    s32 count;
    u8 pad40[0x48 - 0x40];
    s32 synced;
    s32 sound;
} BlitzerDuckVars;
typedef struct {
    u8 pad0[0x80];
    f32 x;
    f32 y;
    u8 pad88[0x25C0 - 0x88];
    BlitzerDuckMoby *ride;
} Hero_003D9548;
typedef struct {
    u8 pad0[0x6C];
    f32 damage;
    u8 pad70[0xF0 - 0x70];
} Row_003D9548;
extern void fe_func_0038CE20(void *, void *, f32);
extern f32 fe_func_003824E0(f32, f32);
extern void fe_func_0038CF68(void *, void *, f32);
typedef struct { f32 r,g,b,padC,x,y,z,radius; } DuckLightSlot;
#include "vu0.h"
typedef int Q_003DA3F0 __attribute__((mode(TI)));
typedef vu0_v4 V_003DA3F0;
extern u8 *particle_type_textures_us[];
extern f32 fe_func_003824E0(f32, f32);
typedef struct { u8 p0[0x140]; f32 x, y; } Camera_003DABC8;
typedef struct { u8 p0[0x6C]; f32 power; u8 p70[0xF0 - 0x70]; } Weapon_003DABC8;
typedef struct {
    vu0_v4 direction;
    u8 p10[8]; u8 kind, mode; u16 cls;
    s32 w1C, flags; u8 p24[12];
} Damage_003DABC8;

/* localdecomp:start func_L01_003D9640 */
#include "vu0.h"
extern vu0_v4 hero_gravity_down_us;
void blitzer_duck_trail(u8 *obj, vu0_q *position) {
    extern void fe_func_0038CF68(void *, void *, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 fe_func_003824E0(f32, f32);
    extern void fe_func_0038CE20(void *, void *, f32);
    extern s32 fe_func_00382498(s32, s32);
    extern s32 func_0013D3E0(void);
    extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    vu0_v4 input;
    vu0_v4 velocity;
    vu0_v4 pos;
    vu0_v4 delta;
    s32 count, frames, mode, intensity;
    s32 i;
    u32 color;
    f32 speed;
    *(vu0_q *)&input = *position;
    *(vu0_q *)&pos = *(vu0_q *)&input;
    vec_sub_ab(&delta, obj + 0x10, &input);
    fe_func_0038CF68(&delta, &delta, 0.1f);
    i = 9;
    while (i >= 0) {
        u8 *particle;
        {
            f32 n = rand_range_signed(1.0f, 3.0f);
            count = n;
        }
        {
            f32 scale = fe_func_003824E0(0.2f, 1.0f);
            fe_func_0038CE20(&velocity, &hero_gravity_down_us, -(scale * 0.016666668f));
        }
        frames = fe_func_00382498(30, 55);
        {
            f32 s = fe_func_003824E0(200.0f, 1000.0f);
            speed = s;
        }
        {
            s32 r = func_0013D3E0();
            if (r & 2) { color = 0x104080; intensity = 64; speed += speed; }
            else { color = 0x4080FF; intensity = 80; }
        }
        particle = particle_spawn_ember_us(&pos, &velocity, frames, intensity, color, count, 31500.001953125f, speed, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&pos, &pos, &delta);
        if (particle) {
            u8 *tex = particle_type_textures_us[0x17];
            particle[2] = tex[0];
            particle[3] = intensity == 80 ? 0x48 : 0x44;
        }
        i--;
    }
}
/* localdecomp:end func_L01_003D9640 */
