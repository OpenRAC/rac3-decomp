#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 D_001D5CAC;
extern u8 D_001425C0[];
/* --- end of declarations from other files --- */

/* localdecomp:start func_00394020 */
/* the copy of func_00393C40 */
#include "vu0.h"
typedef struct {
    s32 f0;
    s32 f4;
    s32 nb[4];
    s32 id;
} Row_00394020;
typedef struct {
    u8 pad0[0x64];
    s32 f64;
    u8 pad68[4];
    s32 f6C;
    u8 st[4];
    s32 sel;
    s32 timer;
    s32 f7C;
} O_00394020;
typedef struct {
    u8 pad0[0x148];
    f32 x;
    f32 y;
    u8 pad150[0x1C0 - 0x150];
    s32 pressed;
    s32 held;
    u8 pad1C8[4];
    s32 f1CC;
    u8 pad1D0[8];
    s32 f1D8;
} Pad_00394020;
typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x84 - 0x14];
    u16 f84;
    u8 pad86[4];
    u16 f8A;
    u8 pad8C[0xF0 - 0x8C];
} T_00394020;
typedef struct { u8 pad0[0x1228]; s32 f1228; u8 pad122C[0x25F8 - 0x122C]; s32 f25F8; } W_00394020;
typedef struct { u8 pad0[0xF0]; u16 fF0; u8 padF2[2]; u32 fF4; u32 fF8; } X_00394020;

extern s32 D_0031D050[];
typedef struct { u8 pad0[0xA4]; u8 bA4; u8 padA5[0xB6 - 0xA5]; u8 bB6; } N_00394020;
extern N_00394020 D_00143950;
extern s32 D_001D5C78;
extern s32 D_001D5C98;
extern s32 D_001D5D5C;
extern u8 D_001D5D58;
extern f32 D_001D5D54;
extern Pad_00394020 *D_001D52FC;
extern u8 D_001A745E[];
extern s32 D_001D9EE8;
extern Row_00394020 **D_001D9EF0;
/* nav defaults {6, 2, 0, 4} at D_001D5D00..0C, read as [2]..[5] (from rac2-decomp's func_0028BE00, D_001A8D90[2..5]) */
extern s32 D_001D5CF8[] __attribute__((section(".sdata")));
extern T_00394020 D_001DAA40[];
extern s16 D_001CCFD4[];
extern W_00394020 D_001A4BE0;
extern X_00394020 D_001A7C10;
extern s32 D_001427F0[];
extern s32 D_001D4C38;
extern s32 D_001D545C;
extern s32 D_001D9F2C;
extern s32 D_001D9F30;
extern s32 D_001D9F28;
extern s32 D_001D9BC8;
__asm__(".extern D_001D5C98, 4");
__asm__(".extern D_001D5D5C, 4");
__asm__(".extern D_001D5D58, 1");
__asm__(".extern D_001D5CAC, 4");
extern s32 func_003E41A8(void);
extern void func_003E41C0(void);
extern void func_003E4178(void);
extern void func_003AEF00(void *, s32);
extern s32 func_003A3FB8(s32, s32);
extern s32 func_003A5748(s32, s32, s32);
extern s32 func_0038CEE0(void *);
extern f32 func_0038D540(f32, f32);
extern f32 func_0038DEE0(f32, f32);
extern f32 func_0038DF80(f32, f32);
extern f32 func_0038DF28(f32);
extern void func_003A2958(void);
extern s32 func_0039AFE8(s32);
extern void func_0039AE18(s32);
extern void func_00381BB8(s32);
extern void func_00381C80(s32);
extern s32 func_00393898(s32);
extern void func_00398070(void);
extern s32 func_00398088(void);
extern void func_00398068(void);
extern void func_00398060(void);
extern void func_00393F38(s32);

/* from rac2-decomp's InfoOf (func_0028BE00): an item's entry in the D_001DAA40 table */
static __inline__ T_00394020 *info_00394020(s32 id) {
    return &D_001DAA40[D_001425C0[id]];
}

