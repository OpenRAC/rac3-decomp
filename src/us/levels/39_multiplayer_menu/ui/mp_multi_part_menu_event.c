#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/pad.h"
#include "structs/globals_save.h"
#include "structs/hero.h"

/* localdecomp:start func_L39_006B4F50 */
typedef struct V_006B4F50 {
    char _p0[0x14];
    s32 (*unk_14)(void *, s32);
    char _p1[0x4C];
    s32 (*unk_64)(void *);
    char _p2[0x20];
    void (*unk_88)(void *, s32);
    s32 (*unk_8C)(void *);
} V_006B4F50;
typedef struct C_006B4F50 {
    char _p0[0x60];
    V_006B4F50 *unk_60;
} C_006B4F50;
typedef struct S_006B4F50 {
    char _p0[0x118];
    C_006B4F50 *unk_118;
    C_006B4F50 *unk_11C;
    char _p1[8];
    C_006B4F50 *unk_128;
    char _p2[8];
    C_006B4F50 *unk_134;
    char _p3[0x158];
    s32 unk_290;
    char _p4[0x20];
    s32 unk_2B4;
    s32 unk_2B8;
} S_006B4F50;

extern struct MpMemcardBlock mp_memcard_block_us;
extern s32 D_001DDA08_sda;
__asm__(".extern D_001DDA08_sda, 4");
extern s32 D_001DDA04_sda;
__asm__(".extern D_001DDA04_sda, 4");
extern s32 D_001DDA34_sda;
__asm__(".extern D_001DDA34_sda, 4");
extern struct Pad *D_001D5A54_sda_006B4F50;
__asm__(".extern D_001D5A54_sda_006B4F50, 4");
extern u8 mp_profile_working_copy_us[];
extern void mp_profile_editor_check_unlock_us(void *);
extern void mp_profile_editor_refresh_us(void *);
extern s32 mp_menu_input(void *, s32);
extern void level_sound_play_now(s32, s32, s32);
extern s32 mp_profile_editor_activate(void *);
extern s32 mp_profile_editor_validate_us(void *);
extern s32 mp_profile_editor_confirm_cancel_us(void *);
extern s32 mp_profile_editor_highlight_us(void *);

/* Handles a menu event for a multi-part menu screen: resets pending flags, cycles a list selection
 * on the left and right events, forwards the event to child widgets and a case table, and returns 1
 * when the event was consumed. */
s32 mp_multi_part_menu_event_us(S_006B4F50 *o, s32 *ev) {
    s32 a1;
    s32 s1;
    s32 s2;
    if (ASIA_OR(D_001DDA08_sda != 0 && mp_memcard_block_us.type == 2 && mp_memcard_block_us.result != 0,
                (D_001DDA08_sda != 0 && mp_memcard_block_us.type == 2) || (mp_memcard_block_us.type == 2 && mp_memcard_block_us.result != 0))) {
        D_001DDA08_sda = 0;
        D_001DDA34_sda = 7;
        return 1;
    }
    if (D_001DDA04_sda != -1 && (D_001D5A54_sda_006B4F50->held & 1)) {
        mp_profile_editor_check_unlock_us(o);
        mp_profile_editor_refresh_us(o);
        return 1;
    }
    if (o->unk_2B4 != -2) o->unk_2B4 = 0;
    if (o->unk_2B8 != -2) o->unk_2B8 = 0;
    if (D_001DDA04_sda != -1) {
        if (mp_profile_working_copy_us[D_001DDA04_sda * 0x1F0 + 0x50] & 0x80) o->unk_2B4 = -2;
        if (mp_profile_working_copy_us[D_001DDA04_sda * 0x1F0 + 0x50] & 0x40) o->unk_2B8 = -2;
    }
    if (o->unk_290 == 6) {
        a1 = o->unk_128->unk_60->unk_8C(o->unk_128);
        if ((u32)(*ev - 3) < 2 || *ev == 7 ASIA_ONLY(|| *ev == 6)) {
            if (*ev == 3) {
                a1--;
                if (a1 < 0) a1 = (o->unk_2B4 == -2) ? 0x15 : 0x14;
                if (a1 == 0x12) {
                    if (o->unk_2B8 != -2) a1 = 0x11;
                }
            } else if (*ev == 4 || *ev == 7 ASIA_ONLY(|| *ev == 6)) {
                a1++;
                if (a1 == 0x12) {
                    if (o->unk_2B8 != -2) a1 = 0x13;
                }
                if (a1 == 0x15) {
                    if (o->unk_2B4 != -2) a1 = 0x16;
                }
                if (a1 >= 0x16) a1 = 0;
            }
#ifdef VERSION_ASIA
            level_sound_play_now(3, 0, 0);
#endif
            o->unk_128->unk_60->unk_88(o->unk_128, a1);
            mp_profile_editor_refresh_us(o);
            return 1;
        }
    }
    mp_profile_editor_refresh_us(o);
    s2 = mp_menu_input(o, *ev);
    s1 = o->unk_290;
    if (s1 == 7) {
        s2 = o->unk_134->unk_60->unk_14(o->unk_134, *ev);
        if (*ev == s1 || *ev == 3 || *ev == 4 ASIA_ONLY(|| *ev == 6)) level_sound_play_now(3, 0, 0);
    }
    switch (*ev) {
#ifdef VERSION_ASIA
    case 6:
#endif
    case 7:
        if (mp_profile_editor_activate(o) != 0) return 1;
        break;
    case ASIA_OR(8, 6):
        if (mp_profile_editor_validate_us(o) != 0) return 1;
        s2 = 1;
        break;
    case 5:
        if (mp_profile_editor_confirm_cancel_us(o) != 0) return 1;
        break;
    case 3:
    case 4:
        if (o->unk_290 != 2) return 1;
        if (o->unk_118->unk_60->unk_64(o->unk_118) != 0) o->unk_11C->unk_60->unk_14(o->unk_11C, 7);
        break;
    }
    if (mp_profile_editor_highlight_us(o) != 0) return 1;
    return s2 != 0;
}
/* localdecomp:end func_L39_006B4F50 */
