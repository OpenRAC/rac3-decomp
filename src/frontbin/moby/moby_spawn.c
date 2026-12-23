#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/moby/moby_spawn.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void moby_init();
typedef struct { u8 pad[6]; u8 f6; u8 pad7[5]; u8 fC; u8 padD[0x48 - 0xD]; void *f48[1]; } CutsceneActorClass;
typedef struct {
    u8 pad[0x24]; CutsceneActorClass *f24; u8 pad28[0x32 - 0x28]; s16 f32; u16 f34; u8 pad36[2];
    long f38; u8 pad40[2]; u8 f42; u8 f43; u8 pad44[0x62 - 0x44]; u8 f62; u8 f63; u8 pad64[4];
    u8 *f68; u8 pad6C[0x98 - 0x6C]; s32 f98; u8 pad9C[0xAA - 0x9C]; s16 fAA;
} CutsceneActorSetup;
extern void moby_init(CutsceneActorSetup *, s32);
/* --- end of declarations from other files --- */

/* declarations of 3C0CA0.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern u32 moby_array_end;

typedef struct {
    char n0[0x10];
    char n1[0x10];
    char n2[0x10];
    f32 f30;
    s32 f34, f38, f3C, f40, f44, f48, f4C;
    f32 f50;
} S_3BC568;
extern S_3BC568 results_screen_state;
extern f32 results_emblem_back_size, results_emblem_front_size, results_emblem_front_angle, results_box_bottom_inset, results_box_left_inset, results_box_right_inset;
extern f32 results_panel_height_ratio, results_icon_size_ratio, results_text_left_inset, results_text_right_inset, results_text_bottom_inset, results_panel_aspect;
extern s32 results_value_icon_gap;
extern f32 results_divider_height_ratio, results_text_scale_ratio;
extern s32 front_screen_height;
extern char results_time_format[], results_blank_value_format[], results_value_format[];
extern long fx_tex0(s32);
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
extern void fx_screen_rect_textured_rotated(s32, s32, s32, s32, s32, s32, s32, s32, f32, long, long);
extern void fx_screen_rect(s32, s32, s32, s32, long);
extern void libc_sprintf();
extern s32 libc_strlen(char *);
extern s32 text_width_forward_2(char *, s32, f32);
extern f32 lerp(f32, f32, f32);
typedef struct { u8 p0[0x20]; u8 f20; u8 p21[0x47]; s32 f68; u8 p6c[0x34]; u32 fA0; u8 pa4[0x5C]; } MobySpawnSlot;
extern u32 moby_array_end;
extern u32 D_001DA4A4;
extern s32 level_frame_counter;
extern s32 D_001DA3C0;
extern volatile u8 D_001D90C8;
extern s32 moby_pvar_alloc();
extern void fill_words();
extern int moby_array_last_class();
/* localdecomp:start func_003C24B0 */
__asm__(".extern D_001DA4A0, 16");
__asm__(".extern D_001DA4A4, 16");
__asm__(".extern D_001D9D00, 16");
__asm__(".extern D_001DA3C0, 16");
/* Takes the first free moby slot that may be reused, gives it pvar_size bytes of zeroed pvars
   and initializes it as class oclass. Returns the moby, or 0 when no slot or pvar block is
   available. */
MobySpawnSlot *moby_spawn(s32 oclass, s32 pvar_size) {
    MobySpawnSlot *moby;
    s32 pvars;
    moby = (MobySpawnSlot *)moby_array_end;
    if (moby < (MobySpawnSlot *)D_001DA4A4) do {
        if (moby->f20 < 0xFE) continue;
        if ((u32)level_frame_counter < moby->fA0) continue;
        pvars = 0;
        if (pvar_size) pvars = moby_pvar_alloc(pvar_size);
        if (pvars == 0 && pvar_size) break;
        /* State 0xFF marks the end of the used slots, so the mark moves on to the next moby. */
        if (moby->f20 == 0xFF) *((u8 *)moby + 0x120) = moby->f20;
        moby_init((CutsceneActorSetup *)moby, oclass);
        moby->f68 = pvars;
        if (pvar_size) fill_words(pvars, 0, pvar_size);
        if (D_001DA3C0) D_001DA3C0 = D_001DA3C0 - 1;
        return moby;
    } while (++moby < (MobySpawnSlot *)D_001DA4A4);
    if (D_001D90C8) moby_array_last_class();
    return 0;
}
/* localdecomp:end func_003C24B0 */