/* Updates the quick-select ring: reads the stick and d-pad to choose a slot, preloads the chosen
   weapon and, once the button is released, equips it and closes the widget. */
void func_00394020(O_00394020 *ring) {
    s32 active;
    u8 *fade;
    u8 *fade_start;
    s32 old_selection;
    s32 nudge;
    s32 current;
    s32 id;
    s32 t;
    f32 stick_x;
    f32 stick_y;
    f32 stick_length;
    f32 stick_angle;

    if (D_0031D050[0] != 0) {
        return;
    }
    {
        s32 ok = 0;
        if (D_00143950.bB6 == 0 || func_003E41A8() != 0 || D_00143950.bB6 == 0) {
            ok = 1;
        }
        active = ok;
    }
    if (D_00143950.bB6 == 0) {
        func_00398070();
        if (func_00398088() == 0) {
            active = 0;
        }
    }
    fade_start = ring->st;
    if (active && D_001D5C78 != 0) {
        void *p = (u8 *)D_001D5C78 + 0x21548;
        func_003AEF00(p, func_003E41A8() ? D_001D5C98 : 2);
        func_003E41C0();
    }
    if (D_001D52FC->pressed & 0x10) {
        if (D_001D52FC->pressed & func_003A3FB8(8, 0)) {
            D_001D5D5C = 0xC;
        }
        func_00393F38(D_001D5D5C > 0);
        if (D_001D5D58) {
            D_001D5D58 = 0;
            func_003A5748(0x15, 0, 0);
        }
    }
    t = D_001D5D5C;
    D_001D5D5C = (--t < 0) ? 0 : t;
    ring->f7C = 0x96;
    ring->f6C = 0x18;
    if (func_0038CEE0(D_001A745E) && D_00143950.bB6 == 0) {
        D_001D52FC->f1CC = 2;
    }
    stick_x = D_001D52FC->x;
    stick_y = D_001D52FC->y;
    stick_length = sqrt_asm(stick_x * stick_x + stick_y * stick_y);
    if (stick_length != 0.0f) {
        stick_x /= stick_length;
        stick_y /= stick_length;
    }
    stick_angle = func_0038D540(stick_x, stick_y);
    if ((ring->timer >> 24) == 0) {
        if ((D_001D52FC->held & 0xF000) || stick_length < 0.5f || --ring->timer == -1) {
            ring->sel = -1;
            ring->timer = 0x10000FF;
        }
    }
    nudge = 0;
    old_selection = ring->sel;
    if ((ring->timer >> 24) == 1 && (D_001D52FC->pressed & 0x10) && active) {
        Pad_00394020 *pad = D_001D52FC;
        Row_00394020 *row;
        if (0.9f < stick_length) {
            f32 slot_count = (f32)D_001D9EE8;
            f32 shifted_angle = stick_angle + 3.1415927f + 3.1415927f + 1.5707964f + 3.1415927f / slot_count;
            f32 slot_position = shifted_angle * (slot_count / 6.2831855f);
            f32 old_slot_angle = (f32)old_selection * 6.2831855f / slot_count - 3.1415927f;
            if (old_selection == -1 || 0.58904862f < func_0038DF80(old_slot_angle, func_0038DEE0(stick_angle, 1.5707964f))) {
                s32 i = (s32)slot_position;
                s32 slot = i % D_001D9EE8;
                if ((slot ^ 1) & 1) {
                    f32 fraction = slot_position - (f32)i;
                    if (0.8f < fraction) {
                        slot++;
                    } else if (fraction < 0.2f) {
                        slot--;
                    }
                    slot = (slot + D_001D9EE8) % D_001D9EE8;
                }
                nudge = -1;
                ring->sel = slot;
                D_001D5D54 = func_0038DF28(shifted_angle - ((f32)slot * 0.7853982f + 0.3926991f));
                if (0.0f < D_001D5D54) {
                    nudge = 1;
                }
            }
        } else if (pad->f1D8 == 0) {
            if (pad->held & 0xF000) {
                s32 wanted = old_selection;
                s32 t;
                if (D_001D52FC->held & 0x1000) {
                    if (wanted == -1) t = D_001D5CF8[4]; else t = D_001D9EF0[D_001D5CAC][wanted].nb[2];
                    wanted = t;
                }
                if (D_001D52FC->held & 0x4000) {
                    if (wanted == -1) t = D_001D5CF8[5]; else t = D_001D9EF0[D_001D5CAC][wanted].nb[3];
                    wanted = t;
                }
                if (D_001D52FC->held & 0x8000) {
                    if (wanted == -1) t = D_001D5CF8[2]; else t = D_001D9EF0[D_001D5CAC][wanted].nb[0];
                    wanted = t;
                }
                if (D_001D52FC->held & 0x2000) {
                    if (wanted == -1) t = D_001D5CF8[3]; else t = D_001D9EF0[D_001D5CAC][wanted].nb[1];
                    wanted = t;
                }
                ring->sel = wanted;
            }
        }
        row = D_001D9EF0[D_001D5CAC];
        current = ring->sel;
        if (row[current].f0 == 0 && nudge != 0) {
            t = (current + nudge) % D_001D9EE8;
            if (row[t].f0 != 0) {
                ring->sel = t;
            }
        }
    }
    fade = ring->st;
    if (ring->sel != old_selection) {
        func_003A2958();
        fade[1] = 0;
        func_003A5748(3, 0, 0);
    } else if (fade[1] < 8) {
        fade[1]++;
    }
    if (ring->sel >= 0 && func_0039AFE8(info_00394020(D_001D9EF0[D_001D5CAC][ring->sel].id)->f10) == 0) {
        func_0039AE18(info_00394020(D_001D9EF0[D_001D5CAC][ring->sel].id)->f10);
    } else {
        if (!(D_001D52FC->pressed & 0x10) && D_001CCFD4[0] == 0) {
            if (fade[0] == 0 || --fade[0] == 0) {
                if (ring->sel >= 0 && D_001D9EF0[D_001D5CAC][ring->sel].id != 0) {
                    if (D_001D5D58 == 0) {
                        func_003A5748(4, 0, 0);
                    }
                    id = D_001D9EF0[D_001D5CAC][ring->sel].id;
                    D_001D5D5C = 0;
                    switch (id) {
                    case 0x24:
                        D_00143950.bA4 = 0;
                        func_00381BB8(0);
                        break;
                    case 0x25:
                        D_00143950.bA4 = 2;
                        func_00381BB8(2);
                        break;
                    case 0x26:
                        D_00143950.bA4 = 1;
                        func_00381BB8(1);
                        break;
                    default: {
                        T_00394020 *t;
                        u32 v;
                        if (D_001A4BE0.f1228 != id) {
                            if (D_001A7C10.fF0 < 0xFFFF) {
                                D_001A7C10.fF0++;
                            }
                        }
                        v = (D_001D4C38 * 5 + 2) / 6;
                        if (D_001A7C10.fF4 < v) {
                            D_001A7C10.fF4 = v;
                        }
                        D_001A7C10.fF8 = D_001A7C10.fF8 | (1 << D_001D545C) | 0x80000000;
                        D_001A4BE0.f25F8 = id;
                        func_00381C80(id);
                        t = info_00394020(id);
                        if (t->f84 != 0) {
                            if (t->f8A < D_001427F0[id]) {
                                D_001427F0[id] = t->f8A;
                            }
                        }
                        break;
                    }
                    }
                }
            }
            if (D_00143950.bB6 != 0) {
                func_003E4178();
            } else {
                func_00398068();
                func_00398060();
            }
            D_001D5D58 = 1;
        } else if (fade[0] < 8) {
            fade[0]++;
        }
    }
    if (fade_start[0] == 0) {
        D_001D9F30 = ring->sel;
        D_001D9F2C = ring->timer;
        func_00393898(ring->f64);
        ring->f6C = -6;
        D_001D9F28 = D_001D9BC8;
    }
}
/* localdecomp:end func_00394020 */
