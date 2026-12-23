#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L23_00406C48 (src/levels/23_holostar_studios_clank/L23_00406AC0.c) */
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4;
typedef struct {
    Vec4 m[4];
} Mtx4;

/* localdecomp:start func_L23_00403FB8 */
extern s32 cutscene_scene_frame_holostar_us[];
extern u8 cutscene_joint_trail_points_holostar_us[];
extern void func_003BD9A0(void *, s32, Mtx4 *);
extern void fx_arc_glow(u8 *a0, u8 *a1, s32 a2, s32 a3, f32 f12, f32 f13);

/* While a global counter is in the range 170 to 299, draws an arc glow with fx_arc_glow at each of
 * nine joints of the moby. */
void cutscene_joint_trails_draw(void *a0) {
    Mtx4 m;
    Vec4 v;
    s32 i;

    if ((u32)(cutscene_scene_frame_holostar_us[0] - 170) < 130) {
        for (i = 0; i < 9; i++) {
            func_003BD9A0(a0, i, &m);
            v = m.m[3];
            fx_arc_glow((u8 *)&v, cutscene_joint_trail_points_holostar_us + i * 0x60, 0x10050525, 6, 0.0f, 0.05f);
        }
    }
}
/* localdecomp:end func_L23_00403FB8 */
