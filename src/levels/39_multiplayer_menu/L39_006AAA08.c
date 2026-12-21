#include "common.h"

/* localdecomp:start func_L39_006AAA08 */
typedef struct {
    u8 pad[0x110];
    void *items[0x40];
} KeyboardData;
typedef struct {
    u8 pad[0x60];
    struct {
        u8 pad[0x30];
        void (*getPosition)(void *, f32 *, f32 *);
        void (*getSize)(void *, f32 *, f32 *);
    } *methods;
} KeyboardWidget;

extern void func_L39_006B7E90(s32, s32, s32, s32, s32);
extern s32 func_L39_0068AEF8(void *, s32);
extern void func_L39_006AB780(void *, s32, s32);
extern void func_L39_006AB098(void *);
extern void func_L39_006AB8A8(void *);
extern void func_L39_006AB7E0(void *, s32);
extern s32 func_L39_006A90F0(s32);
extern s32 func_L39_006A8FB0(s32);
extern s32 func_L39_00688340(s32, s32, s32);
extern void func_L39_006AB300(void *, s32, s32);
extern void func_L39_006AB8F8(void *);
extern void func_L39_00689F00(void *, f32, f32, f32, f32, f32, f32, s32, s32, s32);
extern void *func_L39_006ABBB8(void *);
extern void *func_001206F4(void *, void *);
extern s32 D_001A43E8 __attribute__((section(".data")));
extern u8 *D_001DC204_sda;

extern s32 D_L39_0024D158;
extern s32 D_L39_0024D15C[] __attribute__((section(".sdata")));

/* the menu manager's next state (D_L39_00247914->f284 in L39_006992D8.c) */
/* setMenuState_006AAA08: (id) Request the next menu screen. */
static __inline__ void setMenuState_006AAA08(s32 id) {
    *(s32 *)(D_001DC204_sda + 0x284) = id;
}

/* mp_keyboard_input: (screen, event) Process USB keys and controller commands. Commit trimmed
 * text on Done or dismiss without copying on cancel. Return 1 for a handled event, 0 otherwise. */
