#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_boss_remove.h"
#include "structs/moby.h"


/* localdecomp:start func_L31_0034CC30 */
typedef struct {
    u8 pad[0x40];
} S_0034CC30;

typedef struct {
    u8 pad0[0xE8];
    s32 moby_index;
    u8 padEC[0x154 - 0xEC];
    s32 unk_154;
    u8 pad158[0x15C - 0x158];
    s32 unk_15C;
} V_0034CC30;


extern S_0034CC30 vidcomic_boss_joint_layers[];
extern void *vidcomic_boss_thrown_pieces[] __attribute__((section(".sdata")));
extern u8 *vidcomic_moby_array;
extern u8 player_bolts[];
extern void moby_remove_joint_layer(void *, void *);
extern void moby_set_triggered(void *, s32);
extern void vidcomic_boss_select_arena_parts(void *, s32);
extern void moby_remove(void *);

/*
 * Removes the boss: detaches its 31 joint layers and forgets the thrown-off pieces. If the byte is
 * set, it also clears a linked moby's trigger and, unless the boss was marked as already dying,
 * records it as beaten.
 */
void vidcomic_boss_remove(struct Moby *moby) {
    V_0034CC30 *vars = moby->pvar;
    s32 joint;
    s32 piece;

    for (joint = 0; joint < 31; joint++) {
        moby_remove_joint_layer(moby, &vidcomic_boss_joint_layers[joint]);
    }
    for (piece = 13; piece >= 0; piece--) {
        vidcomic_boss_thrown_pieces[piece] = 0;
    }
    vars->unk_15C = 0;
    if (moby->prev_state) {
        if (vars->moby_index != -1) {
            moby_set_triggered(vidcomic_moby_array + vars->moby_index * 0x100, 0);
        }
        if (vars->unk_154 == 0) {
            player_bolts[0x77] |= 0x10;
            vidcomic_boss_select_arena_parts(moby, 0);
        }
    }
    moby_remove(moby);
}
/* localdecomp:end func_L31_0034CC30 */

/* localdecomp:start func_L31_0034CD18 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x80];
    s32 unk_80[0x12];
    s32 unk_C8;
    u8 padCC[0xF8 - 0xCC];
    s32 vidcomic_cuboid_index;
    u8 padFC[0x130 - 0xFC];
    f32 unk_130;
    f32 unk_134;
    u8 pad138[0x140 - 0x138];
    u8 unk_140[0x10];
    s32 unk_150;
    s32 unk_154;
} VidcomicBossStartVars;
typedef struct {
    s32 n;
    u8 pad4[0xC];
    struct {
        f32 x;
        u8 pad4[0xC];
    } e[1];
} K_0034CD18;

typedef struct {
    u8 pad0[0x80];
} VidcomicBossCuboid;
extern VidcomicBossCuboid *vidcomic_cuboid_array;
extern f32 vidcomic_boss_path_lengths[];
extern f32 vidcomic_boss_path_length;
extern s32 vidcomic_boss_path_runs_rightwards;
extern K_0034CD18 *vidcomic_spline_table[];
__asm__(".extern D_L31_001DD1C0_0034CD18, 4");
__asm__(".extern D_L31_001DD1AC_0034CD18, 4");
extern f32 vidcomic_boss_rain_drop_height;
extern s32 D_L31_001DD1AC_0034CD18;
extern f32 hero_position[];
extern void cuboid_xz_bounds(void *, f32 *, f32 *, f32 *, f32 *);
extern void vidcomic_boss_spline_point(struct Moby *, f32 *, f32);
extern f32 vec_distance(void *, void *);
extern f32 lerp(f32, f32, f32);
extern s32 rand_int(s32, s32);
extern void *vidcomic_weapon_pickup_spawn(void *, s32, s32, s32, s32);

/* Starts the boss on its current spline: builds the table of cumulative path lengths, finds the
   path fractions where it crosses the two side edges of the arena cuboid, sets the travel
   direction and, unless already done, spawns a class 0x1677 moby near the middle of the arena. */
void vidcomic_boss_start_path(struct Moby *moby) {
    VidcomicBossStartVars *vars = moby->pvar;
    f32 point_a[4];
    f32 point_b[4];
    f32 spawn_pos[4];
    f32 left, right, near_edge, far_edge;
    f32 spawn_left, spawn_right, spawn_near, spawn_far;
    s32 i;
    f32 t_a, t_b, step_length, x;
    K_0034CD18 *spline;
    s32 runs_rightwards;

    far_edge = near_edge = right = left = 0.0f;
    if (vars->vidcomic_cuboid_index != -1) {
        cuboid_xz_bounds(&vidcomic_cuboid_array[vars->vidcomic_cuboid_index], &left, &right, &near_edge, &far_edge);
    }
    vars->unk_130 = 0.0f;
    vars->unk_134 = 1.0f;
    vidcomic_boss_path_length = 0.0f;
    vidcomic_boss_path_lengths[0] = 0.0f;
    for (i = 1; i < 0x200; i++) {
        t_a = (f32)(i - 1) / 511.0f;
        vidcomic_boss_spline_point(moby, point_a, t_a);
        t_b = (f32)i / 511.0f;
        vidcomic_boss_spline_point(moby, point_b, t_b);
        step_length = vec_distance(point_a, point_b);
        vidcomic_boss_path_length += step_length;
        vidcomic_boss_path_lengths[i] = vidcomic_boss_path_length;
        if ((point_a[0] - left) * (point_b[0] - left) < 0.0f) {
            vars->unk_130 = lerp(t_a, t_b, fabsf(left - point_a[0]) / fabsf(point_b[0] - point_a[0]));
        }
        if ((point_a[0] - right) * (point_b[0] - right) < 0.0f) {
            vars->unk_134 = lerp(t_a, t_b, fabsf(right - point_a[0]) / fabsf(point_b[0] - point_a[0]));
        }
    }
    spline = vidcomic_spline_table[vars->unk_80[vars->unk_C8]];
    runs_rightwards = spline->e[0].x < spline->e[spline->n - 1].x;
    vidcomic_boss_path_runs_rightwards = runs_rightwards;
    if (runs_rightwards) {
        moby->rotation.z = 0.0f;
    } else {
        moby->rotation.z = 3.1415927f;
    }
    if (vars->unk_150 == 0 && vars->unk_154 == 0) {
        cuboid_xz_bounds(&vidcomic_cuboid_array[vars->vidcomic_cuboid_index], &spawn_left, &spawn_right, &spawn_near, &spawn_far);
        x = (spawn_left + spawn_right) * 0.5f;
        x += rand_int(0, 1) ? 4.0f : 0.0f;
        spawn_pos[0] = x + (rand_int(0, 1) ? -4.0f : 0.0f);
        spawn_pos[1] = hero_position[1];
        spawn_pos[2] = spawn_far + vidcomic_boss_rain_drop_height;
        vars->unk_150 = vidcomic_weapon_pickup_spawn(spawn_pos, 1, D_L31_001DD1AC_0034CD18, 0, -1);
        qzero(vars->unk_140);
    }
}
/* localdecomp:end func_L31_0034CD18 */
