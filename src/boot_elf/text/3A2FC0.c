#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_003A3F70(void);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003A3FB8(s32, s32);
extern s32 func_003A5748(s32, s32, s32);
extern void func_003A2FC0(void);
extern void func_003A44D0(void);
extern void func_003A4660(void);
extern s32 func_003A5380(s32);
/* --- end of declarations from other files --- */

typedef struct {
    u8 p0[0x198]; s32 f198; u8 p19C[0x54C - 0x19C]; u8 b54C; u8 p54D[3]; u8 b550; u8 p551[6]; u8 b557;
    u8 p558[0x14]; s32 f56C; s32 f570; u8 p574[0x5C0 - 0x574];
} Pad_3A2E80;
extern Pad_3A2E80 D_001CD0C0_003A2FC0[];
extern void *D_001D52FC;
extern void *D_001D5300;
extern void *D_001D5304;
extern void func_0012EA38(void);
extern s32 func_0012EC90(s32);
extern s32 func_0012EB40(s32);
extern s32 func_0012EBB8(s32);
extern s32 func_0012F0B8(s32, s32, void *);
extern void func_003A30D8_003A2FC0(Pad_3A2E80 *);
/* localdecomp:start func_003A2FC0 */
/* Sets up the pad library and both multitaps, then opens all eight controller ports and resets
   their state. Also points D_001D52FC at the first pad of port 0 and D_001D5300 and D_001D5304
   at the first pad of port 1. */
void func_003A2FC0(void) {
    s32 multitap[2];
    s32 i, port, slot;
    Pad_3A2E80 *pad;
    func_0012EA38();
    func_0012EC90(0);
    func_0012EB40(0);
    multitap[0] = func_0012EBB8(0);
    func_0012EB40(1);
    multitap[1] = func_0012EBB8(1);
    for (i = 0; i < 8; i++) {
        pad = &D_001CD0C0_003A2FC0[i];
        port = i >= 4;
        slot = i % 4;
        func_003A30D8_003A2FC0(pad);
        func_0012F0B8(port, slot, pad);
        pad->b557 = slot;
        pad->b54C = port;
        pad->f198 = 0;
        pad->b550 = multitap[port];
        pad->f56C = 0;
        pad->f570 = 0;
    }
    D_001D52FC = D_001CD0C0_003A2FC0;
    D_001D5300 = &D_001CD0C0_003A2FC0[4];
    D_001D5304 = &D_001CD0C0_003A2FC0[4];
}
/* localdecomp:end func_003A2FC0 */

/* localdecomp:start func_003A30D8 */
typedef struct {
    u8 pad0[0x100];
    f32 cur[16];
    f32 prev[16];
    u8 pad180[0x20];
    s32 x1A0;
    s32 x1A4;
    s32 x1A8;
    s32 x1AC;
    s32 x1B0;
    s32 x1B4;
    s32 x1B8;
    s32 x1BC;
    s32 x1C0;
    s32 x1C4;
    s32 x1C8;
    s32 x1CC;
    s32 x1D0;
    s32 x1D4;
    s32 x1D8;
    u8 pad1DC[0x34C - 0x1DC];
    s32 idx;
    s32 count;
    s32 btn[7];
    s32 btn2[7];
    f32 an[7][16];
} Pad_3A2F98;

/* Clears a pad's buffered samples, button states and stick values. */
void func_003A30D8(Pad_3A2F98 *pad) {
    s32 sample, axis, entry, n;

    for (sample = 0; sample < pad->count; sample++) {
        entry = (pad->idx - sample + 7) % 7;
        pad->btn[entry] = 0;
        pad->btn2[entry] = 0;
        for (axis = 15; axis >= 0; axis--) pad->an[entry][axis] = 0.0f;
    }
    pad->x1B0 = 0;
    pad->x1A0 = 0;
    pad->x1A4 = 0;
    pad->x1A8 = 0;
    pad->x1D0 = 1;
    pad->x1D4 = 1;
    pad->x1B4 = 0;
    pad->x1B8 = 0;
    pad->x1C0 = 0;
    pad->x1C4 = 0;
    pad->x1C8 = 0;
    pad->x1D8 = 0;
    for (n = 0; n < 16; n++) {
        pad->cur[n] = 0.0f;
        pad->prev[n] = 0.0f;
    }
}
/* localdecomp:end func_003A30D8 */

typedef struct {
    u8 pad0[0x100];
    f32 cur[16];
    f32 prev[16];
    u8 pad180[0xE];
    s16 head;
    s32 cnt;
    u8 pad194[0xC];
    s32 x1A0;
    s32 x1A4;
    s32 x1A8;
    s32 x1AC;
    s32 x1B0;
    s32 x1B4;
    s32 x1B8;
    s32 x1BC;
    s32 x1C0;
    s32 x1C4;
    s32 x1C8;
    s32 x1CC;
    s32 x1D0;
    s32 x1D4;
    s32 x1D8;
    u8 pad1DC[4];
    s32 hist[30];
    f32 ang[30];
    f32 mag[30];
    s32 x348;
    s32 idx;
    s32 count;
    s32 btn[7];
    s32 btn2[7];
    f32 an[7][16];
    u8 pad54C;
    u8 x54D;
    u8 x54E;
    u8 x54F;
    u8 pad550[0x18];
    s32 delay;
} Pad_3A3088;
extern s32 D_001D5B94;
extern u8 D_001D5477[];
extern f32 func_0038D2B8(f32 *);
extern f32 func_0038D540(f32, f32);
extern f32 func_0038DF80(f32, f32);
/* localdecomp:start func_003A31C8 */
/* from rac3-uya-decomp's func_003A3088 */
extern u8 D_001D5470[8];
/* Turns a raw controller report into the pad's input state: stick dead zone and pressures,
   optional left/right mirroring, an input delay, pressed and released buttons, a flick of the
   left stick (press bit 0x10000), a 30-frame history and button auto-repeat. */
