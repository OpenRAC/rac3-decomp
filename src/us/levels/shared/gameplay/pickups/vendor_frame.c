#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_004BDF78 (src/levels/shared/L01_004BDF08.c): 4 -> 5 */
typedef struct {
    s32 id;
    u8 pad4[12];
    u8 b16;
    u8 b17;
    u8 pad18[2];
} VendorPriceSlot;
typedef struct {
    u8 pad0[128];
    s32 cur;
    u8 pad84[188];
    VendorPriceSlot slots[79];
    u8 pad76C[16];
    s32 unk77C;
} VendorScreenState;
typedef struct {
    u8 pad0[124];
    s32 value;
    u8 pad80[112];
} VendorPricedRow;
typedef struct {
    u8 pad0[124];
    s32 value;
    u8 pad80[112];
} VendorPriceRow;
typedef struct {
    u8 active;
    u8 pad[0xEF];
} WeaponRowActiveView;
typedef struct {
    s32 id;
    s32 val;
    s32 idx;
    s32 pad;
} ArmorListRow;
typedef struct {
    u8 pad0[320];
    ArmorListRow items[96];
    s32 count;
} ArmorList;
typedef struct {
    s32 v[5];
} ArmorPriceTable;
typedef struct { u8 p0[72]; s32 f72; } VendorSaveFlags;
typedef struct {
    s32 type;
    u8 b4;
    u8 p5[11];
    u8 b16;
    u8 p17[2];
    u8 b19;
} VendorFlagRow;
typedef struct {
    u8 p0[320];
    VendorFlagRow e[76];
    u8 p1[1856 - 320 - 76 * 20];
    s32 count;
    u8 p2[44];
    s32 f1904;
    u8 p3[4];
    s32 f1912;
} VendorFlagScreen;
typedef struct {
    char pad[1916];
    s32 v;
} VendorDiscountScreen;
typedef struct {
    s32 id;
    s32 f4;
    s32 kind;
    s32 color;
    u8 pad[32];
} GuiTableElement;

/* declared by functions of L01_004BA278.c, which this file was cut from */


