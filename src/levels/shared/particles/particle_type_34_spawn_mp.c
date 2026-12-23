#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005CA8B0 */
/* `particle_type_34_spawn_mp`: from asm (rac2 twin func_002BF728 not used); needs --as ps2as; 4 diff rows
   Phase 2 w3 w7; 384 bytes, 15 places (39..53); only the global-pointer lui register ($a2 vs $v0) and its schedule differ
   Left: reg alloc of `particle_type_34_texture_mp` load (retail lui $a2, lw $v0, lbu $v1) */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *part_alloc(s32);
extern f32 rand_range_mp(f32, f32);
extern s32 rand_int_mp(s32, s32);
extern f32 surface_height_at(void *, s32);
extern f32 rand_angle_mp(void);
extern u8 *particle_type_34_texture_mp __attribute__((section(".data")));

/* Spawns a type 34 particle with random size, roll, lifetime, angle and speeds. Its data keeps
   the ground height under it, looked up when `ground_z` is -1 (probably debris that falls to the
   ground). */
u8 *particle_type_34_spawn_mp(void *position, f32 *velocity, s32 color, f32 size_scale, f32 ground_z) {
    u8 *particle = part_alloc(0x22);
    u8 *data;
    if (particle != 0) {
        *(s32 *)(particle + 4) = color;
        particle[1] = 0;
        particle[9] = 0x44;
        particle[3] = 0x44;
        data = particle + 0x20;
        *(f32 *)(data + 0xC) = rand_range_mp(0.75f, 1.25f) * size_scale;
        *(f32 *)(particle + 0xC) = 5250.0f;
        particle[8] = rand_int_mp(-10, 10) - 0x80;
        particle[2] = *particle_type_34_texture_mp;
        *(s16 *)(particle + 0xA) = rand_int_mp(0x3A, 0x75);
        if (ground_z == -1.0f)
            *(f32 *)(data + 0x10) = surface_height_at(position, 0);
        else
            *(f32 *)(data + 0x10) = ground_z;
        *(f32 *)(data + 0x14) = rand_angle_mp();
        *(f32 *)(data + 0x18) = rand_range_mp(0.0349065885f, 0.139626354f);
        *(f32 *)(data + 0x1C) = rand_range_mp(0.0100000007f, 0.0280000009f);
        *(f32 *)(data + 0) = velocity[0];
        *(f32 *)(data + 4) = velocity[1];
        *(f32 *)(data + 8) = velocity[2];
        *(u128_t *)(particle + 0x10) = *(u128_t *)position;
    }
    return particle;
}
/* localdecomp:end func_L39_005CA8B0 */
