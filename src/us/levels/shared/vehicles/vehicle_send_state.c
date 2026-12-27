#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/vector.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006647E8 */
typedef struct {
    Vec3f a;
    Vec3f b;
    s32 c;
    s32 d;
    u8 flags;
} VehicleStateMsg;
__asm__(".extern D_L39_00240734, 16");
extern s32 D_L39_00240734;
extern struct MpNetworkState mp_network_state_us;
extern void fill_words_us(void *, s32, s32);
extern void dme_send_app_us(s32, s32, s32, s32, s32, void *);

/* Copies a three-float vector from s to d. */
static __inline__ void cp_006670C0(Vec3f *d, Vec3f *s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}
/* Nothing is sent when the network state word +0x170 is set. */
void vehicle_send_state_us(u8 *obj, s32 a1, s32 a2, s32 a3, s32 a4) {
    VehicleStateMsg s;
    if (a4) {
        fill_words_us(&s, 0, 12);
        cp_006670C0(&s.b, (Vec3f *)(obj + 0x210));
    } else {
        cp_006670C0(&s.a, (Vec3f *)(obj + 0x230));
        cp_006670C0(&s.b, (Vec3f *)(obj + 0x240));
    }
    s.d = *(s32 *)obj;
    s.c = a1;
    if (a2) {
        s.flags = 1;
    } else if (a4) {
        s.flags = 4;
    } else {
        s.flags = 0;
    }
    if (obj[0x300]) {
        s.flags |= 8;
    }
    if (a3) {
        s.flags |= 2;
    }
    if (mp_network_state_us.offline == 0) {
        dme_send_app_us(mp_network_state_us.reliable | 0x10, mp_network_state_us.connection, -1, D_L39_00240734, 0x24, &s);
    }
}
/* localdecomp:end func_L39_006647E8 */
