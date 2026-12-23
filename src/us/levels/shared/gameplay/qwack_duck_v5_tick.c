#include "names/us/levels/data_01.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003D9FD0 (src/levels/shared/L01_003D9510.c). */
#include "common.h"
#include "vu0.h"

typedef int s128_3D8F20 __attribute__((mode(TI)));
typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 pad[0x6C]; f32 scale; u8 pad70[0x80]; } Row_003DD9C8;

extern s32 gravity_cylinder_mode;
extern s16 hero_on_gravity_boots_us[];
extern s32 D_L01_001D673C_003D9540;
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
extern Hero_003D9548 D_001A4BE0_003D9548;
extern f32 hero_position_us[];
extern s32 hero_moby[];
extern u8 item_weapon_rows_us[];
typedef struct {
    u8 pad0[0x6C];
    f32 damage;
    u8 pad70[0xF0 - 0x70];
} Row_003D9548;
extern Row_003D9548 D_L01_002C5600_003D9548[];
extern vu0_v4 cutting_wave_strand_points_tip6 __attribute__((section(".sdata")));
extern u8 D_L01_001E2430[] __attribute__((section(".sdata")));
extern s32 func_L01_003D9540_003D9548(void);
extern s32 func_L01_003D9510(void);
extern s32 func_L01_003D8420(void *);
extern void func_L01_003DB588(u8 *);
extern void func_L01_003DAAE0(void *);
extern s32 func_00388398(void *);
extern void func_L01_004450F0_003D9548(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern u8 *fe_func_00382348_003D9548(void *);
extern void func_003886E8(void *, void *, f32);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_00448340(void *, void *, void *, f32, f32, f32);
extern f32 fe_func_0038D160(f32, f32);
extern f32 func_L01_00448890(void *, f32, void *, f32, f32, f32, s32);
extern s32 fe_func_003A52A0(s32, s32, void *);
extern void func_L01_00446780(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern BlitzerDuckMoby *target_search_level(void *, f32, f32, f32, f32, s32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern f32 func_0037E250(f32, f32);
extern f32 func_L01_004395E0(void *);
extern f32 fe_func_0038CF38(void *, void *);
extern void fe_func_0038CF68(void *, void *, f32);
extern f32 fe_func_0038CF00(void *, void *);
extern void func_L01_00404808(void (*)(u8 *), void *);


/* localdecomp:start func_L01_003D8420 */
typedef struct { f32 r,g,b,padC,x,y,z,radius; } DuckLightSlot;
extern DuckLightSlot light_slots_us[];
s32 func_L01_003D8420(void *self) {
    u8 *obj = self;
    extern void blob_shadow_add(void *, f32);
    extern s32 light_add(void *, f32, f32, u32);
    extern f32 func_00389380(f32, f32);
    extern f32 func_00388978(f32);
    extern s32 func_003894A0(s32, s32, f32);
    extern u8 *func_0037E0B8(void *);
    extern void moby_set_state(void *, s32, s32);
    extern void blitzer_duck_particles(void *);
    extern void qwack_duck_v5_explode_us(void *);
    vu0_v4 pos;
    vu0_v4 targetpos;
    u8 *state = *(u8 **)(obj + 0x68);
    u8 *objpos;
    f32 phase, bob;
    s32 color;
    if (!state) return 1;
    objpos = obj+0x10;
    blob_shadow_add(obj, 0.6f);
    func_00388398(state + 0x4C);
    if (*(s32 *)(state + 0x30) == -1)
        *(s32 *)(state + 0x30) = light_add(objpos, 5.5f, 0.0f, 0x4080FF);
    *(vu0_q *)&pos = *(vu0_q *)(obj + 0x10);
    if (*(s32 *)(state + 0x30) >= 0) {
        ((DuckLightSlot *)((*(s32 *)(state+0x30)<<5)+(s32)light_slots_us))->x = pos.x;
        ((DuckLightSlot *)((*(s32 *)(state+0x30)<<5)+(s32)light_slots_us))->y = pos.y;
        ((DuckLightSlot *)((*(s32 *)(state+0x30)<<5)+(s32)light_slots_us))->z = pos.z;
        phase = func_0037E250(800.0f,160.0f) * 0.01745329238474369f;
        phase = func_00389380(*(f32 *)(state+0x34), phase * 0.0166666675f);
        *(f32 *)(state+0x34) = phase;
        ((DuckLightSlot *)((*(s32 *)(state+0x30)<<5)+(s32)light_slots_us))->radius = (func_00388978(phase * 0.1f) * 0.5f + 0.5f) + 3.5f;
        color = func_003894A0(0x3065FF,0x5585FF,func_00388978(*(f32 *)(state+0x34))*0.5f+0.5f);
        ((DuckLightSlot *)((*(s32 *)(state+0x30)<<5)+(s32)light_slots_us))->r = (color & 255) * 0.0078125f;
        ((DuckLightSlot *)((*(s32 *)(state+0x30)<<5)+(s32)light_slots_us))->g = ((color >> 8) & 255) * 0.0078125f;
        ((DuckLightSlot *)((*(s32 *)(state+0x30)<<5)+(s32)light_slots_us))->b = ((color >> 16) & 255) * 0.0078125f;
    }
    if (obj[0x20] != 2 && obj[0x20] != 3 && obj[0x20] != 0) {
        u8 *target;
        *(vu0_q *)&targetpos = *(vu0_q *)(obj+0x10);
        target = (u8 *)target_search_level(&targetpos,1.0471975803375244f,30.0f,-1.0f,-1.0f,0);
        *(u8 **)(state+0x28) = target;
        if (!target || (*(u16 *)(target+0x34)&2) || target[0x20] == 0xFE || target[0x20] == 0xFD ||
            !*(u8 **)(target+0x24) || (*(u8 **)(target+0x24))[0x46] != 5) goto clear_target;
        {
            u8 *data;
            *(vu0_q *)&targetpos = *(vu0_q *)(target+0x10);
            data = func_0037E0B8(*(u8 **)(state+0x28));
            if (data) {
                func_003886E8(&targetpos, *(u8 **)(state+0x28)+0xE0, *(f32 *)(data+0x10));
                vec_add_ab(&targetpos,&targetpos,*(u8 **)(state+0x28)+0x10);
            }
            if (func_003CE740(objpos,&targetpos,2,obj,0)) {
                *(u8 **)(state+0x28) = 0;
                moby_set_state(obj,3,-1);
                if (obj[0x43] != 3) func_003BE4F0(obj,3,0,0);
            } else {
                moby_set_state(obj,2,-1);
                func_003BE4F0(obj,5,0,10);
            }
        }
        goto search_done;
clear_target:
        *(u8 **)(state+0x28) = 0;
    }
search_done:
    if (obj[0x20] == 2) {
        *(f32 *)(state+0xC) = func_00389380(*(f32 *)(state+0xC),*(f32 *)(state+8));
        bob = func_00388978(*(f32 *)(state+0xC));
        bob *= func_0037E250(0.01f,0.03f);
        *(f32 *)(obj+0x18) += bob;
    } else {
        *(f32 *)(state+0xC) = func_00389380(*(f32 *)(state+0xC),*(f32 *)(state+8));
        bob = func_00388978(*(f32 *)(state+0xC));
        bob *= func_0037E250(0.0025f,0.0075f);
        *(f32 *)(obj+0x18) += bob;
    }
    blitzer_duck_particles(obj);
    if (*(s32 *)(state+0x3C) >= 11) qwack_duck_v5_explode_us(obj);
    return 0;
}
/* localdecomp:end func_L01_003D8420 */
