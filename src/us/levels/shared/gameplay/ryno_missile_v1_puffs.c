#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00384F48 (src/levels/shared/L01_0037EFC8.c). */
#include "common.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "vu0.h"
#include "vu0.h"
extern f32 func_0037E250(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_type_textures_us[];
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby.h"
extern void func_00388830(void *, void *, f32);
extern f32 func_0037E250(f32, f32);
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby.h"
extern u8 hero_gravity_down_us[];
extern u8 *particle_type_textures_us[];
extern f32 func_0037E250(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void func_00388830(void *, void *, f32);
extern void func_003886E8(vu0_q *, vu0_q *, f32);
extern s32 func_0037E208(s32, s32);
extern s32 func_0013D3E0(void);
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/weapon.h"
typedef int u128_384E68 __attribute__((mode(TI)));
extern void func_003886E8(u128_384E68 *out, u128_384E68 *in, f32 scale);


/* localdecomp:start func_L01_00383DA0 */
#include "vu0.h"
extern u8 *particle_type_textures_us[];
extern u8 hero_gravity_down_us[];
extern s32 ryno_missile_puff_texture_type_us;
extern s32 ryno_missile_puff_texture_frame_us;
__asm__(".extern D_L01_001DDDC0, 4");
__asm__(".extern D_L01_001DDDC4, 4");
extern void func_00388830(void *, void *, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern s32 func_0013D3E0(void);
extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

void ryno_missile_v1_puffs_us(u8 *m, u128_384E68 *input) {
    u128_384E68 v[4];
    f32 distance;
    s32 count, i, spin, life, color, alpha;
    f32 size, speed;
    u8 *particle;

    v[0] = *input;
    distance = *(f32 *)(*(u8 **)(m + 0x68) + 0x18);
    v[2] = v[0];
    count = (s32)(distance / 0.1f) / 4;
    vec_sub_ab(&v[3], m + 0x10, &v[0]);
    func_00388830(&v[3], &v[3], distance / count);
    for (i = 0; i < count; i++) {
        spin = rand_range_signed(1.0f, 3.0f);
        speed = func_0037E250(0.2f, 1.0f) * 0.0166666675f;
        func_003886E8(&v[1], (u128_384E68 *)hero_gravity_down_us, -speed);
        life = func_0037E208(30, 50);
        size = func_0037E250(200.0f, 1000.0f);
        if (func_0013D3E0() & 2) {
            alpha = 0x50;
            color = 0x404040;
        } else {
            alpha = 0x50;
            color = 0x7F7F7F;
        }
        particle = particle_spawn_ember_us(&v[2], &v[1], (life), alpha, color, spin, 21000.0f, size, 1.0f, 0.0f, 1.0f);
        vec_add_ab(&v[2], &v[2], &v[3]);
        if (particle) {
            particle[2] = particle_type_textures_us[ryno_missile_puff_texture_type_us][ryno_missile_puff_texture_frame_us];
            particle[3] = alpha == 0x40 ? 0x48 : 0x44;
        }
    }
}
/* localdecomp:end func_L01_00383DA0 */