void func_003A31C8(Pad_3A3088 *pad, u8 *report, s32 report_size) {
    f32 stick[2];
    s32 i, n, j, v, held;
    f32 tilt, angle;
    u8 countdown, repeat_frames;
    s32 back;
    s32 held_now;

    pad->btn[pad->idx] = ((report[2] << 8) | report[3]) ^ 0xFFFF;
    pad->btn2[pad->idx] = pad->btn[pad->idx];
    for (i = 0; i < 16; i++) {
        pad->an[pad->idx][i] = 0.0f;
    }
    if (report_size >= 8) {
        for (i = 0; i < 4; i++) {
            v = report[i + 4] - 0x7F;
            if (v < 0) {
                v = -v;
            }
            if (v >= 0x30) {
                pad->an[pad->idx][i] = (f32)(v - 0x30) / 76.0f;
                if (pad->an[pad->idx][i] > 1.0f) {
                    pad->an[pad->idx][i] = 1.0f;
                }
                if (report[i + 4] < 0x7F) {
                    pad->an[pad->idx][i] = -pad->an[pad->idx][i];
                }
            }
        }
    }
    if (report_size >= 0x14) {
        for (i = 4; i < 16; i++) {
            pad->an[pad->idx][i] = report[i + 4] * 0.003921569f;
        }
    }
    if (D_001D5470[7]) {
        pad->an[pad->idx][2] = -pad->an[pad->idx][2];
        pad->an[pad->idx][0] = -pad->an[pad->idx][0];
        if (pad->btn[pad->idx] & 0x8000) {
            pad->btn[pad->idx] &= ~0x8000;
            pad->btn[pad->idx] |= 0x2000;
        } else if (pad->btn[pad->idx] & 0x2000) {
            pad->btn[pad->idx] &= ~0x2000;
            pad->btn[pad->idx] |= 0x8000;
        }
        pad->btn2[pad->idx] = pad->btn[pad->idx];
    }
    if (D_001D5B94 == 7) {
        if (pad->an[pad->idx][2] < 0.0f) {
            pad->btn[pad->idx] |= 0x8000;
        }
        if (pad->an[pad->idx][2] > 0.0f) {
            pad->btn[pad->idx] |= 0x2000;
        }
        if (pad->an[pad->idx][3] < 0.0f) {
            pad->btn[pad->idx] |= 0x1000;
        }
        if (pad->an[pad->idx][3] > 0.0f) {
            pad->btn[pad->idx] |= 0x4000;
        }
    }
    if (pad->count >= pad->delay) {
        j = (pad->idx - pad->delay + 7) % 7;
        pad->x1A0 = pad->btn[j];
        pad->x1B0 = pad->btn2[j];
        for (i = 0; i < 16; i++) {
            pad->cur[i] = pad->an[(pad->idx - pad->delay + 7) % 7][i];
        }
    } else {
        pad->x1A0 = pad->x1AC;
        pad->x1B0 = pad->x1BC;
    }
    pad->idx = (pad->idx + 1) % 7;
    if (++pad->count > pad->delay) {
        pad->count = pad->delay;
    }
    for (i = 0; i < 16; i++) {
        pad->prev[i] = pad->cur[i];
    }
    if (pad->cur[2] != 0.0f || pad->cur[3] != 0.0f) {
        pad->x1D8 = 1;
    } else {
        pad->x1D8 = 0;
    }
    if (pad->cur[2] < 0.0f) {
        pad->x1A0 |= 0x8000;
    }
    if (pad->cur[2] > 0.0f) {
        pad->x1A0 |= 0x2000;
    }
    if (pad->cur[3] < 0.0f) {
        pad->x1A0 |= 0x1000;
    }
    if (pad->cur[3] > 0.0f) {
        pad->x1A0 |= 0x4000;
    }
    held = pad->x1A0;
    pad->x1A4 = ~pad->x1AC & held;
    pad->x1D4 = (held & 0xF000) == 0;
    pad->x1D0 = held == 0;
    pad->x1A8 = ~held & pad->x1AC;
    pad->x1B4 = ~pad->x1AC & pad->x1B0;
    pad->x1B8 = ~held & pad->x1BC;
    pad->x1C4 = ~pad->x1AC & held;
    pad->x1C8 = ~held & pad->x1AC;
    pad->x1C0 = held;
    pad->x348 = held;
    if (D_001D5470[7]) {
        pad->prev[2] = -pad->prev[2];
        pad->prev[0] = -pad->prev[0];
        if (pad->x1C0 & 0x8000) { pad->x1C0 = (pad->x1C0 & ~0x8000) | 0x2000; }
        else if (pad->x1C0 & 0x2000) { pad->x1C0 = (pad->x1C0 & ~0x2000) | 0x8000; }
        if (pad->x1C4 & 0x8000) { pad->x1C4 = (pad->x1C4 & ~0x8000) | 0x2000; }
        else if (pad->x1C4 & 0x2000) { pad->x1C4 = (pad->x1C4 & ~0x2000) | 0x8000; }
        if (pad->x1C8 & 0x8000) { pad->x1C8 = (pad->x1C8 & ~0x8000) | 0x2000; }
        else if (pad->x1C8 & 0x2000) { pad->x1C8 = (pad->x1C8 & ~0x2000) | 0x8000; }
    }
    if (pad->x1CC == 1) {
        pad->x1A0 &= ~0x5030;
        pad->x1A4 &= ~0x5030;
        pad->x1A8 &= ~0x5030;
        pad->cur[0] = 0.0f;
        pad->cur[1] = 0.0f;
        pad->x1CC = 0;
    }
    if (pad->x1CC == 2) {
        pad->x1A0 &= 0x900;
        pad->x1A4 &= 0x900;
        pad->x1A8 &= 0x900;
        pad->x1B0 &= 0x900;
        pad->x1D4 = 1;
        pad->cur[2] = 0.0f;
        pad->cur[3] = 0.0f;
        pad->x1CC = 0;
    }
    stick[0] = pad->cur[2];
    stick[1] = pad->cur[3];
    tilt = func_0038D2B8(stick);
    angle = func_0038D540(stick[0], stick[1]);
    pad->mag[pad->head] = tilt;
    pad->ang[pad->head] = angle;
    if (tilt > 0.9f) {
        for (back = 1; back < 3; back++) {
            j = (pad->head - back + 30) % 30;
            if (pad->mag[j] > 0.9f) {
                break;
            }
            if (pad->mag[j] < 0.25f) {
                pad->x1A4 |= 0x10000;
                break;
            }
        }
        if (!(pad->x1A4 & 0x10000)) {
            for (n = 1; n < 4; n++) {
                if (func_0038DF80(pad->ang[(pad->head - n + 30) % 30], angle) > 0.959931076f) {
                    pad->x1A4 |= 0x10000;
                    break;
                }
            }
        }
    }
    if (D_001D5B94 != -1) {
        pad->hist[pad->head] = pad->x1A4;
        pad->head = (pad->head + 1) % 30;
        if (++pad->cnt > 30) {
            pad->cnt = 30;
        }
    }
    repeat_frames = pad->x54E;
    if (repeat_frames) {
        held_now = pad->x1A0;
        if (held_now != 0 && held_now == pad->x1AC) {
            countdown = --pad->x54F;
            if (countdown == 0 || countdown == 0xFF) {
                pad->x54F = repeat_frames;
                pad->x1A4 = held_now;
            }
        } else {
            pad->x54F = pad->x54D;
        }
    }
}
/* localdecomp:end func_003A31C8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A3B38);

typedef struct P_3A3A00 {
    u8 pad[0x188]; u8 f188; u8 f189; u8 pad18A[0x198 - 0x18A];
    s32 f198; s32 f19C; s32 f1A0; u8 pad1A4[8]; s32 f1AC; s32 f1B0; u8 pad1B4[8]; s32 f1BC;
    u8 pad1C0[0x1DC - 0x1C0]; s32 f1DC; u8 pad1E0[0x348 - 0x1E0]; s32 f348;
    u8 pad34C[0x54C - 0x34C]; u8 f54C; u8 pad54D[3]; u8 f550; u8 f551[6]; u8 f557; u8 f558; u8 pad559[3];
    s32 f55C; s32 f560; s32 f564; u8 pad568[4];
    void (*f56C)(struct P_3A3A00 *, u8 *, s32, s32); s32 f570; u8 f574; u8 f575;
} P_3A3A00;
extern P_3A3A00 *D_001D52FC_003A3B40;
extern u8 D_001D4CF4;
extern u8 D_001D6DF0[8];
extern void func_003A31C8(Pad_3A3088 *, u8 *, s32);
extern s32 func_12F470(s32, s32);
extern s32 func_12F728(s32, s32, s32, s32);
extern s32 func_12F860(s32, s32, s32, s32);
extern s32 func_12F5A8(s32, s32);
extern s32 func_12F608(s32, s32, s32, s32);
extern s32 func_12F9E0(s32, s32, u8 *);
extern s32 func_12FC18(s32, s32);
extern s32 func_12FC78(s32, s32);
extern s32 func_12EBB8(s32);
extern s32 func_12F3F8(s32, s32, u8 *);
extern s32 func_12F918(s32, s32, u8 *);
/* localdecomp:start func_003A3B40 */
__asm__(".extern D_001D6DF0, 8");
/* Per-frame service of one controller. It steps the pad's set-up state machine (switching
   analog, actuator and pressure modes on as supported) and, once set up, reads the report,
   updates the input state and sends the vibration values. */