s32 func_L39_006AAA08(u8 *screen, s32 event) {
    s32 i;
    s32 keyCode;
    s32 pages;
    s32 page;
    s32 glyph;
    s32 lo;
    u8 hi;
    s32 focus;
    u8 *keyData;
    KeyboardWidget *widget;
    f32 x;
    f32 y;
    f32 width;
    f32 height;

    func_L39_006B7E90(1, 0, 0x190, 0, 0x82);
    (*(s32 *)(screen + 0x398))++;
    if (func_L39_0068AEF8(screen, event)) {
        return 1;
    }
    /* Profile entry can be cancelled if the memory card stops being ready. */
    if (screen[0x3BC] != 0 && D_001A43E8 != 2) {
        setMenuState_006AAA08(0x2C);
        return 1;
    }
    if (D_L39_0024D158 != 0) {
        for (i = 0; i < D_L39_0024D158; i++) {
            keyCode = D_L39_0024D15C[i];
            /* The high bit marks a special USB key. Ordinary keys carry character codes. */
            if (keyCode == (s32)0x80000039) {
                func_L39_006AB780(screen, screen[0x2A9], screen[0x2A8] ^ 1);
            } else if (keyCode == (s32)0x800000E1) {
                func_L39_006AB780(screen, screen[0x2A9] ^ 1, screen[0x2A8]);
            } else if (keyCode == (s32)0x800000E2) {
                pages = *(s32 *)(screen + 0x2B4);
                if (pages >= 3) {
                    page = *(s32 *)(screen + 0x2B0);
                    if (page < 2) {
                        *(s32 *)(screen + 0x2B0) = 2;
                    } else {
                        *(s32 *)(screen + 0x2B0) = page + 1;
                        if (page + 1 >= pages) {
                            *(s32 *)(screen + 0x2B0) = 0;
                        }
                    }
                }
                func_L39_006AB098(screen);
            } else if (keyCode == 8) {
                func_L39_006AB8A8(screen);
            } else if (keyCode == 0x1B) {
                setMenuState_006AAA08(0x2C);
            } else if (keyCode == 9) {
                func_L39_006AB7E0(screen, 0x20);
                func_L39_006AB7E0(screen, 0x20);
            } else if (keyCode == 10) {
                *(s16 *)(screen + 0x2B8) = 1;
                func_001206F4(*(void **)(screen + 0x2C4), func_L39_006ABBB8(screen));
                setMenuState_006AAA08(0x2C);
                return 1;
            } else if (keyCode >= 0) {
                if ((u32)(keyCode - 0x20) < 0xE1) {
                    if (func_L39_006A90F0(keyCode) || D_L39_0024D15C[i] == 0x20) {
                        glyph = func_L39_006A8FB0(*(s16 *)&D_L39_0024D15C[i]);
                        lo = glyph & 0xFF;
                        glyph >>= 8;
                        hi = glyph;
                        if (hi & 0x80) {
                            func_L39_006AB7E0(screen, hi);
                        }
                        func_L39_006AB7E0(screen, lo);
                    }
                }
            }
        }
    }
    if ((event == 7 && *(s32 *)(screen + 0x290) == 0x2F) || event == 0xB) {
        func_L39_00688340(3, 0, 0);
        func_L39_006AB780(screen, screen[0x2A9] ^ 1, 0);
        return 1;
    }
    if ((event == 7 && *(s32 *)(screen + 0x290) == 0x30) || event == 0xC) {
        func_L39_00688340(3, 0, 0);
        func_L39_006AB780(screen, 0, screen[0x2A8] ^ 1);
        return 1;
    }
    if ((event == 7 && *(s32 *)(screen + 0x290) == 0x31) || event == 0xE) {
        func_L39_00688340(3, 0, 0);
        func_L39_006AB7E0(screen, 0x20);
        return 1;
    }
    if ((event == 7 && *(s32 *)(screen + 0x290) == 0x32) || event == 6) {
        func_L39_00688340(3, 0, 0);
        *(s16 *)(screen + 0x2B8) = 1;
        func_001206F4(*(void **)(screen + 0x2C4), func_L39_006ABBB8(screen));
        setMenuState_006AAA08(0x2C);
        return 1;
    }
    if ((event == 7 && *(s32 *)(screen + 0x290) == 0x33) || event == 8) {
        func_L39_00688340(5, 0, 0);
        func_L39_006AB8A8(screen);
        return 1;
    }
    if (event == 7) {
        if (*(s32 *)(screen + 0x290) >= 2) {
            if (*(s32 *)(screen + 0x290) < 0x2F) {
                func_L39_00688340(4, 0, 0);
                keyData = ((KeyboardData *)screen)->items[*(s32 *)(screen + 0x290)];
                {
                    s32 leadByte = keyData[0x14];
                    s32 trailByte = keyData[0x15];
                    func_L39_006AB7E0(screen, leadByte);
                    if (leadByte & 0x80) {
                        func_L39_006AB7E0(screen, trailByte);
                    }
                }
                return 1;
            }
        }
    }
    if ((event == 7 && *(s32 *)(screen + 0x290) == 0x34) || event == 5) {
        if (event == 7) {
            func_L39_00688340(4, 0, 0);
        } else {
            func_L39_00688340(0x17, 0, 0);
        }
        setMenuState_006AAA08(0x2C);
        return 1;
    }
    if ((event == 7 && *(s32 *)(screen + 0x290) == 0x35) || event == 0xF) {
        func_L39_00688340(3, 0, 0);
        return 1;
    }
    if (event == 3) {
        func_L39_00688340(3, 0, 0);
        func_L39_006AB300(screen, 0, -1);
        return 1;
    }
    if (event == 4) {
        func_L39_00688340(3, 0, 0);
        func_L39_006AB300(screen, 0, 1);
        return 1;
    }
    if (event == 1) {
        func_L39_00688340(3, 0, 0);
        func_L39_006AB300(screen, -1, 0);
        return 1;
    }
    if (event == 2) {
        func_L39_00688340(3, 0, 0);
        func_L39_006AB300(screen, 1, 0);
        return 1;
    }
    func_L39_006AB8F8(screen);
    focus = *(s32 *)(screen + 0x290);
    if ((u32)(focus - 2) < 0x32) {
        widget = ((KeyboardData *)screen)->items[focus];
        widget->methods->getPosition(widget, &x, &y);
        widget = ((KeyboardData *)screen)->items[*(s32 *)(screen + 0x290)];
        widget->methods->getSize(widget, &width, &height);
        func_L39_00689F00(screen, x, y, width, height, 0.026f, 0.25f, 0, 3, 3);
    } else {
        func_L39_00689F00(screen, 2.0f, 2.0f, 0.0f, 0.0f, 0.026f, 0.25f, 0, 3, 3);
    }
    return 0;
}
/* localdecomp:end func_L39_006AAA08 */
