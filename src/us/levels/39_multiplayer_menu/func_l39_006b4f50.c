#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_006B4F50 */
typedef struct V_006B4F50 {
    char _p0[0x14];
    s32 (*f14)(void *, s32);
    char _p1[0x4C];
    s32 (*f64)(void *);
    char _p2[0x20];
    void (*f88)(void *, s32);
    s32 (*f8C)(void *);
} V_006B4F50;
typedef struct C_006B4F50 {
    char _p0[0x60];
    V_006B4F50 *f60;
} C_006B4F50;
typedef struct S_006B4F50 {
    char _p0[0x118];
    C_006B4F50 *f118;
    C_006B4F50 *f11C;
    char _p1[8];
    C_006B4F50 *f128;
    char _p2[8];
    C_006B4F50 *f134;
    char _p3[0x158];
    s32 f290;
    char _p4[0x20];
    s32 f2B4;
    s32 f2B8;
} S_006B4F50;
typedef struct { char _p0[8]; s32 f8; char _pC[4]; s32 f10; } S_Hd;
typedef struct { char _p0[0x1A0]; u32 f1A0; } S_Pd;

extern S_Hd mp_memcard_block_us;
extern s32 D_001DDA08_sda;
__asm__(".extern D_001DDA08_sda, 4");
extern s32 D_001DDA04_sda;
__asm__(".extern D_001DDA04_sda, 4");
extern s32 D_001DDA34_sda;
__asm__(".extern D_001DDA34_sda, 4");
extern S_Pd *D_001D5A54_sda_006B4F50;
__asm__(".extern D_001D5A54_sda_006B4F50, 4");
extern u8 mp_profile_working_copy_us[];
extern void mp_profile_editor_check_unlock_us(void *);
extern void mp_profile_editor_refresh_us(void *);
extern s32 mp_menu_input(void *, s32);
extern void level_sound_play_now(s32, s32, s32);
extern s32 mp_profile_editor_activate(void *);
extern s32 mp_profile_editor_validate_us(void *);
extern s32 func_L39_006B4EE8(void *);
extern s32 mp_profile_editor_highlight_us(void *);

/* Handles a menu event for a multi-part menu screen: resets pending flags, cycles a list selection
 * on the left and right events, forwards the event to child widgets and a case table, and returns 1
 * when the event was consumed. */
s32 func_L39_006B4F50(S_006B4F50 *o, s32 *ev) {
    s32 a1;
    s32 s1;
    s32 s2;
    if ((D_001DDA08_sda != 0 && mp_memcard_block_us.f8 == 2) || (mp_memcard_block_us.f8 == 2 && mp_memcard_block_us.f10 != 0)) {
        D_001DDA08_sda = 0;
        D_001DDA34_sda = 7;
        return 1;
    }
    if (D_001DDA04_sda != -1 && (D_001D5A54_sda_006B4F50->f1A0 & 1)) {
        mp_profile_editor_check_unlock_us(o);
        mp_profile_editor_refresh_us(o);
        return 1;
    }
    if (o->f2B4 != -2) o->f2B4 = 0;
    if (o->f2B8 != -2) o->f2B8 = 0;
    if (D_001DDA04_sda != -1) {
        if (mp_profile_working_copy_us[D_001DDA04_sda * 0x1F0 + 0x50] & 0x80) o->f2B4 = -2;
        if (mp_profile_working_copy_us[D_001DDA04_sda * 0x1F0 + 0x50] & 0x40) o->f2B8 = -2;
    }
    if (o->f290 == 6) {
        a1 = o->f128->f60->f8C(o->f128);
        if ((u32)(*ev - 3) < 2 || *ev == 7) {
            if (*ev == 3) {
                a1--;
                if (a1 < 0) a1 = (o->f2B4 == -2) ? 0x15 : 0x14;
                if (a1 == 0x12) {
                    if (o->f2B8 != -2) a1 = 0x11;
                }
            } else if (*ev == 4 || *ev == 7) {
                a1++;
                if (a1 == 0x12) {
                    if (o->f2B8 != -2) a1 = 0x13;
                }
                if (a1 == 0x15) {
                    if (o->f2B4 != -2) a1 = 0x16;
                }
                if (a1 >= 0x16) a1 = 0;
            }
            o->f128->f60->f88(o->f128, a1);
            mp_profile_editor_refresh_us(o);
            return 1;
        }
    }
    mp_profile_editor_refresh_us(o);
    s2 = mp_menu_input(o, *ev);
    s1 = o->f290;
    if (s1 == 7) {
        s2 = o->f134->f60->f14(o->f134, *ev);
        if (*ev == s1 || *ev == 3 || *ev == 4) level_sound_play_now(3, 0, 0);
    }
    switch (*ev) {
    case 7:
        if (mp_profile_editor_activate(o) != 0) return 1;
        break;
    case 6:
        if (mp_profile_editor_validate_us(o) != 0) return 1;
        s2 = 1;
        break;
    case 5:
        if (func_L39_006B4EE8(o) != 0) return 1;
        break;
    case 3:
    case 4:
        if (o->f290 != 2) return 1;
        if (o->f118->f60->f64(o->f118) != 0) o->f11C->f60->f14(o->f11C, 7);
        break;
    }
    if (mp_profile_editor_highlight_us(o) != 0) return 1;
    return s2 != 0;
}
/* localdecomp:end func_L39_006B4F50 */
