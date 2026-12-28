#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L39_006A80B8 */
#ifdef VERSION_KR
/* Only the Korean version has this flag. mp_profile_editor_open sets it, mp_profile_editor_close clears it. */
extern u8 mp_profile_editor_is_open;
#endif
typedef struct {
    u8 pad[0x60];
    struct {
        u8 pad[0x30];
        void (*f30)(void *, f32 *, f32 *);
        void (*f34)(void *, f32 *, f32 *);
    } *vt;
} E_006AAA08;

extern void mp_profile_editor_set_preview_clip(s32, s32, s32, s32, s32);
extern s32 mp_menu_input(void *, s32);
extern void mp_keyboard_set_modifiers(void *, s32, s32);
extern void mp_keyboard_update_labels(void *);
extern void mp_keyboard_delete(void *);
extern void func_L39_006A8E90_006A80B8(void *, s32);
extern s32 mp_keyboard_has_character(s32);
extern s32 mp_keyboard_glyph(s32);
extern s32 level_sound_play_now(s32, s32, s32);
extern void mp_keyboard_move(void *, s32, s32);
extern void mp_keyboard_refresh_text(void *);
extern void mp_menu_highlight_set(void *, f32, f32, f32, f32, f32, f32, s32, s32, s32);
extern void *mp_keyboard_trim(void *);
extern void *mp_strcpy_us(void *, void *);
extern s32 mp_first_card_type_us __attribute__((section(".data")));
extern u8 *D_001DC1E4_sda;

extern s32 D_L39_0024D258_006A80B8;
extern s32 D_L39_0024D25C_006A80B8[] __attribute__((section(".sdata")));

typedef struct {
    /* 0x000 */ u8 pad_00[0x64];
    /* 0x064 */ u8 *unk_64;
    /* 0x068 */ u8 pad_68[0x21C];
    /* 0x284 */ s32 unk_284;
} SdaDataView2;


/* the menu manager's next state (D_L39_00247914->f284 in L39_006992D8.c) */
static __inline__ void setMenuState_006AAA08(s32 id) {
    ((SdaDataView2 *)D_001DC1E4_sda)->unk_284 = id;
}

/* Process USB keys and controller commands. Commit trimmed text on Done or dismiss without
   copying on cancel. Return 1 for a handled event, 0 otherwise. */
