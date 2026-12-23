#include "common.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} VidcomicArcPath;
typedef struct {
    u8 pad[0x68];
    VidcomicArcPath *w68;
} VidcomicArcPathMoby;

extern f32 vidcomic_target_height_margin;
extern float vidcomic_hazard_damage;
extern float vidcomic_hazard_radius;
extern u8 zero_vector_vidcomic_boss[8];
extern void vidcomic_ball_damage(s32, u8 *, s32, s32, s32, s32, float, float);


/* localdecomp:start func_L31_00349DD0 */
typedef struct {
    u8 pad[0x4C];
    f32 hist[16];
} VidcomicArcHistory;

typedef struct {
    u8 pad[0x68];
    VidcomicArcHistory *w68;
} VidcomicArcHistoryMoby;

extern s32 vidcomic_arc_history_length;

/* Shifts the hazard's history of progress values along by one and stores value as the newest. */
void vidcomic_arc_history_push(VidcomicArcHistoryMoby *moby, f32 value) {
    VidcomicArcHistory *vars;
    s32 i;
    vars = moby->w68;
    for (i = vidcomic_arc_history_length - 1; i >= 0; i--) {
        vars->hist[i + 1] = vars->hist[i];
    }
    vars->hist[1] = value;
}
/* localdecomp:end func_L31_00349DD0 */
