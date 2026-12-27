#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/render/draw_callback2_add.h"

/* localdecomp:start func_L01_00404808 */
extern s32 draw_callback2_count;
extern s32 draw_callback2_funcs_00404808[];
extern s32 draw_callback2_args[];

/* Queues a callback and its argument for this frame in the second draw-callback list (64 at
   most). */
void draw_callback2_add(s32 callback, s32 argument) {
    s32 count = draw_callback2_count;

    if (count < 0x40) {
        draw_callback2_funcs_00404808[count] = callback;
        draw_callback2_args[count] = argument;
        draw_callback2_count = count + 1;
    }
}
/* localdecomp:end func_L01_00404808 */

/* localdecomp:start func_L01_00404858 */
extern void draw_callbacks2_run(void);

extern void (*draw_callback2_funcs[])(s32);
/* Calls every callback of the second draw-callback list with its argument. */
void draw_callbacks2_run(void) {
    s32 i;
    for (i = 0; i < draw_callback2_count; i++) draw_callback2_funcs[i](draw_callback2_args[i]);
}
/* localdecomp:end func_L01_00404858 */

/* localdecomp:start func_L01_004048D0 */
/* Ported from rac2-decomp rac2-decomp/src/game/0027B948.c:163-170. */
typedef void (*DrawCallback_004048D0)(int);
extern int draw_callback3_count_004048D0[] __attribute__((section(".sdata")));
extern DrawCallback_004048D0 draw_callback3_funcs_004048D0[];
extern int draw_callback3_args_004048D0[];

/* Adds a function and its argument to the list that is called when the level is drawn, at most
   64. */
void draw_callback3_add(DrawCallback_004048D0 first, int second) {
    int index = draw_callback3_count_004048D0[0];
    if (index < 64) {
        draw_callback3_funcs_004048D0[index] = first;
        draw_callback3_args_004048D0[index] = second;
        draw_callback3_count_004048D0[0] = index + 1;
    }
}
/* localdecomp:end func_L01_004048D0 */

/* localdecomp:start func_L01_00404920 */
extern void draw_callbacks3_run(void);
extern s32 draw_callback3_args[];

extern s32 draw_callback3_count;
extern void (*draw_callback3_funcs[])(s32);
/* Calls every callback of the third draw-callback list with its argument. */
void draw_callbacks3_run(void) {
    s32 i;
    for (i = 0; i < draw_callback3_count; i++) draw_callback3_funcs[i](draw_callback3_args[i]);
}
/* localdecomp:end func_L01_00404920 */

/* localdecomp:start func_L01_00404998 */
extern void draw_callbacks4_run(void);
extern s32 draw_callback4_args[];

extern s32 draw_callback4_count;
extern void (*draw_callback4_funcs[])(s32);
/* Calls every callback of another list (`draw_callback4_funcs`, count `draw_callback4_count`) with its argument. */
void draw_callbacks4_run(void) {
    s32 i;
    for (i = 0; i < draw_callback4_count; i++) draw_callback4_funcs[i](draw_callback4_args[i]);
}
/* localdecomp:end func_L01_00404998 */

/* localdecomp:start func_L01_00404A10 */
/* Ported from rac2-decomp rac2-decomp/src/game/0027B948.c:163-170. */
typedef void (*Callback_00404A10)(int);

/* Adds a function and its argument to the list that is called when the level is drawn, at most
   64. */
void draw_callback_add(Callback_00404A10 first, int second) {
    extern int draw_callback_count_00404A10;
    extern Callback_00404A10 draw_callback_funcs_00404A10[];
    extern int draw_callback_args_00404A10[];

    int index = draw_callback_count_00404A10;
    if (index < 64) {
        draw_callback_funcs_00404A10[index] = first;
        draw_callback_args_00404A10[index] = second;
        draw_callback_count_00404A10 = index + 1;
    }
}
/* localdecomp:end func_L01_00404A10 */

/* localdecomp:start func_L01_00404A60 */
extern void draw_callbacks_run(void);
extern s32 draw_callback_args[];

extern s32 draw_callback_count;
extern void (*draw_callback_funcs[])(s32);
/* Calls every callback of the main draw-callback list with its argument. */
void draw_callbacks_run(void) {
    s32 i;
    for (i = 0; i < draw_callback_count; i++) draw_callback_funcs[i](draw_callback_args[i]);
}
/* localdecomp:end func_L01_00404A60 */

/* localdecomp:start func_L01_00404AD8 */
typedef void (*Callback_00404AD8)(int);
extern int frame_draw_callback_count[] __attribute__((section(".sdata")));
extern Callback_00404AD8 frame_draw_callbacks[] __attribute__((section(".sdata")));
extern int frame_draw_callback_args[] __attribute__((section(".sdata")));
/* Queues a callback and its argument in the four-entry frame callback list; does nothing when it
   is full. */
void frame_draw_callback_add(Callback_00404AD8 callback, int argument) {
    int index = frame_draw_callback_count[0];
    if (index < 4) {
        frame_draw_callbacks[index] = callback;
        frame_draw_callback_args[index] = argument;
        frame_draw_callback_count[0] = index + 1;
    }
}
/* localdecomp:end func_L01_00404AD8 */