void func_003A3B40(P_3A3A00 *pad) {
    s32 port, slot, old_held, result;
    pad->f1A0 = 0;
    old_held = pad->f1B0;
    port = pad->f54C;
    slot = pad->f557;
    pad->f1B0 = 0;
    pad->f1AC = pad->f348;
    pad->f1BC = old_held;
    result = func_12F470(port, slot);
    pad->f19C = result;
    if (result == 0) pad->f198 = 0;
    if (pad == D_001D52FC_003A3B40) D_001D4CF4 = 0;
    switch (pad->f198) {
    case 0:
        if (pad == D_001D52FC_003A3B40) D_001D4CF4 = 1;
        if (pad->f19C != 6 && pad->f19C != 2) {
            if (pad->f56C) pad->f56C(pad, D_001D6DF0, 0x20, pad->f570);
            func_003A31C8((Pad_3A3088 *)pad, D_001D6DF0, 0x20);
            pad->f558 = 0;
            break;
        }
        result = func_12F728(port, slot, 1, 0);
        pad->f560 = result;
        if (result == 0) break;
        result = func_12F728(port, slot, 2, 0);
        pad->f564 = result;
        if (result > 0) pad->f560 = result;
        pad->f55C = 0;
        switch (pad->f560) {
        case 4: pad->f198 = 0x28; break;
        case 7: pad->f198 = 0x46; break;
        default: pad->f198 = 0x63; break;
        }
        break;
    case 40:
        if (func_12F728(port, slot, 2, 0) == 0) {
            pad->f198 = 0x63;
            break;
        }
        pad->f198++;
    case 41:
        if (func_12F860(port, slot, 1, 3) != 1) break;
        pad->f198++;
        break;
    case 42:
        if (func_12F5A8(port, slot) == 1) pad->f198--;
        if (func_12F5A8(port, slot) == 0) pad->f198 = 0;
        break;
    case 70: {
        s32 i;
        if (func_12F608(port, slot, -1, 0) == 0) pad->f198 = 0x63;
        pad->f551[1] = 1;
        pad->f551[0] = 0;
        for (i = 2; i < 6; i++) pad->f551[i] = 0xFF;
        if (func_12F9E0(port, slot, pad->f551) == 0) break;
        pad->f198++;
        break;
    }
    case 72:
        if (func_12FC18(port, slot) == 0) {
            pad->f55C = 0;
            pad->f198 = 0x63;
        } else {
            pad->f198 = 0x4C;
        }
        break;
    case 76:
        if (func_12FC78(port, slot) != 0) {
            pad->f198++;
            break;
        }
        pad->f198 = 0x48;
        break;
    case 71:
    case 77:
        if (func_12F5A8(port, slot) == 1) pad->f198--;
        if (func_12F5A8(port, slot) != 0) break;
        pad->f198++;
        break;
    case 78:
        pad->f198 = 0x63;
        break;
    default:
        if (pad->f558 == 0) pad->f550 = func_12EBB8(pad->f54C);
        pad->f558 = 1;
        if (pad->f19C == 6 || pad->f19C == 2) {
            u8 *report = &pad->f574;
            s32 mode_id;
            if (func_12F3F8(port, slot, report) == 0) break;
            if (pad->f574 == 0) {
                s32 report_size = (pad->f575 & 0xF) * 2 + 2;
                if (report_size >= 21) report_size = 20;
                if (pad->f56C) pad->f56C(pad, report, report_size, pad->f570);
                func_003A31C8((Pad_3A3088 *)pad, report, report_size);
                pad->f1DC = pad->f575;
            }
            mode_id = pad->f1DC;
            if (mode_id > 0 && pad->f55C != 0 && mode_id != pad->f55C) {
                pad->f55C = 0;
                pad->f198 = 0;
            } else if (mode_id > 0) {
                pad->f55C = mode_id;
            }
            func_12F918(port, slot, &pad->f188);
            pad->f188 = 0;
            pad->f189 = 0;
        }
        break;
    }
}
/* localdecomp:end func_003A3B40 */

/* localdecomp:start func_003A3F70 */
typedef struct { u8 pad[0x5C0]; } S_39E8E0;
extern S_39E8E0 D_001CD0C0[];
/* Services all eight controller records. */
void func_003A3F70(void) {
    s32 i;
    for (i = 0; i < 8; i++) func_003A3B40((P_3A3A00 *)&D_001CD0C0[i]);
}
/* localdecomp:end func_003A3F70 */

/* localdecomp:start func_003A3FB8 */
typedef struct { u8 pad[0xA4]; u8 arr[1]; } S_143950;
extern S_143950 D_143950;
extern u8 D_001A71C4[];
/* Maps a default button mask to the configured one: when the setting for index i is on and the
   byte at D_001A71C4 is 0, 0x40 also accepts L1, L1 becomes L2 and R1 becomes R2. */
s32 func_003A3FB8(s32 button, s32 i) {
    if (D_143950.arr[i] != 0 && D_001A71C4[0] == 0) {
        switch (button) {
        case 0x40: return 0x44;
        case 4: return 1;
        case 8: return 2;
        }
    }
    return button;
}
/* localdecomp:end func_003A3FB8 */

/* localdecomp:start func_003A4030 */
/* LOG func_003A4030: from the frontbin twin func_003A3C30 (src/frontbin/3A3B70.c), names moved
 * through config/frontend_pairs.tsv; its vector type and D_00227660 under this function's names,
 * since the declarations after the marker in 3A2FC0.c give them other types. */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003A4030;
extern s32 D_00222400[];
extern V4_003A4030 D_00227660_003A4030[];
extern s32 D_001A30F4[];
extern void func_00382960(s32, f32, f32);
extern s32 func_003D4068();
extern void func_0038D200(f32 *, void *, f32);

/* Picks a random point 0.5 to 6 units from origin (the camera position when origin is 0) and
   writes it to point. If collision lies between the two, the point is pulled back to three
   quarters of the way to the hit. Same code as the front end's func_003A3C30. */
