#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L05_003B21A8 */
#include "vu0.h"

extern vu0_q orbit_boss_beam_ends[] __attribute__((section(".sdata")));
extern void packet_set_gs_register(s32, unsigned long);
extern s32 orbit_boss_joint_index(s32, s32);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_jitter(void *, f32);
extern s32 rand_int(s32, s32);
extern void fx_beam(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Returns the green byte of a random number from lo to hi, in place. */
static __inline__ u32 green_003B21A8(s32 lo, s32 hi) {
    u32 g = rand_int(lo, hi) & 0xFF00;
    return g;
}

/* Returns the blue byte of a random number from lo to hi, in place. */
static __inline__ u32 blue_003B21A8(s32 lo, s32 hi) {
    u32 b = rand_int(lo, hi) & 0xFF0000;
    return b;
}

/* Returns color c with random green and blue parts from the two ranges added. */
static __inline__ u32 colour_003B21A8(u32 base, s32 green_lo, s32 green_hi, s32 blue_lo, s32 blue_hi) {
    u32 result = base;
    result |= green_003B21A8(green_lo, green_hi);
    result |= blue_003B21A8(blue_lo, blue_hi);
    return result;
}

/* Draw callback: draws each switched-on boss beam from its joint to the stored end point, with
   flickering colors. */
void orbit_boss_beams_draw(u8 *moby) {
    u8 *pvars;
    s32 i;
    vu0_q joint_matrix[4];
    vu0_v4 from;
    vu0_v4 to;
    u32 core_color;
    u32 edge_color;
    s32 joint;
    vu0_q *p;

    pvars = *(u8 **)(moby + 0x68);
    packet_set_gs_register(0x47, 0x53001);
    for (i = 0; i < 2; i++) {
        if ((pvars[0x2BB] >> i) & 1) {
            joint = orbit_boss_joint_index(i, 1);
            moby_joint_matrix(moby, joint, joint_matrix);
            p = &joint_matrix[3];
            *(vu0_q *)&from = *p;
            p = orbit_boss_beam_ends + i;
            *(vu0_q *)&to = *p;
            vec_jitter(&from, 0.035f);
            vec_jitter(&to, 0.045f);
            core_color = colour_003B21A8(0x800000FF, 0x2000, 0xFF00, 0x200000, 0x600000);
            edge_color = colour_003B21A8(0x80000080, 0, 0x4000, 0, 0x200000);
            fx_beam(&from, &to, 0xE, 1, core_color, core_color, edge_color, edge_color, 0.1f, 1.0f, 0.0f);
        }
    }
}
/* localdecomp:end func_L05_003B21A8 */

/* localdecomp:start func_L05_003B2348 */
#include "vu0.h"
extern int abs(int);
typedef struct {
    char pad0[0x10];
    vu0_v4 pos;
    char pad20[0xC];
    f32 f2C;
    char pad30[0x90];
    char mat[0x38];
    f32 fF8;
} OrbitBossThrusterMoby;

__asm__(".extern D_L05_001DE7A0, 4");
extern s32 orbit_boss_damaged_thruster_count;
extern s32 orbit_boss_thruster_slot_order[2];
extern f32 orbit_boss_thruster_offset_x[2];
extern f32 orbit_boss_thruster_offset_y[2];
extern f32 orbit_boss_thruster_offset_z[2];
extern f32 orbit_boss_thruster_flame_sizes[2];
extern s32 rand_below(s32);
extern void vec_scale(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 angle_add(f32, f32);
extern void thruster_l05_flames_spawn(u8 *, f32, f32);

/* Emits the boss's five thruster flames from offsets in its own frame, mirrored left to right.
   The number of thrusters set in `orbit_boss_damaged_thruster_count` only fire one frame in seven, which probably
   shows damage. */
void orbit_boss_thrusters_emit(OrbitBossThrusterMoby *moby) {
    s32 i;
    vu0_v4 point;
    for (i = 0; i < 5; i++) {
        s32 slot;
        s32 mirrored;
        if (i < orbit_boss_damaged_thruster_count && rand_below(7) != 0) {
            continue;
        }
        slot = orbit_boss_thruster_slot_order[i];
        *(vu0_q *)&point = 0;
        mirrored = 2 - abs(2 - slot);
        point.x = orbit_boss_thruster_offset_x[mirrored];
        point.y = orbit_boss_thruster_offset_y[mirrored];
        point.z = orbit_boss_thruster_offset_z[mirrored];
        if (slot >= 3) {
            point.y = -point.y;
        }
        vec_scale(&point, &point, moby->f2C);
        vec_rotate_by_matrix(&point, &point, moby->mat);
        vec_add_ab(&point, &moby->pos, &point);
        thruster_l05_flames_spawn((u8 *)&point, angle_add(moby->fF8, 3.1415927f), orbit_boss_thruster_flame_sizes[mirrored]);
    }
}
/* localdecomp:end func_L05_003B2348 */

/* localdecomp:start func_L05_003B24B8 */
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 rand_below(s32);
extern void particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Spawns 4 to 8 flame particles at p, heading within 30 degrees of the given yaw and of level,
   with sizes multiplied by size_scale. */
void thruster_l05_flames_spawn(u8 *position, f32 yaw, f32 size_scale) {
    f32 velocity[4];
    s32 left;
    s32 n2;
    s32 spin;
    f32 speed;
    f32 yaw_offset;
    f32 flame_yaw;
    f32 flame_pitch;
    f32 size;

    s32 count;
    count = rand_int(4, 8);
    if (count > 0) {
        left = count;
        do {
            left--;
            speed = rand_range(15.0f, 20.0f) * 0.020000001f;
            yaw_offset = rand_range(-0.52359879f, 0.52359879f);
            flame_yaw = angle_add(yaw, yaw_offset);
            flame_pitch = rand_range(-0.52359879f, 0.52359879f);
            dir_from_angles(velocity, speed, flame_yaw, flame_pitch);
            size = rand_range(2.5f, 3.0f) * size_scale;
            n2 = rand_int(4, 10);
            spin = rand_below(2) != 0 ? 1 : -1;
            particle_spawn_flame(position, velocity, n2, 0x204080, spin, 110, 32, 0, size * 210000.0f, size * 0.75f * 210000.0f, 0.0f);
        } while (left != 0);
    }
}
/* localdecomp:end func_L05_003B24B8 */