/* localdecomp:start func_L01_004BA3E0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_004BDF78;
typedef struct {
    u8 pad0[0x10];
    V4_004BDF78 pos;
    u8 pad20[3];
    u8 alpha;
    u8 *info;
    u8 pad28[4];
    f32 scale;
    u8 pad30[0xAA - 0x30];
    s16 kind;
    u8 padAC[0xF0 - 0xAC];
    f32 rx;
    f32 ry;
    f32 rz;
    u8 padFC[4];
} VendorPreviewMoby;
typedef struct {
    s32 type;
    s32 timer;
    s32 pending;
    u8 pad0C[0x28 - 0x0C];
    u8 *anchor;
    VendorPreviewMoby *objs;
    u8 pad30[4];
    s32 nobjs;
    u8 pad38[0x50 - 0x38];
    s32 mode;
    u8 pad54[0x60 - 0x54];
    s32 f60;
    u8 pad64[0x6C - 0x64];
    s32 scroll;
    u8 pad70[0x84 - 0x70];
    s32 active;
    u8 shown;
    u8 locked;
    u8 pad8A[2];
    s32 fade;
    s32 alpha;
    f32 spin;
    s32 f98;
    s32 choice;
    s32 idle;
    f32 goalx;
    f32 goaly;
    f32 goalz;
    f32 rotx;
    f32 roty;
    f32 rotz;
    u8 padBC[4];
    u8 matrix[0x10];
    u8 xD0[0x10];
    u8 xE0[0x10];
} VendorFrameScreen;
typedef struct {
    u8 pad0[0x140];
    f32 stickx;
    f32 sticky;
    u8 pad148[0x1C0 - 0x148];
    s32 held;
    s32 pressed;
} VendorFramePad;
extern VendorFrameScreen D_L01_002446C0_004BDF78;
extern VendorFramePad *hero_pad_us;
__asm__(".extern D_001D52FC, 16");
extern VendorFramePad *D_001D52FC_sda;
__asm__(".extern D_001D52FC_sda, 4");
extern f32 vendor_transition_progress_us;
extern f32 vendor_strip_label_offset_x;
extern s32 D_L01_001DABE0_004BA3E0;
extern s32 vendor_saved_challenge_index_us;
extern s32 vendor_close_argument_us;
extern s32 challenge_current_index_us;
extern s32 D_L01_001E1008_004BA3E0;
extern s32 vendor_right_hold_frames_us;
extern s32 vendor_prev_pressed_buttons_us;
__asm__(".extern D_L01_001DAC90, 4");
__asm__(".extern D_L01_001DAD9C, 4");
__asm__(".extern D_L01_001DABE0_004BA3E0, 4");
__asm__(".extern D_L01_001DABE8, 4");
__asm__(".extern D_L01_001DAC18, 4");
__asm__(".extern D_L01_001D7BE0, 4");
__asm__(".extern D_L01_001E1010, 4");
extern s32 vendor_fade_frame_us;
__asm__(".extern D_L01_001E0FFC, 16");
extern u8 display_is_50hz_us[];
typedef struct { s32 id; u8 pad4[16]; } GadgetTocEntry;
typedef struct { u8 pad0[0x4590]; GadgetTocEntry items[64]; } GadgetTocView;
extern GadgetTocView D_00160C40_004BDF78;
extern s16 D_0016C6A4[];

static __inline__ f32 stick_004BDF78(f32 v) {
    return v / 100.0f;
}

void vendor_frame_us(void) {
    extern void vendor_weapon_panel_animate(s32);
    extern void vendor_armor_screen_fade(s32);
    extern void vendor_ship_screen_fade(s32);
    extern void vendor_skin_screen_fade(s32);
    extern void vendor_screen_close(void);
    extern void fe_func_003A2750(s32);
    extern void fe_func_0039AA38(s32);
    extern void gadget_select(s32);
    extern void fe_func_003E5520(void);
    extern void fe_func_003CD058(void);
    extern void sound_emitters_update(void);
    extern void hero_tick_us(void);
    extern void fe_func_003CD350(void);
    extern void fe_func_003A0F98(s32, s32);
    extern void fe_func_00396568(s32);
    extern void camera_scripted_set_position(s32, void *);
    extern void camera_scripted_set_angles(s32, void *);
    extern void fe_func_003D0B20(void);
    extern void fe_func_003E55B8(void);
    extern void fe_func_0038D000(void *, void *, void *);
    extern f32 scale_by_frame_time_inverse(f32);
    extern f32 fe_func_0038DAB8(f32, f32);
    extern void fe_func_003C7C38(void *);
    extern void fe_func_0038CE20(void *, void *, f32);
    extern void vendor_preview(void);
    extern void vendor_input_update(void);
    extern void vendor_confirm(void);
    extern void func_L01_004BE2F8(void);
    extern void fe_func_003AF498(void);
    extern void gui_sources_update(void);
    extern void hud_weapon_fill_us(s32);
    extern void fe_func_003A4288(void);
    extern double fabs(double);
    V4_004BDF78 t;
    VendorPreviewMoby *o;
    s32 i;
    s32 v;
    s32 c;
    s32 w;
    f32 sx;
    f32 sy;
    f32 s;

    if (vendor_transition_progress_us < 1.0f) vendor_transition_progress_us = 1.0f;
    switch (D_L01_002446C0_004BDF78.type) {
    case 0:
        vendor_transition_progress_us += 0.1f;
        if (1.0f <= vendor_transition_progress_us) {
            D_L01_002446C0_004BDF78.type = 1;
            vendor_transition_progress_us = 1.0f;
            D_L01_002446C0_004BDF78.timer = 0;
        }
        break;
    case 2:
        if (D_L01_002446C0_004BDF78.mode == 0) vendor_weapon_panel_animate(1);
        else if (D_L01_002446C0_004BDF78.mode == 3) vendor_armor_screen_fade(1);
        else if (D_L01_002446C0_004BDF78.mode == 2) vendor_ship_screen_fade(1);
        else if (D_L01_002446C0_004BDF78.mode == 5) vendor_skin_screen_fade(1);
        vendor_transition_progress_us += 0.1f;
        vendor_fade_frame_us++;
        if (vendor_fade_frame_us >= 12) {
            vendor_screen_close();
            vendor_transition_progress_us = 1.0f;
            if (D_L01_002446C0_004BDF78.pending != 0) {
                c = D_L01_002446C0_004BDF78.choice;
                D_L01_002446C0_004BDF78.pending = 0;
                if (c >= 0) {
                    v = D_00160C40_004BDF78.items[c].id;
                    fe_func_003A2750(1);
                    fe_func_0039AA38(v);
                    fe_func_003A2750(1);
                    gadget_select(v);
                } else {
                    D_0016C6A4[0] = -1;
                }
            }
            D_L01_002446C0_004BDF78.timer = 0;
            w = D_L01_002446C0_004BDF78.f60;
            if (w == 0) {
                fe_func_003E5520();
                fe_func_003CD058();
                sound_emitters_update();
                hero_tick_us();
                fe_func_003CD350();
            }
            if (vendor_close_argument_us > 0) fe_func_003A0F98(vendor_close_argument_us, 0);
            else fe_func_003A0F98(0, 0);
            fe_func_00396568(1);
            w = D_L01_002446C0_004BDF78.f60;
            if (w == 0) {
                camera_scripted_set_position(0, D_L01_002446C0_004BDF78.xD0);
                camera_scripted_set_angles(0, D_L01_002446C0_004BDF78.xE0);
            }
            fe_func_003D0B20();
            fe_func_003E55B8();
            if (D_L01_002446C0_004BDF78.mode == 5) challenge_current_index_us = vendor_saved_challenge_index_us;
        }
        break;
    case 1:
        if (hero_pad_us->held & 0x8000) D_L01_001E1008_004BA3E0++;
        else D_L01_001E1008_004BA3E0 = 0;
        if (hero_pad_us->held & 0x2000) vendor_right_hold_frames_us++;
        else vendor_right_hold_frames_us = 0;
        if (D_L01_002446C0_004BDF78.fade == 0) {
            D_L01_002446C0_004BDF78.alpha += 3;
            if (D_L01_002446C0_004BDF78.alpha >= 0x80) {
                D_L01_002446C0_004BDF78.alpha = 0x80;
                D_L01_002446C0_004BDF78.fade = 2;
            }
        } else if (D_L01_002446C0_004BDF78.fade == 1) {
            D_L01_002446C0_004BDF78.spin *= 0.9f;
            D_L01_002446C0_004BDF78.alpha -= 16;
            if (D_L01_002446C0_004BDF78.alpha <= 0) {
                D_L01_001DABE0_004BA3E0--;
                if (D_L01_001DABE0_004BA3E0 <= 0) {
                    D_L01_002446C0_004BDF78.fade = 3;
                    D_L01_001DABE0_004BA3E0 = 5;
                }
                D_L01_002446C0_004BDF78.alpha = 0;
                D_L01_002446C0_004BDF78.spin = 0.0f;
            }
        }
        if (D_L01_002446C0_004BDF78.shown && D_L01_002446C0_004BDF78.mode != 0) {
            for (i = 0; i < D_L01_002446C0_004BDF78.nobjs; i++) {
                o = &D_L01_002446C0_004BDF78.objs[i];
                fe_func_0038D000(&o->pos, D_L01_002446C0_004BDF78.matrix, D_L01_002446C0_004BDF78.anchor + 0xC0);
                __asm__("lqc2 $vf1, %0\n\tlqc2 $vf2, %1" : : "m"(o->pos), "m"(*(V4_004BDF78 *)(D_L01_002446C0_004BDF78.anchor + 0x10)) : "vf1", "vf2");
                __asm__("vadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(o->pos) : : "vf1");
                s = *(f32 *)(o->info + 0x24) * D_L01_002446C0_004BDF78.spin;
                if (display_is_50hz_us[0xAD]) s = s * vendor_strip_label_offset_x;
                o->scale = s;
                if (o->kind == 0x10E3) o->alpha = D_L01_002446C0_004BDF78.alpha / 2;
                else o->alpha = D_L01_002446C0_004BDF78.alpha;
                if (D_L01_002446C0_004BDF78.mode != 2) {
                    o->rz = fe_func_0038DAB8(o->rz, scale_by_frame_time_inverse(0.01f));
                } else {
                    sy = stick_004BDF78(D_001D52FC_sda->stickx);
                    sx = stick_004BDF78(D_001D52FC_sda->sticky);
                    if (D_L01_002446C0_004BDF78.idle <= 0 || D_L01_002446C0_004BDF78.active != 0) {
                        D_L01_002446C0_004BDF78.rotx = fe_func_0038DAB8(D_L01_002446C0_004BDF78.rotx,
                            (D_L01_002446C0_004BDF78.goalx - D_L01_002446C0_004BDF78.rotx) / 150.0f);
                        D_L01_002446C0_004BDF78.roty = fe_func_0038DAB8(D_L01_002446C0_004BDF78.roty,
                            (D_L01_002446C0_004BDF78.goaly - D_L01_002446C0_004BDF78.roty) / 150.0f);
                        D_L01_002446C0_004BDF78.rotz = fe_func_0038DAB8(D_L01_002446C0_004BDF78.rotz,
                            (D_L01_002446C0_004BDF78.goalz - D_L01_002446C0_004BDF78.rotz) / 150.0f);
                    } else {
                        D_L01_002446C0_004BDF78.rotz = fe_func_0038DAB8(D_L01_002446C0_004BDF78.rotz, sy);
                        D_L01_002446C0_004BDF78.roty = fe_func_0038DAB8(D_L01_002446C0_004BDF78.roty, sx);
                    }
                    o->rx = D_L01_002446C0_004BDF78.rotx;
                    o->ry = D_L01_002446C0_004BDF78.roty;
                    o->rz = D_L01_002446C0_004BDF78.rotz;
                    if (fabs(sy) > 0.0001f || fabs(sx) > 0.0001f) D_L01_002446C0_004BDF78.idle = 180;
                }
                fe_func_003C7C38(o);
                if (D_L01_002446C0_004BDF78.mode != 2 && D_L01_002446C0_004BDF78.mode != 5
                    && D_L01_002446C0_004BDF78.mode != 3) {
                    fe_func_0038CE20(&t, o, 0.0009765625f);
                    o->pos.x = o->pos.x + (o->pos.x - t.x);
                    o->pos.y = o->pos.y + (o->pos.y - t.y);
                    fe_func_003C7C38(o);
                }
            }
            if (D_L01_002446C0_004BDF78.idle > 0) D_L01_002446C0_004BDF78.idle--;
        }
        if (!D_L01_002446C0_004BDF78.locked && D_L01_002446C0_004BDF78.fade == 3
            && D_L01_002446C0_004BDF78.active == 0 && D_L01_002446C0_004BDF78.scroll == 0) {
            vendor_preview();
        }
        D_L01_002446C0_004BDF78.timer++;
        vendor_input_update();
        vendor_confirm();
        func_L01_004BE2F8();
        vendor_prev_pressed_buttons_us = hero_pad_us->pressed;
        fe_func_00396568(1);
        fe_func_003AF498();
        gui_sources_update();
        hud_weapon_fill_us(0);
        break;
    }
    fe_func_003A4288();
}
/* localdecomp:end func_L01_004BA3E0 */
