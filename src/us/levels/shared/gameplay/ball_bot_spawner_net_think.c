#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_003D9160 (src/levels/shared/L40_003D8FB0.c) */
extern s32 net_msg_header_us(s32, void *, s32, void *, void *);
extern s32 *net_msg_alloc(void);
extern void ball_bot_spawner_net_think_us(u8 *);
extern u8 mp_network_state_us[];

/* localdecomp:start func_L40_003D8F70 */
typedef struct { u8 pad[0x88]; s32 a[1]; } TeamCodeTable;
extern void *team_code_table_us[];
extern u8 mp_network_state_us[];
extern s32 func_L40_0053B8F8(u8 *m, s32 team, s32 a2, f32 range, f32 b, f32 c, void *a3);
extern u8 *guber_find(s32);
extern void func_003BDA38(void *, s32, void *);
extern s32 ball_bot_net_send_create_us(void *, s32, s32, s32);
extern s32 *net_msg_alloc(void);
extern s32 net_msg_header_us(s32, void *, s32, void *, void *);
extern s32 guber_find_unit(s32);

/* Per-frame state machine for a moby using a state at offset 0x1B4 of its data: in state 1 looks
 * for a target with func_L40_0053B8F8 and takes the position of point 0 with moby_point_position. */
void ball_bot_spawner_net_think_us(u8 *a0) {
    u8 *r;
    s32 w;
    s32 id;
    u8 *t;
    u8 *e;
    u8 *x;
    s32 *n;
    s32 v;
    f32 buf[4] __attribute__((aligned(16)));

    r = *(u8 **)(a0 + 0x68);
    w = **(s32 **)(a0 + 0x90);
    switch (*(s32 *)(r + 0x1B4)) {
    case 0:
        *(s32 *)(r + 0x1B4) = 1;
        break;
    case 1:
        t = *(u8 **)(r + 0x1A8);
        id = -1;
        if (t == 0 || t[0x31] == 0 || *(s16 *)(*(u8 **)(t + 0x1C) + 0xAA) != 0x109A) {
            id = -1;
            if (++*(s32 *)(r + 0x1D4) >= 11) {
                id = func_L40_0053B8F8(a0, ((TeamCodeTable *)team_code_table_us[0])->a[*(s32 *)(r + 0x1A0)], 0,
                                       *(f32 *)(r + 0x1C8), -1.0f, 10.0f, 0);
                if (id == -1) {
                    return;
                }
                e = guber_find(id);
                if (e != 0 && (e[3] & 0xF) == 0 && (x = *(u8 **)(e + 0x2528)) != 0 &&
                    *(s16 *)(*(u8 **)(x + 0x2D0) + 0xAA) == 0x107E) {
                    id = -1;
                }
                if (id == -1) {
                    return;
                }
                *(s32 *)(r + 0x1D4) = 0;
            }
        }
        if (id != -1) {
            func_003BDA38(a0, 0, buf);
            v = ball_bot_net_send_create_us(buf, *(s32 *)(r + 0x1A0), *(s32 *)(r + 0x1D0), -1);
            *(s32 *)(r + 0x1B8) = 0;
            *(s32 *)(r + 0x1B4) = 2;
            *(s32 *)(r + 0x1AC) = v;
            n = net_msg_alloc();
            if (n != 0) {
                *n = net_msg_header_us(1, (void *)w, *(s32 *)(mp_network_state_us + 0x128) + 500, 0, n);
            }
        }
        break;
    case 2:
        if (*(s32 *)(r + 0x1CC) < ++*(s32 *)(r + 0x1B8)) {
            *(s32 *)(r + 0x1B4) = 1;
            *(s32 *)(r + 0x1A8) = guber_find_unit(*(s32 *)(r + 0x1AC));
        }
        break;
    }
}
/* localdecomp:end func_L40_003D8F70 */
