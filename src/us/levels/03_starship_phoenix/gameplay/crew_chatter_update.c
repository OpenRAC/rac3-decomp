#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"
#include "structs/moby.h"

/* localdecomp:start func_U_L03_003AE8E0 */
typedef struct {
    /* 0x000 */ u8 pad0[0x128];
    /* 0x128 */ int speaker;
    /* 0x12C */ int listener;
    /* 0x130 */ int state;
    /* 0x134 */ int wait_frames;
    /* 0x138 */ int cuboid;
    /* 0x13C */ u8 pad13C[0x190-0x13C];
    /* 0x190 */ int unk_190;
    /* 0x194 */ int unk_194;
    /* 0x198 */ int unk_198;
    /* 0x19C */ int unk_19C;
} CrewChatterPvars;
extern char D_001A4C60_003AE8E0[];
extern StreamState D_001CCFD0_003AE8E0;
int point_in_cuboid_us();
int rand_int_us();
void timer_tick_us();
int func_L03_003AE888_003AE8E0();
void func_L03_003AED98_003AE8E0();
int func_L03_003AEE48_003AE8E0();
void func_L03_003AE790_003AE8E0();
void func_L03_003AE608_003AE8E0();
void func_L03_003AE6D8_003AE8E0();
int func_L03_003AE5B8_003AE8E0();
int func_L03_003AE4B0_003AE8E0();
void func_L03_003AE568_003AE8E0();

/* Runs a state machine (states 0-7) for a puzzle-like moby: waits for point_in_cuboid on the hero,
 * then steps through helper calls on its two entries (f128 and f12C) with timers, and re-arms with
 * a random 300-700 tick delay. */
void crew_chatter_update_us(struct Moby *a) {
    CrewChatterPvars *s = a->pvar;
    if (point_in_cuboid_us(D_001A4C60_003AE8E0, s->cuboid, 0) == 0) {
        if (s->state != 0) {
            s->state = 7;
        }
        return;
    }
    if (s->state != 0) {
        if (func_L03_003AE888_003AE8E0() == 0) {
            return;
        }
    }
    switch (s->state) {
    case 0:
        s->wait_frames = 0x12C;
        func_L03_003AED98_003AE8E0(a);
        s->state = 1;
    case 1:
        if (func_L03_003AEE48_003AE8E0(a) != 0) {
            s->state = 2;
        }
        break;
    case 2:
        if (s->wait_frames == 0) {
            func_L03_003AE790_003AE8E0(a, s->speaker, s->listener);
            func_L03_003AE608_003AE8E0(a, s->speaker, 0);
            func_L03_003AE6D8_003AE8E0(a, s->speaker, s->listener);
            if (s->listener == 0) {
                func_L03_003AE790_003AE8E0(a, 0, s->speaker);
            }
            s->state = 3;
        }
        break;
    case 3:
        if (func_L03_003AE5B8_003AE8E0(a, s->speaker) != 0) {
            if (func_L03_003AE4B0_003AE8E0(a, s->unk_190, s->speaker) != 0) {
                s->state = 4;
            }
        }
        break;
    case 4:
        if (s->wait_frames == 0) {
            if (func_L03_003AE4B0_003AE8E0(a, s->unk_194, s->listener) != 0) {
                func_L03_003AE790_003AE8E0(a, s->listener, s->speaker);
                func_L03_003AE608_003AE8E0(a, s->speaker, 5);
                func_L03_003AE608_003AE8E0(a, s->listener, 0);
                func_L03_003AE6D8_003AE8E0(a, s->listener, s->speaker);
                s->state = 5;
            }
        }
        break;
    case 5:
        if (s->wait_frames == 0) {
            if (func_L03_003AE4B0_003AE8E0(a, s->unk_198, s->speaker) != 0) {
                func_L03_003AE608_003AE8E0(a, s->speaker, 4);
                func_L03_003AE608_003AE8E0(a, s->listener, 1);
                s->state = 6;
            }
        }
        break;
    case 6:
        if (s->wait_frames == 0) {
            if (func_L03_003AE4B0_003AE8E0(a, s->unk_19C, s->listener) != 0) {
                func_L03_003AE608_003AE8E0(a, s->speaker, 1);
                func_L03_003AE608_003AE8E0(a, s->listener, 2);
                s->state = 7;
            }
        }
        break;
    case 7:
        if (s->wait_frames == 0) {
            if (D_001CCFD0_003AE8E0.channels[1].handle == 0 && D_001CCFD0_003AE8E0.voice_request == -1 && D_001CCFD0_003AE8E0.channels[2].handle == 0) {
                int r = rand_int_us(300, 700);
                s->state = 1;
                s->wait_frames = r;
                func_L03_003AE608_003AE8E0(a, s->speaker, 3);
                func_L03_003AE608_003AE8E0(a, s->listener, 3);
                func_L03_003AE6D8_003AE8E0(a, s->speaker, -1);
                func_L03_003AE6D8_003AE8E0(a, s->listener, -1);
                func_L03_003AE790_003AE8E0(a, s->speaker, -1);
                func_L03_003AE790_003AE8E0(a, s->listener, -1);
            }
        }
        break;
    }
    timer_tick_us(&s->wait_frames);
    func_L03_003AE568_003AE8E0();
}
/* localdecomp:end func_U_L03_003AE8E0 */
