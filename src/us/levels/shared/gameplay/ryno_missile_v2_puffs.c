#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003DE1D8 (src/levels/shared/L01_003D9510.c). */
#include "common.h"
#include "vu0.h"
extern void func_003886E8(void *, void *, f32);
extern f32 func_0037E250(f32, f32);
extern void func_00388830(void *, void *, f32);
#include "vu0.h"
extern u8 *particle_type_textures_us[];
extern f32 func_0037E250(f32, f32);
#include "vu0.h"
extern vu0_v4 hero_gravity_down_us;
#include "vu0.h"
extern vu0_v4 hero_gravity_down_us;
#include "vu0.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "vu0.h"
extern void func_003886E8(void *, void *, f32);


/* localdecomp:start func_L01_003DC5B0 */
#include "vu0.h"
extern vu0_v4 hero_gravity_down_us;
extern s32 D_L01_001DF580;
extern u8 *D_L01_001DF584;
__asm__(".extern D_L01_001DF580, 4");
__asm__(".extern D_L01_001DF584, 4");
void ryno_missile_v2_puffs_us(u8 *self, vu0_q *source) {
    extern void func_00388830(void *, void *, f32);
    extern void func_003886E8(void *, void *, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 func_0037E250(f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern s32 func_0013D3E0(void);
    extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, u32, s32, f32, f32, f32, f32, f32);
    vu0_v4 input;
    vu0_v4 velocity;
    vu0_v4 position;
    vu0_v4 step;
    f32 length;
    u8 *state;
    s32 count, i;
    *(vu0_q *)&input = *source;
    state = *(u8 **)(self + 0x68);
    length = *(f32 *)(state + 0x68);
    *(vu0_q *)&position = *(vu0_q *)&input;
    vec_sub_ab(&step, self + 0x10, &input);
    count = (s32)(length / 0.1f) / 4;
    func_00388830(&step, &step, length / count);
    for (i = 0; i < count; i++) {
        s32 kind = (s32)rand_range_signed(1.0f, 3.0f);
        s32 life;
        s32 texture;
        f32 size;
        u32 color;
        u8 *particle;
        f32 r = func_0037E250(0.2f, 1.0f);
        func_003886E8(&velocity, &hero_gravity_down_us, -(r * 0.0166666675f));
        life = func_0037E208(20, 40);
        size = func_0037E250(200.0f, 1000.0f);
        if (func_0013D3E0() & 2) { texture = 80; color = 0x204080; }
        else { texture = 80; color = 0x4080FF; }
        particle = particle_spawn_ember_us(&position, &velocity, (life), texture, color, kind, 21000.0f, size, 1.0f, 0.0f, 1.0f);
        vec_add_ab(&position, &position, &step);
        if (particle) {
            particle[2] = *(u8 *)((s32)particle_type_textures_us[D_L01_001DF580] + (s32)D_L01_001DF584);
            particle[3] = texture == 64 ? 0x48 : 0x44;
        }
    }
}
/* localdecomp:end func_L01_003DC5B0 */