void func_003A4030(void *point, void *origin) {
    if (origin == 0) {
        origin = D_00222400;
    }
    func_00382960((s32)point, 0.5f, 6.0f);
    vec_add_ab(point, point, origin);
    if (func_003D4068(origin, point, 0x82, D_001A30F4[0], 0) != 0) {
        vec_sub_ba(point, &D_00227660_003A4030, origin);
        func_0038D200((f32 *)point, point, 0.75f);
        vec_add_ba(point, point, origin);
    }
}
/* localdecomp:end func_003A4030 */

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_39E9A0;
extern V4_39E9A0 D_00222400_003A3EF0[];
extern V4_39E9A0 D_00227660[];
extern s32 D_001A30F4[];
extern void func_00382960(s32, f32, f32);
extern s32 func_003D4068();
extern void func_0038D200_003A3EF0(void *, void *, f32);

LINKER_REMNANT("asm/boot_elf/remnants", func_003A40E8);

/* localdecomp:start func_003A40F0 */
typedef struct { u8 pad[8]; s32 f8; s32 fC; u8 pad2[9]; u8 f19; } S_39EA60;
/* Returns a sound's volume for a listener at distance: the entry's near volume (+0xC) up to
   near, its far volume (+8) from far, and in between a blend that is squared if bit 0 of the
   entry's flags or the second argument is set, else linear. */
s32 func_003A40F0(f32 *entry_data, void *squared, f32 distance, f32 near, f32 far) {
    S_39EA60 *entry = (S_39EA60 *)entry_data;
    s32 far_volume = entry->f8;
    f32 remaining;
    if ((entry->f19 & 1) || squared != 0) {
        if (distance <= near) return entry->fC;
        if (far <= distance) return far_volume;
        remaining = far - distance;
        return far_volume + (s32)((remaining * remaining * (f32)(entry->fC - far_volume)) / ((far - near) * (far - near)));
    }
    if (distance <= near) return entry->fC;
    if (!(far <= distance)) return far_volume + (s32)(((far - distance) * (f32)(entry->fC - far_volume)) / (far - near));
    return far_volume;
}
/* localdecomp:end func_003A40F0 */

/* localdecomp:start func_003A41C8 */
extern s32 D_00222400[];
extern f32 func_0038D2E0(void *, void *);
extern s32 func_003A40F0(f32 *, void *, f32, f32, f32);
typedef struct { s32 pad; f32 *q; } S_39EB38;
/* Works out the volume of a sound at position, heard from listener (the camera when 0), using
   the near and far distances at the start of the slot's entry. The result is left in the return
   register. */
void func_003A41C8(S_39EB38 *sound_slot, void *position, void *listener, void *squared) {
    f32 distance;
    if (listener == 0) listener = D_00222400;
    distance = func_0038D2E0(position, listener);
    func_003A40F0(sound_slot->q, squared, distance, sound_slot->q[0], sound_slot->q[1]);
}
/* localdecomp:end func_003A41C8 */

extern f32 func_0038D2B8(f32 *);
extern f32 func_0038D540(f32, f32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A40E8;
typedef struct { u8 pad[0x50]; f32 f50; } O_3A40E8;
extern u8 D_222800[];
extern void func_0038D990(void *, void *);
extern void func_0038D408_003A4228(V4_3A40E8 *, V4_3A40E8 *, V4_3A40E8 *);
extern f32 func_0038DE98_003A4228(f32, f32);
extern f32 func_0038DEE0(f32, f32);
/* localdecomp:start func_003A4228 */
typedef int u128_t __attribute__((mode(TI)));
/* Returns a sound's pan in degrees from its position relative to the camera (0 ahead). For
   sounds within 2 units the angle moves at most 0.2 radians per call from the slot's last value. */
s32 func_003A4228(O_3A40E8 *sound_slot, u128_t *position) {
    V4_3A40E8 view[4];
    V4_3A40E8 v[1];
    V4_3A40E8 w[1];
    V4_3A40E8 local[1];
    f32 angle, turn;
    func_0038D990(view, D_222800);
    *(u128_t *)v = *(u128_t *)(D_222800 - 0x380);
    {
        u128_t x;
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(v[0]));
        __asm__("vsub.xyz %0, $vf0, %1" : "=j"(x) : "j"(x));
        __asm__("sqc2 %1, %0" : "=m"(v[0]) : "j"(x));
    }
    v[0].w = 1.0f;
    func_0038D408_003A4228(&view[3], v, view);
    *(u128_t *)local = *position;
    local[0].w = 1.0f;
    func_0038D408_003A4228(local, local, view);
    angle = -func_0038D540(local[0].x, local[0].y);
    if (angle < 0.0f) angle += 6.2831855f;
    if (func_0038D2B8((f32 *)w) < 2.0f) {
        if (sound_slot->f50 >= 0.0f) {
            turn = func_0038DEE0(angle, sound_slot->f50);
            if (turn > 0.2f) angle = func_0038DE98_003A4228(sound_slot->f50, 0.2f);
            else if (turn < -0.2f) angle = func_0038DEE0(sound_slot->f50, 0.2f);
        }
        sound_slot->f50 = angle;
    } else {
        sound_slot->f50 = -1.0f;
    }
    return angle * 180.0f * 0.31830987f;
}
/* localdecomp:end func_003A4228 */

/* localdecomp:start func_003A43E0 */
typedef struct { u8 p[0xC]; s32 fC; s32 f10; } T_3A42A0;
extern T_3A42A0 D_00143950_b;
extern s32 D_1A30D0[];
extern void func_0038D108(void *, void *, s32);
/* Recomputes the sound group volumes from the two volume options at D_00143950+0xC and +0x10,
   keeping the previous values, and sets a dirty bit for each group that changed. */
void func_003A43E0(void) {
    s32 *previous = D_1A30D0;
    s32 *volumes = previous - 8;
    s32 *old_value, *new_value, *state;
    s32 i, effects_setting, scaled, changed;
    func_0038D108(previous, volumes, 0x20);
    effects_setting = D_00143950_b.f10;
    volumes[1] = D_00143950_b.fC;
    volumes[2] = effects_setting;
    volumes[5] = effects_setting * 25 / 32;
    previous[-8] = effects_setting * 7 / 10;
    scaled = effects_setting * 6 / 10;
    volumes[3] = scaled;
    volumes[4] = scaled;
    old_value = previous;
    new_value = volumes;
    state = new_value;
    for (i = 0; i < 6; i++) {
        changed = (*old_value != *new_value);
        state[0x6C8] |= changed << i;
        old_value++;
        new_value++;
    }
}
/* localdecomp:end func_003A43E0 */

/* localdecomp:start func_003A44D0 */
typedef struct { s32 a, b, c, d, e; } V_3A4390;
typedef struct { u8 p0[8]; s32 f8; } S_143950_3A4390;
extern S_143950_3A4390 D_00143950_003A44D0;
extern u8 D_1A3100[];
extern u8 D_1A30B0[];
extern void func_0013B3F8(s32);
extern void func_0013BFE0(s32);
extern s32 func_0013C068(s32);
extern s32 func_0013C028(s32, s32, s32);
extern void func_0013BF30(s32, s32); /* returns s32; retail calls it as void (func_003A4688) */
extern void func_0013BF68(s32, V_3A4390 *);
extern void func_003A43E0(void);
extern void func_003A5A20(void);
typedef int Q_3A4390 __attribute__((mode(TI)));
/* Initialises the sound system: clears the listener history and all 52 sound slots, starts the
   sound library, sets voice allocation and group volumes, and resets the table at D_0022D430. */