s32 mp_keyboard_input_us(struct MpKeyboardScreen *p, s32 cmd) {
    s32 i;
    s32 v;
    s32 n;
    s32 c;
    s32 r;
    s32 lo;
    u8 hi;
    s32 t;
    u8 *q;
    E_006AAA08 *o;
    f32 x;
    f32 y;
    f32 w;
    f32 h;

    mp_profile_editor_set_preview_clip(1, 0, 0x190, 0, 0x82);
    (p->counter)++;
    if (mp_menu_input(p, cmd)) {
        return 1;
    }
    if (p->unk_3BC != 0 && mp_first_card_type_us != 2) {
        setMenuState_006AAA08(0x2C);
        return 1;
    }
    if (D_L39_0024D258_006A80B8 != 0) {
        for (i = 0; i < D_L39_0024D258_006A80B8; i++) {
            v = D_L39_0024D25C_006A80B8[i];
            if (v == (s32)0x80000039) {
                mp_keyboard_set_modifiers(p, p->shift, p->caps ^ 1);
            } else if (v == (s32)0x800000E1) {
                mp_keyboard_set_modifiers(p, p->shift ^ 1, p->caps);
            } else if (v == (s32)0x800000E2) {
                n = p->pages;
                if (n >= 3) {
                    c = p->page;
                    if (c < 2) {
                        p->page = 2;
                    } else {
                        p->page = c + 1;
                        if (c + 1 >= n) {
                            p->page = 0;
                        }
                    }
                }
                mp_keyboard_update_labels(p);
            } else if (v == 8) {
                mp_keyboard_delete(p);
            } else if (v == 0x1B) {
                setMenuState_006AAA08(0x2C);
            } else if (v == 9) {
#ifdef VERSION_KR
                if (mp_profile_editor_is_open == 0)
#endif
                {
                    func_L39_006A8E90_006A80B8(p, 0x20);
                    func_L39_006A8E90_006A80B8(p, 0x20);
                }
            } else if (v == 10) {
                p->unk_2B8 = 1;
                mp_strcpy_us(p->unk_2C4, mp_keyboard_trim(p));
                setMenuState_006AAA08(0x2C);
                return 1;
            } else if (v >= 0) {
                if ((u32)(v - 0x20) < 0xE1) {
                    if (mp_keyboard_has_character(v) || D_L39_0024D25C_006A80B8[i] == 0x20) {
                        r = mp_keyboard_glyph(*(s16 *)&D_L39_0024D25C_006A80B8[i]);
                        lo = r & 0xFF;
                        r >>= 8;
                        hi = r;
#ifdef VERSION_KR
                        /* The profile editor takes no space, quote or percent sign. */
                        if (mp_profile_editor_is_open == 0 || (lo != 0x20 && lo != 0x27 && lo != 0x22 && lo != 0x25) || (hi & 0x80))
#endif
                        {
                            if (hi & 0x80) {
                                func_L39_006A8E90_006A80B8(p, hi);
                            }
                            func_L39_006A8E90_006A80B8(p, lo);
                        }
                    }
                }
            }
        }
    }
    if ((cmd == 7 && p->focus == 0x2F) || cmd == 0xB) {
        level_sound_play_now(3, 0, 0);
        mp_keyboard_set_modifiers(p, p->shift ^ 1, 0);
        return 1;
    }
    if ((cmd == 7 && p->focus == 0x30) || cmd == 0xC) {
        level_sound_play_now(3, 0, 0);
        mp_keyboard_set_modifiers(p, 0, p->caps ^ 1);
        return 1;
    }
    if ((cmd == 7 && p->focus == 0x31) || cmd == 0xE) {
        level_sound_play_now(3, 0, 0);
#ifdef VERSION_KR
        if (mp_profile_editor_is_open == 0)
#endif
        {
            func_L39_006A8E90_006A80B8(p, 0x20);
        }
        return 1;
    }
    if ((cmd == 7 && p->focus == 0x32) || cmd == 6) {
        level_sound_play_now(3, 0, 0);
        p->unk_2B8 = 1;
        mp_strcpy_us(p->unk_2C4, mp_keyboard_trim(p));
        setMenuState_006AAA08(0x2C);
        return 1;
    }
    if ((cmd == 7 && p->focus == 0x33) || cmd == 8) {
        level_sound_play_now(5, 0, 0);
        mp_keyboard_delete(p);
        return 1;
    }
    if (cmd == 7) {
        if (p->focus >= 2) {
            if (p->focus < 0x2F) {
                level_sound_play_now(4, 0, 0);
                q = ((KeyboardData *)p)->items[p->focus];
                {
                    s32 k0 = q[0x14];
                    s32 k1 = q[0x15];
#ifdef VERSION_KR
                    if (mp_profile_editor_is_open == 0 || (k0 != 0x20 && k0 != 0x27 && k0 != 0x22 && k0 != 0x25))
#endif
                    {
                        func_L39_006A8E90_006A80B8(p, k0);
                        if (k0 & 0x80) {
                            func_L39_006A8E90_006A80B8(p, k1);
                        }
                    }
                }
                return 1;
            }
        }
    }
    if ((cmd == 7 && p->focus == 0x34) || cmd == 5) {
        if (cmd == 7) {
            level_sound_play_now(4, 0, 0);
        } else {
            level_sound_play_now(0x17, 0, 0);
        }
        setMenuState_006AAA08(0x2C);
        return 1;
    }
    if ((cmd == 7 && p->focus == 0x35) || cmd == 0xF) {
        level_sound_play_now(3, 0, 0);
        return 1;
    }
    if (cmd == 3) {
        level_sound_play_now(3, 0, 0);
        mp_keyboard_move(p, 0, -1);
        return 1;
    }
    if (cmd == 4) {
        level_sound_play_now(3, 0, 0);
        mp_keyboard_move(p, 0, 1);
        return 1;
    }
    if (cmd == 1) {
        level_sound_play_now(3, 0, 0);
        mp_keyboard_move(p, -1, 0);
        return 1;
    }
    if (cmd == 2) {
        level_sound_play_now(3, 0, 0);
        mp_keyboard_move(p, 1, 0);
        return 1;
    }
    mp_keyboard_refresh_text(p);
    t = p->focus;
    if ((u32)(t - 2) < 0x32) {
        o = ((KeyboardData *)p)->items[t];
        o->vt->f30(o, &x, &y);
        o = ((KeyboardData *)p)->items[p->focus];
        o->vt->f34(o, &w, &h);
        mp_menu_highlight_set(p, x, y, w, h, 0.026f, 0.25f, 0, 3, 3);
    } else {
        mp_menu_highlight_set(p, 2.0f, 2.0f, 0.0f, 0.0f, 0.026f, 0.25f, 0, 3, 3);
    }
    return 0;
}
/* localdecomp:end func_L39_006A80B8 */
