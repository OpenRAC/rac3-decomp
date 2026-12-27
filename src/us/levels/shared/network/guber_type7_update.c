#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "structs/network_types.h"
#include "structs/globals_network.h"

extern MobyClassGuberInfo *moby_class_interface(struct Moby *);

/* localdecomp:start func_L39_0066A4C8 */
typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0xC];
    /* 0x18 */ struct Moby *moby;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ void (*fn20)(struct Moby *);
    /* 0x24 */ s32 timer;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ u8 elect;
    /* 0x2D */ u8 unk_2D[3];
    /* 0x30 */ s32 last_send_time;
    /* 0x34 */ u8 unk_34[0x10];
    /* 0x44 */ s32 decider;
    /* 0x48 */ s32 old;
    /* 0x4C */ s32 old2;
    /* 0x50 */ u8 unk_50;
    /* 0x51 */ u8 sequence;
} Type7Guber;
extern s32 mp_network_state_us[];
extern s32 net_time_us[];
extern s32 guber_type7_client_left_time_us;
__asm__(".extern D_L39_002464B4, 4");
__asm__(".extern D_L39_002464B8, 4");
extern f32 guber_type7_hand_over_distance_us;
extern s32 *mp_local_player_count_us;
extern s32 frame_count_mp_us;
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
    struct MpNetworkState *g;
    if (o->moby == 0) return;
    if (o->timer >= 0 && o->timer <= net_time_us[0]) {
        o->timer = -1;
        ((Type7ClassInterface *)moby_class_interface(o->moby))->fn14(o->moby, 0);
    }
    if (o->fn20 != 0) o->fn20(o->moby);
    if (o->elect == 0) return;
    if (o->unk_08 == 2) return;
    g = mp_network_state_us;
    if (!(guber_type7_client_left_time_us + 3000 < g->time)) return;
    if (o->decider == -1) o->decider = guber_type7_elect_client(o);
    same = 1;
    if (*mp_local_player_count_us >= 3) { s32 t = ((s32)o->moby >> 8 ^ frame_count_mp_us) & 0xF; same = t == 0; }
    if (!same) return;
    if (o->decider != g->client) return;
    if (o->last_send_time + 3000 >= g->time && o->old != -1) return;
    n = guber_type7_find_controller(o, &pos[0], &pos[1]);
    if (o->old == -1) {
        if (n != -1) {
            guber_type7_send_grant((s32 *)o, n, o->sequence, *(u8 *)&g->client);
            o->old2 = -1;
            o->old = n;
            o->sequence++;
            return;
        }
    } else if (n == -1) {
        guber_type7_send_release((s32 *)o, o->sequence, *(u8 *)&g->client);
        o->old = n;
        o->old2 = -1;
        o->sequence++;
        return;
    }
    if (o->old == n) return;
    if (o->old == -1) return;
    if (n == -1) return;
    if (pos[1] > guber_type7_hand_over_distance_us && (pos[0] < guber_type7_hand_over_distance_us || pos[0] < pos[1] * 0.5f)) {
        s32 old;
        struct MpNetworkState *q = (struct MpNetworkState *)mp_network_state_us;
        guber_type7_send_hand_over((s32 *)o, n, o->sequence, *(u8 *)&q->client);
        old = o->old;
        o->old = n;
        o->old2 = old;
        o->sequence = o->sequence + 1;
    }
}
/* localdecomp:end func_L39_0066A4C8 */
