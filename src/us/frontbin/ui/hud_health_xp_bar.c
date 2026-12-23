#include "common.h"
#include "names/us/frontbin.h"

/* NTSC-U counterpart of func_003E4440 (frontbin). */
extern s32 gui_element_set_size_by_id(s32, f32, f32);
typedef struct { u8 pad[0x28B4]; s32 a; s32 b; } HudHealthMoby;
extern HudHealthMoby hero_us;
extern s32 hero_xp[];
extern void func_U_0037DCD8();
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern HudHealthMoby hero_us;
extern s32 hero_xp[];
extern void func_U_0037DCD8();
extern s32 gui_element_set_size_by_id(s32, f32, f32);

/* localdecomp:start func_U_003DEEF0 */
s32 hud_health_xp_bar(void) {
    s32 l[3];
    s32 pos;
    f32 den;
    f32 num;
    f32 t;
    pos = hero_xp[0] >> 5;
    l[0] = hero_us.b;
    l[1] = hero_us.a;
    if (l[0] == 0) {
        l[2] = 0;
        func_U_0037DCD8(l, l + 1, l + 2);
    }
    num = (f32)(pos - l[0]);
    den = (f32)(l[1] - l[0]);
    t = (den <= 0.0f) ? 0.0f : num / den;
    return gui_element_set_size_by_id(0x90007, t * 0.1285f, 0.008f);
}
/* localdecomp:end func_U_003DEEF0 */
