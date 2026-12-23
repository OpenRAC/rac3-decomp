#include "common.h"
#include "names/levels/shared.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;
typedef struct Moby Moby;
typedef struct {
    u8 pad0[0x29C];
    s32 field_29C;
    u8 pad2A0[0x5C];
    s32 count;
    s32 field_300;
    s32 field_304;
    u8 pad308[8];
    Moby *items[1];
} Vars;
typedef struct {
    u8 pad0[0x354];
    s32 field_354;
    u8 pad358[8];
    Vec4 pos;
} VarsB;
struct Moby {
    u8 pad0[0x10];
    Vec4 pos;
    u8 field_20;
    u8 pad21[0x47];
    void *pVar;
};
typedef int u128_3F1460 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec4_003F1538;

/* localdecomp:start func_L40_003F11C8 */
extern s32 *local_player_count_ptr;
extern s32 net_time[];
extern u8 *hero_local_get(s32);
extern s32 *net_msg_alloc(void);
extern s32 net_msg_header(s32, s32, s32, s32, void *);

/* squad_leader_send_release: When this console holds the player a squad leader follows, and that player is in state 2 (+0x1A11), sends the type-1 update with argument 6, which
 * makes every console release the squad (see squad_bot_handle_messages). Only leaders (0x539) with a followed player (+0x304 above 0) send it.
 * @param self the leader moby.
 * @param a1 the leader's guber UID.
 */
void squad_leader_send_release(Moby *moby, s32 uid) {
    u8 *pvar = moby->pVar;
    u8 *ratchet = 0;
    s32 *msg;
    s32 i;

    if (*(s32 *)(pvar + 0x264) != 0x539) {
        return;
    }
    if (*(s32 *)(pvar + 0x304) <= 0) {
        return;
    }
    for (i = 0; i < *local_player_count_ptr; i++) {
        ratchet = hero_local_get(i);
        if (*(s32 *)ratchet == *(s32 *)(pvar + 0x304)) {
            break;
        }
    }
    if (i == *local_player_count_ptr) {
        return;
    }
    if (ratchet[0x1A11] != 2) {
        return;
    }
    msg = net_msg_alloc();
    if (msg != 0) {
        *msg = net_msg_header(1, uid, net_time[0], 6, msg);
    }
}
/* localdecomp:end func_L40_003F11C8 */