void func_003A44D0(void) {
    s32 i;
    u8 *sound, *slot;
    s32 *volumes;
    V_3A4390 reverb;
    for (i = 0; i < 4; i++) {
        qzero(D_1A3100 + i * 0x10);
    }
    sound = D_1A30B0;
    *(s32 *)(sound + 0x48) = 0;
    *(s32 *)(sound + 0x4C) = 0;
    slot = sound;
    for (i = 0x33; i >= 0; i--) {
        *(s32 *)(slot + 0xC0) = 0;
        *(u8 *)(slot + 0xD0) = 0;
        slot += 0x80;
    }
    func_0013B3F8(2);
    func_0013BFE0(D_00143950_003A44D0.f8 == 0);
    func_0013C068(1);
    func_0013C028(1, 0x18, 0x2F);
    func_0013C028(2, 0x18, 0x2F);
    func_0013C028(4, 0x18, 0x2F);
    func_0013C028(5, 0x18, 0x2F);
    func_0013C028(6, 0x18, 0x2F);
    func_003A43E0();
    volumes = (s32 *)D_1A30B0;
    func_0013BF30(0, volumes[0]);
    func_0013BF30(1, volumes[1]);
    func_0013BF30(2, volumes[2]);
    func_0013BF30(3, volumes[3]);
    func_0013BF30(4, volumes[4]);
    func_0013BF30(5, volumes[5]);
    func_0013BF30(6, volumes[2]);
    reverb.a = 6;
    reverb.b = 0x3B;
    reverb.c = 0x6666;
    reverb.d = 0x8000;
    reverb.e = 0x8000;
    func_0013BF68(0, &reverb);
    func_003A5A20();
}
/* localdecomp:end func_003A44D0 */

/* localdecomp:start func_003A4660 */
extern s32 D_001685EC[];
extern void func_0013CFC0(s32, s32);
/* Calls func_0013CFC0 with 2 and the value at D_001685EC. */
void func_003A4660(void) {
    func_0013CFC0(2, D_001685EC[0]);
}
/* localdecomp:end func_003A4660 */

/* localdecomp:start func_003A4688 */
/* The sound manager's per-frame voice update; the same routine as level 39's func_L39_005F1718
 * (src/levels/shared/L39_005F1718.c) without its occlusion pass; boot_elf's copy of the frontbin's
 * func_003A4288 (same C, callees renamed). func_0013BF30 is declared void here (it returns s32):
 * retail compiled its calls as void calls (v0 free for the vol[0] >>= 1 load),
 * as src/levels/shared/L01_004A9E58.c declares it. */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A;
typedef struct { u8 pad0[0x18]; u8 b18; u8 b19; s16 s1A; s32 s1C; } Info_3A;
typedef struct { u8 pad0[0x10]; V4_3A pos; u8 b20; u8 pad21[0xC0 - 0x21]; u8 mtx[0x40]; } Moby_3A;
typedef struct {
    u32 handle;                 /* 0x00 */
    Info_3A *info;        /* 0x04 */
    s32 pad08;                  /* 0x08 */
    s16 vol;                    /* 0x0C */
    u16 cnt;                    /* 0x0E */
    u8 state;                   /* 0x10 */
    u8 pad11[2];
    u8 b13;                     /* 0x13 */
    s32 s14;                    /* 0x14 */
    s32 s18;                    /* 0x18 */
    Moby_3A *moby;        /* 0x1C */
    V4_3A pos;            /* 0x20 */
    V4_3A offs;           /* 0x30 */
    s32 s40;                    /* 0x40 */
    u8 pad44[8];
    s32 s4C;                    /* 0x4C */
    u8 pad50[4];
    u8 b54[4];                  /* 0x54 */
    s32 flags;                  /* 0x58 */
    u8 b5C[36];                 /* 0x5C */
} Slot_3A;
typedef struct {
    s32 vol[8];                 /* 0x00 */
    s32 prev[8];                /* 0x20 */
    u8 b40, b41, b42, b43;      /* 0x40 */
    s32 s44;                    /* 0x44 */
    s32 ring_i;                 /* 0x48 */
    s32 pad4C;
    V4_3A ring[4];        /* 0x50 */
    s32 tbl90[6];               /* 0x90 */
    s32 sA8;                    /* 0xA8 */
    s16 sAC;                    /* 0xAC */
    s16 sAE;                    /* 0xAE */
    s32 padB0;
    s32 sB4;                    /* 0xB4 */
    u8 padB8[8];
    Slot_3A slots[52];    /* 0xC0 */
    V4_3A vecs[6];        /* 0x1AC0 */
    s32 f1B20;                  /* 0x1B20 */
} G_3A;

extern s32 D_2228D0[];
extern f32 D_1A4F30[];
extern u8 D_001D5BDC;
extern s32 D_001D5B70;
extern s32 D_001D5B94;
extern s16 D_16C5A0 __attribute__((section(".data")));
extern V4_3A D_1A4D30;
extern V4_3A D_00222400_003A4688;
extern void func_0013B620(void);
extern void func_003A43E0(void);
extern void func_003A4030(void *, void *);
extern void func_0013CF80(s32, s32, s32, s32, s32);
extern void func_0013CFF8(s32, s32, s32, s32);
extern void func_0013BF30(s32, s32);
extern void func_0013C118(s32);
extern void func_0013C200(s32, void *, void *);
extern void func_0013C2C0(s32, s32, s32, s32, s32, s32, void *, void *);
extern void func_0013C0B8(s32, s32, s32, s32, s32, s32, void *, void *);
extern s32 func_0013D1E8(s32);
extern void func_0013CA28(void);
extern void func_0013CA20(void);
extern void func_003A2330(void);
extern void func_003A5950();
extern void func_003A5908();
extern s32 func_0038CEB0(void *);
extern void func_0038CF58(void *, s32, s32);
extern void func_0038D3E0(void *, void *, void *);
extern void func_0038D348(void *, void *, f32);
extern f32 func_0038D248(void *, void *);
extern f32 func_0038D288(void *);
extern void func_0038D200(f32 *, void *, f32);
extern s32 func_003A41C8_003A4688(void *, void *, void *, void *);
extern u8 D_1A30B0[];
static __inline__ void copy_3A(V4_3A *d, V4_3A *s) {
    *d = *s;
}

