#include "common.h"

typedef struct Node_003C5DC0 {
    u8 pad00[0x20];
    s32 f20;
    u8 pad24[0x14];
    u8 f38;
    u8 f39;
    s16 f3A;
    s32 f3C;
    u8 pad40[4];
    u8 f44;
    u8 pad45[7];
    s32 f4C;
} Node_003C5DC0;
typedef struct Elem_003C5DC0 {
    u8 pad00[0x1C];
    Node_003C5DC0 *f1C;
} Elem_003C5DC0;
typedef struct Cnt_003C5DC0 {
    s32 n;
    u8 pad04[0x18];
} Cnt_003C5DC0;
typedef struct Ent_003C5DC0 {
    f32 v;
    s32 pad04[3];
} Ent_003C5DC0;

/* localdecomp:start func_L02_003C5DC0 */
extern Elem_003C5DC0 *D_L02_001DE184;
extern Cnt_003C5DC0 *D_L02_0021C700[];

/* Resets a path camera record so it can play again: clears its started and finished bytes, sets
   every point's w on its spline to -1, and does the same for the camera chained after it. */
void func_L02_003C5DC0(s32 camera_index)
{
    Elem_003C5DC0 *el;
    Node_003C5DC0 *vars;
    Cnt_003C5DC0 *spline;
    Ent_003C5DC0 *point_w;
    s32 j;
    s32 k;
    s32 offset;

    offset = camera_index << 5;
    vars = ((Elem_003C5DC0 *)(offset + (s32)D_L02_001DE184))->f1C;
    k = vars->f3A;
    vars->f44 = 0;
    vars->f38 = 0;
    vars->f39 = 0;
    if (k != 0) {
        vars->f3C = 0;
    }
    if (vars->f20 >= 0) {
        spline = D_L02_0021C700[vars->f20];
        j = 0;
        if (spline->n > 0) {
            point_w = (Ent_003C5DC0 *)((u8 *)spline + 0x1C);
            do {
                point_w->v = -1.0f;
                j++;
                point_w++;
            } while (j < spline->n);
        }
    }
    if (vars->f4C != -1) {
        func_L02_003C5DC0(vars->f4C);
    }
}
/* localdecomp:end func_L02_003C5DC0 */
