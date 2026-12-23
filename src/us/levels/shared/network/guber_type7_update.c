#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0066CDD0 (src/levels/shared/L39_0066CDD0.c) */
typedef struct {
    u8 pad0[52];
    u16 unk34;
} GuberSourceMoby;
typedef struct {
    u8 pad0[8];
    s32 unk8;
} MobyClassGuberInfo;
extern MobyClassGuberInfo *moby_class_interface(GuberSourceMoby *);

/* localdecomp:start func_L39_0066A4C8 */
typedef struct { u8 p0[8]; s32 w8; u8 pC[0xC]; GuberSourceMoby *w18; u8 p1C[4]; void (*fn20)(GuberSourceMoby *); s32 w24; u8 p28[4]; u8 b2C; u8 p2D[3]; s32 w30; u8 p34[0x10]; s32 w44; s32 w48; s32 w4C; u8 p50; u8 b51; } Type7Guber;
typedef struct { u8 p0[8]; s32 w8; u8 pC[0x11C]; s32 w128; } Type7UpdateNetState;
typedef struct { u8 p0[0x14]; void (*fn14)(GuberSourceMoby *, s32); } Type7ClassInterface;
extern s32 mp_network_state_us[];
extern s32 net_time_us[];
extern s32 guber_type7_client_left_time_us;
__asm__(".extern D_L39_002464B4, 4");
__asm__(".extern D_L39_002464B8, 4");
extern f32 guber_type7_hand_over_distance_us;
extern s32 *mp_local_player_count_us;
extern s32 frame_count_mp_us;
extern MobyClassGuberInfo *moby_class_interface(GuberSourceMoby *);
extern s32 guber_type7_elect_client(void *);
extern s32 guber_type7_find_controller(void *, f32 *, f32 *);
extern void guber_type7_send_grant(s32 *, s32, u8, u8);
extern void guber_type7_send_hand_over(s32 *, s32, u8, u8);
extern void guber_type7_send_release(s32 *, u8, u8);

/* Per-frame update of a tracked object: runs its countdown callback, and when enabled and enough
 * time has passed, queries `guber_type7_find_controller` and starts, switches or ends a tracked state with
 * `guber_type7_send_grant`, 0066B248 or 0066B320. */
void guber_type7_update_us(Type7Guber *o) {
    f32 pos[2];
    s32 n;
    s32 same;
    s32 *g;
    if (o->w18 == 0) return;
    if (o->w24 >= 0 && o->w24 <= net_time_us[0]) {
        o->w24 = -1;
        ((Type7ClassInterface *)moby_class_interface(o->w18))->fn14(o->w18, 0);
    }
    if (o->fn20 != 0) o->fn20(o->w18);
    if (o->b2C == 0) return;
    if (o->w8 == 2) return;
    g = mp_network_state_us;
    if (!(guber_type7_client_left_time_us + 3000 < g[0x128 / 4])) return;
    if (o->w44 == -1) o->w44 = guber_type7_elect_client(o);
    same = 1;
    if (*mp_local_player_count_us >= 3) { s32 t = ((s32)o->w18 >> 8 ^ frame_count_mp_us) & 0xF; same = t == 0; }
    if (!same) return;
    if (o->w44 != g[2]) return;
    if (o->w30 + 3000 >= g[0x128 / 4] && o->w48 != -1) return;
    n = guber_type7_find_controller(o, &pos[0], &pos[1]);
    if (o->w48 == -1) {
        if (n != -1) {
            guber_type7_send_grant((s32 *)o, n, o->b51, ((u8 *)g)[8]);
            o->w4C = -1;
            o->w48 = n;
            o->b51++;
            return;
        }
    } else if (n == -1) {
        guber_type7_send_release((s32 *)o, o->b51, ((u8 *)g)[8]);
        o->w48 = n;
        o->w4C = -1;
        o->b51++;
        return;
    }
    if (o->w48 == n) return;
    if (o->w48 == -1) return;
    if (n == -1) return;
    if (pos[1] > guber_type7_hand_over_distance_us && (pos[0] < guber_type7_hand_over_distance_us || pos[0] < pos[1] * 0.5f)) {
        s32 old;
        u8 *q = (u8 *)mp_network_state_us;
        guber_type7_send_hand_over((s32 *)o, n, o->b51, q[8]);
        old = o->w48;
        o->w48 = n;
        o->w4C = old;
        o->b51 = o->b51 + 1;
    }
}
/* localdecomp:end func_L39_0066A4C8 */