s32 func_003A4688(void) {
    V4_3A listener_point;
    V4_3A listener_velocity;
    V4_3A delta;
    s32 actions[52];
    s32 volumes[52];
    f32 radial_speeds[52];
    V4_3A to_listener;
    s32 i;
    s32 underwater;
    f32 water_height;
    Slot_3A *slots = ((G_3A *)D_1A30B0)->slots;

    underwater = D_2228D0[0];
    water_height = 0.0f;
    if (underwater != 0) {
        water_height = D_1A4F30[0];
    }
    func_0013B620();
    func_003A43E0();
    {
        u8 fl = ((G_3A *)D_1A30B0)->b43;
        if (fl & 8) {
            func_0013CF80(2, 0, 0, 0, 0);
        } else if (fl & 0x13) {
            func_0013CF80(2, ((G_3A *)D_1A30B0)->b40, ((G_3A *)D_1A30B0)->sB4,
                          ((G_3A *)D_1A30B0)->b41, ((G_3A *)D_1A30B0)->b42);
        } else if (fl & 4) {
            func_0013CFF8(2, ((G_3A *)D_1A30B0)->sB4, 0xC, 3);
        }
    }
    ((G_3A *)D_1A30B0)->b43 = 0;
    if ((D_001D5B94 == 0 || D_001D5B94 == 2) && D_001D5BDC == 0) {
        func_003A4030(&listener_point, 0);
    }
    {
        s32 j, k, n, h;
        f32 last_step;
        n = 0;
        qzero(&listener_velocity);
        h = ((G_3A *)D_1A30B0)->ring_i + 1;
        h %= 4;
        ((G_3A *)D_1A30B0)->ring_i = h;
        copy_3A(&((G_3A *)D_1A30B0)->ring[h], &D_00222400_003A4688);
        last_step = func_0038D288(&D_1A4D30);
        j = ((G_3A *)D_1A30B0)->ring_i;
        k = (j + 3) % 4;
        if (k != j) {
            do {
                vec_sub_ab(&delta, &((G_3A *)D_1A30B0)->ring[j], &((G_3A *)D_1A30B0)->ring[k]);
                if (!(func_0038D288(&delta) < last_step + 1.2f)) {
                    break;
                }
                j = k;
                vec_add_ab(&listener_velocity, &listener_velocity, &delta);
                k = (j + 3) % 4;
                n++;
            } while (k != ((G_3A *)D_1A30B0)->ring_i);
        }
        if (n >= 2) {
            func_0038D200((f32 *)&listener_velocity, &listener_velocity, 1.0f / n);
        }
    }
    if (D_001D5B70 != 0 || ((G_3A *)D_1A30B0)->sAC > 0) {
        f32 div = 1.0f;
        f32 v = ((G_3A *)D_1A30B0)->vol[0];
        s32 r;
        if (D_001D5B70 == 0) {
            if (((G_3A *)D_1A30B0)->sAC == 2) {
                ((G_3A *)D_1A30B0)->sAC = 3;
                ((G_3A *)D_1A30B0)->sAE = 25;
            }
        } else if (((G_3A *)D_1A30B0)->sAC == 0) {
            if (D_001D5B70 == 2) {
                ((G_3A *)D_1A30B0)->sAC = 2;
            } else {
                ((G_3A *)D_1A30B0)->sAC = 1;
                ((G_3A *)D_1A30B0)->sAE = 25;
            }
        }
        ((G_3A *)D_1A30B0)->sAE--;
        switch (((G_3A *)D_1A30B0)->sAC) {
        case 3:
            div = ((G_3A *)D_1A30B0)->sAE / 25.0f * 3.0f + 1.0f;
            if (((G_3A *)D_1A30B0)->sAE <= 0) {
                ((G_3A *)D_1A30B0)->sAC = 0;
            }
            break;
        case 1:
            div = (1.0f - ((G_3A *)D_1A30B0)->sAE / 25.0f) * 3.0f + 1.0f;
            if (((G_3A *)D_1A30B0)->sAE <= 0) {
                ((G_3A *)D_1A30B0)->sAC = 2;
            }
            break;
        case 2:
            div = 4.0f;
            break;
        }
        v /= div;
        r = v;
        func_0013BF30(0, r);
        func_0013BF30(3, r);
    } else if (D_001D5B94 == 2 || (D_001D5B94 == 6 && (D_16C5A0 == 3 || D_16C5A0 == 0))) {
        ((G_3A *)D_1A30B0)->vol[1] = 0;
        func_0013BF30(1, 0);
        ((G_3A *)D_1A30B0)->vol[0] >>= 1;
        func_0013BF30(0, ((G_3A *)D_1A30B0)->vol[0]);
        ((G_3A *)D_1A30B0)->vol[3] >>= 1;
        func_0013BF30(3, ((G_3A *)D_1A30B0)->vol[3]);
    } else {
        if (((G_3A *)D_1A30B0)->f1B20 & 2) {
            s32 v = ((G_3A *)D_1A30B0)->vol[1];
            if (underwater != 0) {
                v = v * 3 / 5;
            }
            ((G_3A *)D_1A30B0)->vol[1] = v;
            func_0013BF30(1, v);
        }
        if (((G_3A *)D_1A30B0)->f1B20 & 1) {
            func_0013BF30(0, ((G_3A *)D_1A30B0)->vol[0]);
        }
        if (((G_3A *)D_1A30B0)->f1B20 & 8) {
            func_0013BF30(3, ((G_3A *)D_1A30B0)->vol[3]);
        }
    }
    if (((G_3A *)D_1A30B0)->f1B20 & 0x10) {
        func_0013BF30(4, ((G_3A *)D_1A30B0)->vol[4]);
    }
    if (((G_3A *)D_1A30B0)->f1B20 & 4) {
        func_0013BF30(2, ((G_3A *)D_1A30B0)->vol[2]);
        func_0013BF30(6, ((G_3A *)D_1A30B0)->vol[2]);
    }
    if (((G_3A *)D_1A30B0)->f1B20 & 0x20) {
        func_0013BF30(5, ((G_3A *)D_1A30B0)->vol[5]);
    }

    func_0038CF58(actions, 0, 0xD0);
    func_0038CF58(volumes, 0, 0xD0);
    func_0038CF58(radial_speeds, 0, 0xD0);

    for (i = 0; i < 52; i++) {
        Moby_3A *m;
        s32 dead;
        if (slots[i].state != 7 && (slots[i].handle == 0 || slots[i].handle == 0xFFFFFFFF)) {
            continue;
        }
        m = slots[i].moby;
        dead = 0;
        if (m != 0 && (m->b20 == 0xFE || slots[i].moby->b20 == 0xFD)) {
            dead = 1;
        }
        if (dead) {
            slots[i].moby = 0;
        }
        if (func_0038CEB0(slots[i].b54) == 0) {
            continue;
        }
        if (slots[i].state == 4 || (slots[i].state != 6 && dead && slots[i].info->b18 != 0)) {
            actions[i] = 0x20;
            continue;
        }
        if (D_001D5B94 == 0 || D_001D5B94 == 2 || D_001D5B94 == 6 || slots[i].state == 7) {
            s32 r;
            if (slots[i].flags & 0x100) {
                copy_3A(&slots[i].pos, &D_00222400_003A4688);
            }
            if (slots[i].moby != 0 && !(slots[i].flags & 8)) {
                if (slots[i].flags & 0x40) {
                    func_0038D3E0(&to_listener, &slots[i].offs, m->mtx);
                    vec_add_ba(&to_listener, &to_listener, &m->pos);
                    vec_sub_ba(&delta, &to_listener, &slots[i].pos);
                    copy_3A(&slots[i].pos, &to_listener);
                } else {
                    slots[i].pos.z -= 1.0f;
                    vec_sub_ab(&delta, &slots[i].moby->pos, &slots[i].pos);
                    copy_3A(&slots[i].pos, &slots[i].moby->pos);
                    slots[i].pos.z += 1.0f;
                }
            } else {
                qzero(&delta);
            }
            vec_sub_ab(&delta, &delta, &listener_velocity);
            vec_sub_ab(&to_listener, &D_00222400_003A4688, &slots[i].pos);
            func_0038D348(&to_listener, &to_listener, 1.0f);
            radial_speeds[i] = func_0038D248(&to_listener, &delta);
            if (!(slots[i].flags & 0x10)) {
                r = func_003A41C8_003A4688(&slots[i], &slots[i].pos, 0, 0);
                volumes[i] = r * slots[i].vol / 1024;
                if (!(slots[i].info->b19 & 2)) {
                    actions[i] |= 8;
                }
            } else {
                volumes[i] = slots[i].vol;
                r = 0x400;
                if (slots[i].flags & 0x200) {
                    actions[i] |= 8;
                }
            }
            if (underwater != 0 && !(slots[i].info->b19 & 4) && water_height < slots[i].pos.z) {
                volumes[i] /= 2;
            }
            actions[i] |= 1;
            if (r < 0x20 && volumes[i] < 0x20 && (slots[i].flags & 4)) {
                actions[i] = 0x20;
                continue;
            }
            if (((u8)slots[i].flags ^ 1) & 1) {
                actions[i] |= 2;
                if (!(slots[i].flags & 0x20) && !(slots[i].info->b19 & 0x10)) {
                    actions[i] |= 4;
                }
            }
        } else {
            actions[i] = 0x10;
        }
    }

    for (i = 0; i < 52; i++) {
        s32 h;
        if (actions[i] == 0) {
            continue;
        }
        h = slots[i].handle;
        slots[i].handle = 0xFFFFFFFF;
        if (actions[i] & 0x20) {
            if (slots[i].state == 7) {
                slots[i].moby = 0;
                slots[i].s40 = 0;
                slots[i].state = 0;
                continue;
            }
            func_0013C118(h);
            slots[i].state = 6;
            func_0013C200(h, func_003A5950, &((G_3A *)D_1A30B0)->slots[i]);
            ((G_3A *)D_1A30B0)->slots[i].s4C = ((G_3A *)D_1A30B0)->slots[i].b13;
        } else if (actions[i] & 0x10) {
            func_0013C200(h, func_003A5950, &((G_3A *)D_1A30B0)->slots[i]);
            ((G_3A *)D_1A30B0)->slots[i].s4C = ((G_3A *)D_1A30B0)->slots[i].b13;
        } else {
            s32 a7 = 0;
            s32 a8 = 0;
            s32 a9 = slots[i].s14;
            s32 mode = 1;
            if ((actions[i] & 2) && !(slots[i].flags & 0x100)) {
                a7 = func_003A4228((O_3A40E8 *)&slots[i], (u128_t *)&slots[i].pos);
                mode = 7;
            }
            if (actions[i] & 4) {
                mode |= 8;
                {
                    f32 dd = radial_speeds[i];
                    if (slots[i].flags & 2) {
                        dd *= 500.0f;
                    } else {
                        dd *= 300.0f;
                    }
                    a8 = func_0013D1E8(dd);
                }
            }
            if (a9 != 0) {
                mode |= 0x10;
            }
            if (slots[i].s18 != 0) {
                a8 += slots[i].s18;
                mode |= 8;
            }
            if (underwater != 0 && !(slots[i].info->b19 & 8)) {
                mode |= 8;
                a8 -= 0x5F4;
            }
            if (slots[i].state != 7) {
                func_0013C2C0(h, mode, volumes[i] > 0x400 ? 0x400 : volumes[i], a7, a8, a9, func_003A5950, &((G_3A *)D_1A30B0)->slots[i]);
                ((G_3A *)D_1A30B0)->slots[i].s4C = ((G_3A *)D_1A30B0)->slots[i].b13;
            } else {
                Info_3A *inf = slots[i].info;
                s32 c;
                if (inf == 0 || (c = ((G_3A *)D_1A30B0)->tbl90[inf->s1C]) == -1 || c == 0) {
                    slots[i].moby = 0;
                    slots[i].s40 = 0;
                    slots[i].state = 0;
                } else {
                    slots[i].state = 1;
                    func_0013C0B8(((G_3A *)D_1A30B0)->tbl90[inf->s1C], inf->s1A,
                                  volumes[i] > 0x400 ? 0x400 : volumes[i], a7, a8, a9, func_003A5908, &((G_3A *)D_1A30B0)->slots[i]);
                }
            }
        }
    }

    func_003A2330();
    func_0013CA28();
    func_0013B620();
    func_0013CA20();
    ((G_3A *)D_1A30B0)->s44 = 0;
    ((G_3A *)D_1A30B0)->f1B20 = 0;
    return 0;
}
/* localdecomp:end func_003A4688 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A5318);

/* localdecomp:start func_003A5328 */
extern u8 D_1A30B0[];
/* Stops the sound in slot i: a playing sound is marked for stopping (state 4) and one still
   waiting to start is freed at once. */
