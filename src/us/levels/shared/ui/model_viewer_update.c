#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0049AC88 (src/levels/shared/L01_0049A748.c). */
#include "common.h"

extern s32 pause_menu_exit_screen(void);
extern void gui_screen_set_next(s32);
extern char *func_0037DF98(s32);
extern void gui_element_set_text(s32, char *);
extern void gui_element_set_visible(s32, s32);
extern s32 model_viewer_next_entry(s32);

/* localdecomp:start func_L01_00497448 */
typedef struct {
    char pad[0x144];
    f32 axis0;
    f32 axis1;
    f32 axis2;
    char p[0x74];
    s32 buttons;
} PreviewInput;
typedef struct {
    char pad[0x24];
    char *model;
    char p28[4];
    f32 scale;
    char p30[0xC0];
    f32 x;
    f32 y;
    f32 z;
} PreviewObject;
typedef struct {
    s32 a;
    s32 b;
    s32 mode;
    s32 text;
} PreviewRow;
extern PreviewInput *D_L01_001D52FC_00497448;
/* The indexed base addresses the first pointer in the small-data preview slots. */
extern PreviewObject *D_L01_001D9370_00497448[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D9370_00497448, 4");
extern s32 D_L01_001D93B0_00497448;
__asm__(".extern D_L01_001D93B0_00497448, 4");
extern s32 D_L01_001D93B4_00497448;
__asm__(".extern D_L01_001D93B4_00497448, 4");
extern f32 D_L01_001D9404_00497448;
__asm__(".extern D_L01_001D9404_00497448, 4");
extern f32 D_L01_001D9408_00497448;
__asm__(".extern D_L01_001D9408_00497448, 4");
extern f32 D_L01_001D940C_00497448;
__asm__(".extern D_L01_001D940C_00497448, 4");
extern f32 D_L01_001D9400_00497448;
__asm__(".extern D_L01_001D9400_00497448, 4");
extern f32 D_L01_001D93F0_00497448;
__asm__(".extern D_L01_001D93F0_00497448, 4");
extern f32 D_L01_001D93F4_00497448;
__asm__(".extern D_L01_001D93F4_00497448, 4");
extern f32 D_L01_001D93FC_00497448;
__asm__(".extern D_L01_001D93FC_00497448, 4");
extern PreviewRow D_L01_002EBE38_00497448[];
extern void func_L01_005120B8_00497448(void *);
extern s32 model_viewer_prev_entry(s32);
extern f32 func_00389380(f32, f32);
extern f32 func_003893C8(f32, f32);

/* Model preview rotation uses a 60 Hz frame step. The size adjustment uses the native axis scale. */
void model_viewer_update_us(void *arg) {
    PreviewObject *o;
    f32 v;
    f32 max;
    f32 scale;
    f32 r;
    f32 scale2;
    f32 r2;

    if (D_L01_001D52FC_00497448->buttons & 0x910) {
        gui_screen_set_next(pause_menu_exit_screen());
        func_L01_005120B8_00497448(arg);
    }
    if (D_L01_001D52FC_00497448->buttons & 4) {
        D_L01_001D93B0_00497448 = D_L01_001D93B4_00497448;
        D_L01_001D93B4_00497448 = model_viewer_prev_entry(D_L01_001D93B4_00497448);
    } else if (D_L01_001D52FC_00497448->buttons & 8) {
        D_L01_001D93B0_00497448 = D_L01_001D93B4_00497448;
        D_L01_001D93B4_00497448 = model_viewer_next_entry(D_L01_001D93B4_00497448);
    }
    if (D_L01_001D93B4_00497448 != -1) {
        o = D_L01_001D9370_00497448[D_L01_001D93B4_00497448];
        if (o) {
            if (D_L01_002EBE38_00497448[D_L01_001D93B4_00497448].mode == 0) {
                o->x = func_00389380(o->x, D_L01_001D52FC_00497448->axis1 * (-(D_L01_001D9404_00497448 * 0.017453292f * 0.0166666675f)));
                v = func_003893C8(o->y, 1.57079637f);
                v = func_00389380(v, D_L01_001D52FC_00497448->axis2 * (-D_L01_001D9408_00497448 * 0.017453292f * 0.0166666675f));
                if (v > D_L01_001D940C_00497448 * 0.017453292f) {
                    v = D_L01_001D940C_00497448 * 0.017453292f;
                } else if (v < -(D_L01_001D940C_00497448 * 0.017453292f)) {
                    v = -(D_L01_001D940C_00497448 * 0.017453292f);
                }
                o->y = func_00389380(1.57079637f, v);
                scale = *(f32 *)(o->model + 36);
                r = o->scale / scale;
                r += D_L01_001D52FC_00497448->axis0 * -D_L01_001D9400_00497448;
                if (r > D_L01_001D93F4_00497448) r = D_L01_001D93F4_00497448;
                if (r < D_L01_001D93F0_00497448) r = D_L01_001D93F0_00497448;
                o->scale = scale * r;
            } else {
                o->z = func_00389380(o->z, D_L01_001D52FC_00497448->axis1 * (D_L01_001D9404_00497448 * 0.017453292f * 0.0166666675f));
                o->y = func_00389380(o->y, D_L01_001D52FC_00497448->axis2 * (-D_L01_001D9408_00497448 * 0.017453292f * 0.0166666675f));
                max = D_L01_001D940C_00497448 * 0.017453292f;
                if (o->y > max) {
                    o->y = max;
                } else if (o->y < -max) {
                    o->y = -max;
                }
                scale2 = *(f32 *)(o->model + 36) * D_L01_001D93FC_00497448;
                r2 = o->scale / scale2;
                r2 += D_L01_001D52FC_00497448->axis0 * -D_L01_001D9400_00497448;
                if (r2 > D_L01_001D93F4_00497448) r2 = D_L01_001D93F4_00497448;
                if (r2 < D_L01_001D93F0_00497448) r2 = D_L01_001D93F0_00497448;
                o->scale = scale2 * r2;
            }
        }
        gui_element_set_text(0x4D0003, func_0037DF98(D_L01_002EBE38_00497448[D_L01_001D93B4_00497448].text));
        gui_element_set_visible(0x4D0003, 1);
    } else {
        gui_element_set_visible(0x4D0003, 0);
    }
}
/* localdecomp:end func_L01_00497448 */
