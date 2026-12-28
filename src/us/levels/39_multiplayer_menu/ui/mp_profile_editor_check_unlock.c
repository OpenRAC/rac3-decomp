#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/moby.h"
#include "structs/globals_network.h"
#include "structs/pad.h"
#include "structs/mp_widgets.h"

/*
 * NTSC-U version of `mp_profile_editor_check_unlock` in
 * src/levels/39_multiplayer_menu/ui/mp_profile_editor_setup_skins.c. Constants changed from PAL to
 * NTSC-U: 0.0 -> 0.6 (twice).
 */
extern s32 text_get_us(s32);
extern s32 D_001DDA04_sda;
extern u8 mp_profile_working_copy_us[];
extern u8 *mp_strcpy_us(u8 *, u8 *);

/* localdecomp:start func_L39_006B6298 */
extern s32 mp_profile_editor_button_for_digit(void *, u32);
__asm__(".extern D_001DDA04_sda, 4");
extern u8 mp_profile_working_copy_name_us[];
extern s32 mp_strlen_us(u8 *);
__asm__(".extern D_L39_0024D860, 16");
__asm__(".extern D_L39_002412E4, 16");
__asm__(".extern D_L39_00247914_6B8D88, 16");
extern struct MpLobbyContext *mp_lobby_context_us;
extern struct Pad *mp_active_pad_us;
extern void *D_L39_00247914_6B8D88;
extern u8 D_L39_002492B0[];
extern void mp_news_uppercase_us(void *, u8 *);
extern s32 mp_menu_message_box(void *, s32, void *, s32, s32, f32);

/* Check the two skin unlock sequences and enable the corresponding skin when all eight inputs
   match. */
void mp_profile_editor_check_unlock_us(struct MpProfileEditorScreen *p) {
    u8 buf[32];
    s32 n;
    s32 i;
    u32 h;
    u32 a;
    s32 sh;
    u32 mk;
    s32 r;
    u32 m;
    struct MpWidget *obj;
    u8 *rec;
    void *d;

    n = mp_strlen_us(mp_profile_working_copy_name_us + D_001DDA04_sda * 0x1F0);
    if (n == 0) {
        return;
    }
    mp_strcpy_us(buf, mp_profile_working_copy_name_us + D_001DDA04_sda * 0x1F0);
    mp_news_uppercase_us(mp_lobby_context_us->news, buf);
    h = 0;
    for (i = 0; i < n; i++) {
        h += buf[i] * (i + 1);
    }
    a = h * 0xE1234567;
    h = h * 0xE76B492C;
    if (p->counter >= 0) {
        sh = p->counter * 4;
        mk = 0xF << sh;
        r = ((s32 (*)(void *, u32, s32))mp_profile_editor_button_for_digit)(p, (h & mk) >> sh, 0);
        m = mp_active_pad_us->menu_pressed;
        if (m & r) {
            if (++p->counter == 8) {
                d = D_L39_00247914_6B8D88;
                mp_menu_message_box(d, text_get_us(0x1A5E), D_L39_002492B0, 4, 0, BY_VERSION(0.6f, 0.6f, 0.0f));
                rec = mp_profile_working_copy_us + D_001DDA04_sda * 0x1F0;
                rec[0x50] |= 0x80;
                obj = p->selector;
                obj->vtable->set_cursor(obj, 0x15);
                p->counter = -2;
            }
        } else if (m & 0xF000) {
            p->counter = -1;
        }
    }
    if (p->counter2 >= 0) {
        sh = p->counter2 * 4;
        mk = 0xF << sh;
        r = ((s32 (*)(void *, u32, s32))mp_profile_editor_button_for_digit)(p, (a & mk) >> sh, 0);
        m = mp_active_pad_us->menu_pressed;
        if (m & r) {
            if (++p->counter2 == 8) {
                d = D_L39_00247914_6B8D88;
                mp_menu_message_box(d, text_get_us(0x1A5D), D_L39_002492B0, 4, 0, BY_VERSION(0.6f, 0.6f, 0.0f));
                rec = mp_profile_working_copy_us + D_001DDA04_sda * 0x1F0;
                rec[0x50] |= 0x40;
                obj = p->selector;
                obj->vtable->set_cursor(obj, 0x12);
                p->counter2 = -2;
            }
        } else if (m & 0xF000) {
            p->counter2 = -1;
        }
    }
}
/* localdecomp:end func_L39_006B6298 */