void func_003A5328(u32 slot) {
    if (slot < 52) {
        u8 *slot_base = D_1A30B0 + slot * 128;
        u8 state = slot_base[0xD0];
        if (state == 7) {
            *(s32 *)(slot_base + 0xDC) = 0;
            *(s32 *)(slot_base + 0x100) = 0;
            slot_base[0xD0] = 0;
            return;
        }
        if (state != 0 && state != 6) slot_base[0xD0] = 4;
    }
}
/* localdecomp:end func_003A5328 */

/* localdecomp:start func_003A5380 */
typedef struct { u8 pad[0x1200]; s32 x1200; u8 pad2[0x25C0 - 0x1204]; s32 x25C0; } S_39FB60;
typedef struct { u8 pad[0x50]; u8 b50; u8 pad2[0x2F]; } S2_39FB60;
extern S_39FB60 D_001A4BE0[];
extern S2_39FB60 D_001A30B0[];
/* Returns the index of a free sound slot, or -1. Only the hero (either of the two mobys at
   D_001A4BE0) may use all 52; other sources are limited to the first 42. */
s32 func_003A5380(s32 source) {
    s32 slot_count = 0x34;
    s32 i;
    if (source == 0 || (D_001A4BE0[0].x25C0 != source && D_001A4BE0[0].x1200 != source)) slot_count = 0x2A;
    for (i = 0; i < slot_count; i++) {
        if (D_001A30B0[i + 1].b50 == 0) break;
    }
    if (i == slot_count) return -1;
    return i;
}
/* localdecomp:end func_003A5380 */

