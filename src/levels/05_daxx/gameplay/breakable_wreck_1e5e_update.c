#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L05_003DBE18 */
typedef int u128_t_3DBE18 __attribute__((mode(TI)));
extern f32 breakable_1e5e_blast_offset_x;
__asm__(".extern D_L05_001DF168, 4");
extern f32 breakable_1e5e_blast_size;
__asm__(".extern D_L05_001DF16C, 4");
extern s32 breakable_1e5e_blast_color;
__asm__(".extern D_L05_001DF160, 4");
extern s32 breakable_1e5e_blast_glow_color;
__asm__(".extern D_L05_001DF164, 4");
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);

/* Update of a breakable object: when hit it throws debris, spawns a moby of class 0x1E5E, sprays
   particles, explodes at a point on the object, drops bolts and is removed. */
void breakable_wreck_1e5e_update(u8 *moby) {
    vu0_v4 debris_velocity;
    vu0_v4 point;
    vu0_v4 temp;
    vu0_v4 *velocity_ptr;
    u8 *axes;

    if (damage_queue_get(moby, -1, 0) != 0) {
        velocity_ptr = &debris_velocity;
        axes = moby + 0xC0;
        debris_velocity = *(vu0_v4 *)axes;
        debris_velocity.z -= 0.5f;
        vec_set_length(velocity_ptr, velocity_ptr, 0.120000005f);
        func_L01_00451FE0(moby, 0x7F, velocity_ptr, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_play_sound(0, 0, moby);
        moby_spawn_at_moby(moby, 0x1E5E, 0);
        *(u128_t_3DBE18 *)&temp = 0;
        temp.x = breakable_1e5e_blast_offset_x;
        point = temp;
        vec_scale(&point, &point, 15.651901f);
        *(u128_t_3DBE18 *)&temp = 0;
        temp.z = -0.14000001f;
        moby_particle_spray(moby, &point, 0.1f, &temp, 0x14, 0, 0, 0.18f, 1.5f, 20.0f, 1.0f);
        vec_scale(&point, &point, *(f32 *)(moby + 0x2C));
        vec_rotate_by_matrix(&point, &point, axes);
        vec_add_ab(&point, &point, moby + 0x10);
        explosion_spawn(&point, 0, 0, 0, 0, 2, 5, 0, breakable_1e5e_blast_size * 15.651901f * 0.06389f, 0.0f, 0.0f, 0.0f,
                          0, 0, 0, 0, 0, 0, 0x1000000, 0, breakable_1e5e_blast_color, breakable_1e5e_blast_color, 0, 0, 0, 0,
                          breakable_1e5e_blast_glow_color, breakable_1e5e_blast_glow_color, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L05_003DBE18 */

/* localdecomp:start func_L05_003DC0B0 */
typedef int u128_t_3DC0B0 __attribute__((mode(TI)));
extern u8 triple_beam_aim_offset_from[8];
__asm__(".extern D_L05_001D66B0, 16");
extern f32 breakable_1e85_blast_offset_y;
__asm__(".extern D_L05_001DF170, 4");
extern f32 breakable_1e85_blast_offset_z;
__asm__(".extern D_L05_001DF174, 4");
extern f32 breakable_1e85_blast_size;
__asm__(".extern D_L05_001DF178, 4");
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void vec_scale(void *, void *, f32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);

/* Update of another breakable object: when hit it throws debris, spawns a moby of class 0x1E85,
   sprays particles, explodes, drops bolts and is removed. */
void breakable_wreck_1e85_update(u8 *moby) {
    vu0_v4 point;
    vu0_v4 temp;

    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        func_L01_00451FE0(moby, 0x7F, triple_beam_aim_offset_from, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_spawn_at_moby(moby, 0x1E85, 0);
        *(u128_t_3DC0B0 *)&temp = 0;
        temp.y = breakable_1e85_blast_offset_y;
        temp.z = breakable_1e85_blast_offset_z;
        point = temp;
        vec_scale(&point, &point, 5.7342734f);
        *(u128_t_3DC0B0 *)&temp = 0;
        temp.z = -0.14000001f;
        moby_particle_spray(moby, &point, 0.1f, &temp, 0x14, 0, 0, 0.18f, 1.5f, 20.0f, 1.0f);
        vec_scale(&point, &point, *(f32 *)(moby + 0x2C));
        vec_rotate_by_matrix(&point, &point, moby + 0xC0);
        vec_add_ab(&point, &point, moby + 0x10);
        explosion_spawn(&point, 0, 0, 0, 0, 2, 5, 0, breakable_1e85_blast_size * 5.7342734f * 0.17439000f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L05_003DC0B0 */

/* localdecomp:start func_L05_003DC320 */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4_003DC320;
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 rand_int(s32, s32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern f32 D_001DF17C_sda;
__asm__(".extern D_001DF17C_sda, 4");
extern f32 D_001DF180_sda;
__asm__(".extern D_001DF180_sda, 4");

/* Sprays particles to both sides of the moby from a point above its origin, then stores a random
   wait of 90 to 180 sixtieths of a second (in 50 Hz frames) in the first pvars word. */
void jet_emitter_spray(u8 *moby) {
    V4_003DC320 point;
    V4_003DC320 velocity;
    s32 value;
    s32 *timer;

    timer = *(s32 **)(moby + 0x68);
    velocity = (V4_003DC320){0.0f, 0.0f, 0.0f, 0.0f};
    velocity.z = D_001DF17C_sda * (1.0f / D_001DF180_sda);
    point = velocity;
    velocity = (V4_003DC320){0.0f, 0.0f, 0.0f, 0.0f};
    velocity.x = 0.040000003f;
    velocity.z = 0.040000003f;
    vec_rotate_by_matrix(&velocity, &velocity, moby + 0xC0);
    value = rand_int(3, 6);
    moby_particle_spray(moby, &point, 0.0f, &velocity, value, 0, 0, 0.040000003f, 0.9f, 15.0f, 1.0f);
    velocity.x = -0.040000003f;
    velocity.z = 0.048000004f;
    vec_rotate_by_matrix(&velocity, &velocity, moby + 0xC0);
    value = rand_int(3, 6);
    moby_particle_spray(moby, &point, 0.0f, &velocity, value, 1, 0, 0.040000003f, 0.9f, 15.0f, 1.0f);
    value = rand_int(90, 180);
    *timer = (value * 5 + 2) / 6;
}
/* localdecomp:end func_L05_003DC320 */
