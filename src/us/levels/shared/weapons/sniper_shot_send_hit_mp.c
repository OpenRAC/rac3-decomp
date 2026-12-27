#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/shared_weapons_records.h"

#include "vu0.h"
extern void sniper_shot_send_hit_mp_us(struct Moby *, u8 *);
#include "vu0.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_00550B50 */
#include "vu0.h"

typedef struct {
    s16 unk_00;
    u8 unk_02;
    u8 unk_03;
    s32 time;
    u32 unk_08;
    Vec3f c;
    Vec3f a;
} Buf;
extern struct MpNetworkState mp_network_state_us;
extern s32 D_L39_00240760_00550B50;
extern s32 func_L39_0061B008_00550B50(void *);
extern void dme_send_app_us(s32, s32, s32, s32, s32, void *);

/* Copies x, y and z from src to dst. */
static __inline__ void v3copy_005514A0(Vec3f *d, Vec3f *s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

/* Sends the shot's result to the other consoles: the shooter's player index, the time, the UID of
   the moby hit (or none) with the offset from it (else the shot position), and the start point.
   */
void sniper_shot_send_hit_mp_us(struct Moby *self, u8 *other) {
    Buf buf;
    vu0_v4 d;
    struct SniperShotSendRecord *s2;
    u8 *t;
    u8 v;

    s2 = self->pvar;
    t = s2->ratchet;
    buf.time = mp_network_state_us.time;
    buf.unk_00 = 3;
    buf.unk_03 = 8;
    v = t[0x2544] | 0x40;
    buf.unk_02 = v;
    if (s2->unk_38 == 1) {
        buf.unk_02 = v | 0x80;
    }
    buf.unk_08 = func_L39_0061B008_00550B50(other);
    if (buf.unk_08 != 0xFFFFFFFF && other != 0) {
        vec_sub_ab(&d, &self->position, other + 0x10);
        v3copy_005514A0(&buf.a, (Vec3f *)&d);
    } else {
        v3copy_005514A0(&buf.a, (Vec3f *)(&self->position));
    }
    v3copy_005514A0(&buf.c, s2->unk_10);
    if (mp_network_state_us.offline == 0) {
        dme_send_app_us(mp_network_state_us.reliable | 0x80, mp_network_state_us.connection, -1, D_L39_00240760_00550B50, 0x24, &buf);
    }
    s2->unk_3B = 1;
}
/* localdecomp:end func_L39_00550B50 */
