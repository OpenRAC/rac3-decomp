#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_006B8D88 (src/levels/39_multiplayer_menu/L39_006B8458.c): 0.0 -> 0.6 (twice) */
extern s32 fe_func_00381FF0(s32);
extern s32 fe_func_00381FF0(s32);
extern s32 D_001DDA04_sda;
extern u8 mp_profile_working_copy_us[];
typedef struct S_006B8698_W {
    u8 pad[0x60];
    void **vt;
} S_006B8698_W;
typedef struct S_006B8698 {
    u8 pad[0x110];
    S_006B8698_W *w[11];
} S_006B8698;
typedef struct S_006B8698_A {
    f32 x, y, w, h;
    s32 c;
} S_006B8698_A;
typedef struct S_006B8698_B {
    s32 n;
    f32 x, y, w, h;
    s32 c;
} S_006B8698_B;
typedef struct S_006B8698_C {
    f32 x, y, w, h;
    f32 unk10;
    f32 dy;
} S_006B8698_C;
typedef struct ProfileEditorSkinData {
     s32 f0;
     u8 pad4[0x19];
     u8 f1D[0x20];
     u8 f3D[0x10];
     u8 f4D;
     u8 f4E;
     u8 f4F;
     u8 f50;
     u8 pad51[0x11F];
     u8 f170;
     u8 pad171;
     s16 f172;
     u8 pad174[0x7C];
} ProfileEditorSkinData;
extern u8 mp_profile_working_copy_us[];
extern s32 D_001DDA04_sda;
extern u8 *func_001206F4(u8 *, u8 *);

/* localdecomp:start func_L39_006B6298 */
extern s32 mp_profile_editor_button_for_digit(void *, u32);
__asm__(".extern D_001DDA04_sda, 4");
extern s32 D_001DDA04_sda;
extern u8 mp_profile_working_copy_us[];
extern u8 mp_profile_working_copy_name_us[];
extern s32 func_00120884(u8 *);
extern u8 *func_001206F4(u8 *, u8 *);
__asm__(".extern D_L39_0024D860, 16");
__asm__(".extern D_L39_002412E4, 16");
__asm__(".extern D_L39_00247914_6B8D88, 16");
extern u8 *mp_lobby_context_us;
extern u8 *mp_active_pad_us;
extern void *D_L39_00247914_6B8D88;
extern u8 D_L39_002492B0[];
extern void mp_news_uppercase_us(void *, u8 *);
extern s32 fe_func_00381FF0(s32);
extern s32 mp_menu_message_box(void *, s32, void *, s32, s32, f32);

void mp_profile_editor_check_unlock_us(void *p) {
    u8 buf[32];
    s32 n;
    s32 i;
    u32 h;
    u32 a;
    s32 sh;
    u32 mk;
    s32 r;
    u32 m;
    void *obj;
    u8 *rec;
    void *d;

    n = func_00120884(mp_profile_working_copy_name_us + D_001DDA04_sda * 0x1F0);
    if (n == 0) {
        return;
    }
    func_001206F4(buf, mp_profile_working_copy_name_us + D_001DDA04_sda * 0x1F0);
    mp_news_uppercase_us(*(void **)(mp_lobby_context_us + 0x54), buf);
    h = 0;
    for (i = 0; i < n; i++) {
        h += buf[i] * (i + 1);
    }
    a = h * 0xE1234567;
    h = h * 0xE76B492C;
    if (*(s32 *)((u8 *)p + 0x2B4) >= 0) {
        sh = *(s32 *)((u8 *)p + 0x2B4) * 4;
        mk = 0xF << sh;
        r = ((s32 (*)(void *, u32, s32))mp_profile_editor_button_for_digit)(p, (h & mk) >> sh, 0);
        m = *(u32 *)(mp_active_pad_us + 0x1C4);
        if (m & r) {
            if (++*(s32 *)((u8 *)p + 0x2B4) == 8) {
                d = D_L39_00247914_6B8D88;
                mp_menu_message_box(d, fe_func_00381FF0(0x1A5E), D_L39_002492B0, 4, 0, 0.6f);
                rec = mp_profile_working_copy_us + D_001DDA04_sda * 0x1F0;
                rec[0x50] |= 0x80;
                obj = *(void **)((u8 *)p + 0x128);
                (*(void (**)(void *, s32))(*(u8 **)((u8 *)obj + 0x60) + 0x88))(obj, 0x15);
                *(s32 *)((u8 *)p + 0x2B4) = -2;
            }
        } else if (m & 0xF000) {
            *(s32 *)((u8 *)p + 0x2B4) = -1;
        }
    }
    if (*(s32 *)((u8 *)p + 0x2B8) >= 0) {
        sh = *(s32 *)((u8 *)p + 0x2B8) * 4;
        mk = 0xF << sh;
        r = ((s32 (*)(void *, u32, s32))mp_profile_editor_button_for_digit)(p, (a & mk) >> sh, 0);
        m = *(u32 *)(mp_active_pad_us + 0x1C4);
        if (m & r) {
            if (++*(s32 *)((u8 *)p + 0x2B8) == 8) {
                d = D_L39_00247914_6B8D88;
                mp_menu_message_box(d, fe_func_00381FF0(0x1A5D), D_L39_002492B0, 4, 0, 0.6f);
                rec = mp_profile_working_copy_us + D_001DDA04_sda * 0x1F0;
                rec[0x50] |= 0x40;
                obj = *(void **)((u8 *)p + 0x128);
                (*(void (**)(void *, s32))(*(u8 **)((u8 *)obj + 0x60) + 0x88))(obj, 0x12);
                *(s32 *)((u8 *)p + 0x2B8) = -2;
            }
        } else if (m & 0xF000) {
            *(s32 *)((u8 *)p + 0x2B8) = -1;
        }
    }
}
/* localdecomp:end func_L39_006B6298 */