typedef int u128_39FBD8 __attribute__((mode(TI)));
typedef struct 
{
  u8 p0[0xC4];
  u8 *c4;
  u8 pC8[0x18];
  u128_39FBD8 qE0;
  u128_39FBD8 qF0;
} E_39FBD8;
typedef struct { u8 b[0x80]; } R_39FBD8;
extern s32 D_001D5B98_003A53F8;
extern u8 D_001D6E14;
extern u8 D_00222480[];
extern s32 func_00382848(s32);
/* localdecomp:start func_003A53F8 */
#include "vu0.h"
__asm__(".extern D_001D6E14, 1");
__asm__(".extern D_001D52E4, 16");
extern s32 D_001D52E4;
extern s32 func_003A41C8_003A53F8(void *, void *, void *, void *);
/* Claims a sound slot and sets it up to start the sound table entry, at the source moby or at
   pos, with a random pitch from the entry's range. Returns the slot, or -1 if none is free, the
   entry's loop byte disagrees with flag 4 or the volume would be under 0x20. */
s32 func_003A53F8(u8 *entry, u32 flags, u8 *source, u8 *pos, s32 volume_scale) {
    s32 slot;
    s32 slot_offset;
    s32 loudness = 0;
    s32 one_shot = entry[0x18] == 0;
    s32 pitch_high, pitch_low, pitch;
    if ((!(flags & 4) ? one_shot ^ 1 : one_shot) != 0) return -1;
    slot = func_003A5380((s32)source);
    if (slot >= 0) {
        {
            u8 *e;
            slot_offset = slot * 128;
            e = (u8 *)(slot_offset + (s32)D_1A30B0);
            *(s32 *)(e + 0x114) = 0;
            *(u8 **)(e + 0xC4) = entry;
            *(s16 *)(e + 0xC8) = *(s16 *)(entry + 0x1A);
            *(s16 *)(e + 0xCA) = -1;
            *(f32 *)(e + 0x110) = -1.0f;
            *(s16 *)(e + 0xCC) = volume_scale;
            *(s32 *)(e + 0xDC) = 0;
            *(s32 *)(e + 0x100) = 0;
            qzero(slot_offset + (D_1A30B0 + 0xF0));
            if (pos != 0 || source != 0) {
                if (source != 0) {
                    ((u128_39FBD8 (*)[8])D_1A30B0)[slot][14] = *(u128_39FBD8 *)(source + 0x10);
                    *(f32 *)(e + 0xE8) += 1.0f;
                } else {
                    ((u128_39FBD8 (*)[8])D_1A30B0)[slot][14] = *(u128_39FBD8 *)pos;
                }
            } else {
                flags |= 0x11;
                qzero(slot * 128 + (D_1A30B0 + 0xE0));
            }
        }
        if (!(flags & 0x10)) {
            if (D_001D5B98_003A53F8 != 0) {
                s32 i;
                for (i = 0; i < D_001D5B98_003A53F8 + 1; i++) {
                    f32 *o;
                    f32 f = func_0038D2E0(slot * 128 + (D_1A30B0 + 0xE0), D_00222480 + i * 0x460);
                    o = (f32 *)((E_39FBD8 *)(D_1A30B0 + slot * 128))->c4;
                    loudness += func_003A40F0(o, (void *)1, f, o[0], o[1]);
                }
                {
                    s32 lim = 0x400 - D_001D52E4;
                    if (loudness >= lim) loudness = lim;
                }
            } else {
                loudness = func_003A41C8_003A53F8(slot * 128 + (D_1A30B0 + 0xC0), slot * 128 + (D_1A30B0 + 0xE0), 0, 0);
            }
        } else {
            loudness = volume_scale;
        }
        if (loudness < 0x20) return -1;
        {
            u8 *e = (u8 *)(slot * 128 + (s32)D_1A30B0);
            *(u32 *)(e + 0x118) = flags;
            e[0xD0] = 7;
            *(s16 *)(e + 0xCE) = 0;
        }
        pitch_high = *(s32 *)(entry + 0x14);
        pitch_low = *(s32 *)(entry + 0x10);
        if (pitch_high != pitch_low) pitch = func_00382848(pitch_high - pitch_low) + *(s32 *)(entry + 0x10);
        else pitch = pitch_high;
        {
            u8 *e = (u8 *)(slot * 128 + (s32)D_1A30B0);
            u8 t = D_001D6E14;
            *(s32 *)(e + 0xD4) = pitch;
            *(u32 *)(e + 0xC0) = 0xFFFFFFFF;
            D_001D6E14 = t + 1;
            *(s32 *)(e + 0xD8) = 0;
            e[0xD3] = t;
        }
    } else {
        slot = -1;
    }
    return slot;
}
/* localdecomp:end func_003A53F8 */

/* localdecomp:start func_003A56A0 */
typedef struct { u8 pad[0xD]; u8 bD; u8 pad2[0x1A]; s32 f28; } O_39FE80;
typedef struct { u8 pad[0x24]; O_39FE80 *o; } P_39FE80;
extern u8 D_1A30B0[];
extern s32 func_003A53F8();
/* Plays sound number index of a moby's class at the moby. Returns the sound slot, or -1 if the
   class has no such sound or it could not start. */
s32 func_003A56A0(s32 index, s32 flags, P_39FE80 *moby) {
    O_39FE80 *moby_class;
    s32 slot;
    u8 *slot_data;
    if (moby == 0) return -1;
    moby_class = moby->o;
    if (moby_class == 0) return -1;
    if (moby_class->f28 == 0) return -1;
    if (index >= moby_class->bD) return -1;
    slot = func_003A53F8(moby_class->f28 + index * 32, flags, moby, 0, 0x400);
    if (slot >= 0) {
        slot_data = D_1A30B0 + slot * 128;
        *(s32 *)(slot_data + 0xDC) = (s32)moby;
        *(s16 *)(slot_data + 0xCA) = index;
        *(s32 *)(slot_data + 0x108) = -1;
    }
    return slot;
}
/* localdecomp:end func_003A56A0 */

/* localdecomp:start func_003A5748 */
/* PAL candidate for func_003A5748 (boot_elf/text/3A2FC0.c).

   Retail reads D_001D9D2C and D_001D5B9C with lui/%lo, not through $gp
   (lui $v1,%hi(D_1D9D2C); lw $v1,%lo(D_1D9D2C)($v1)).  The .extern size hints
   say the two globals are bigger than 8 bytes, so they are not small data and
   the assembler reaches them absolutely (docs/us/compiler_matrix_findings.md,
   "Declaration rule for -G8"; the same idiom the other matched files use). */

__asm__(".extern D_001D9D2C, 16");
__asm__(".extern D_001D5B9C, 16");
extern s32 D_001D9D2C;
extern s32 D_001D5B9C;
extern u8 D_1A30B0[];
extern s32 func_003A53F8();
/* Plays entry index of the level's sound table (D_001D9D2C) from moby c. Returns the sound slot,
   or -1. */
s32 func_003A5748(s32 index, s32 flags, s32 moby) {
    s32 slot;
    u8 *slot_data;
    if (D_001D9D2C == 0) return -1;
    if (index >= D_001D5B9C) return -1;
    slot = func_003A53F8(D_001D9D2C + index * 32, flags, moby, 0, 0x400);
    if (slot >= 0) {
        slot_data = D_1A30B0 + slot * 128;
        *(s32 *)(slot_data + 0xDC) = moby;
        *(s16 *)(slot_data + 0xCA) = index;
    }
    return slot;
}
/* localdecomp:end func_003A5748 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A57D8);
