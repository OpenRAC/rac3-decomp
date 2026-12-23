#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_003F11C8 (src/levels/shared/L40_003F11C8.c) */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;
typedef struct Moby Moby;
struct Moby {
    u8 pad0[0x10];
    Vec4 pos;
    u8 field_20;
    u8 pad21[0x47];
    void *pVar;
};

/* localdecomp:start func_L40_003F0D20 */
extern s32 *D_L40_002412A0;
extern s32 net_time_us[];
extern u8 *hero_local_get(s32);
extern s32 *net_msg_alloc(void);
extern s32 net_msg_header_us(s32, s32, s32, s32, void *);

/* Looks up the record whose id matches the moby's value at vars 0x304 (when vars 0x264 is 0x539)
 * and, if that record's byte at 0x1A11 is 2, creates a handler with `net_msg_header_us` stored at the
 * slot from `net_msg_alloc`. */
void squad_leader_send_release(Moby *self, s32 a1) {
    u8 *v = self->pVar;
    u8 *p = 0;
    s32 *n;
    s32 i;

    if (*(s32 *)(v + 0x264) != 0x539) {
        return;
    }
    if (*(s32 *)(v + 0x304) <= 0) {
        return;
    }
    for (i = 0; i < *D_L40_002412A0; i++) {
        p = hero_local_get(i);
        if (*(s32 *)p == *(s32 *)(v + 0x304)) {
            break;
        }
    }
    if (i == *D_L40_002412A0) {
        return;
    }
    if (p[0x1A11] != 2) {
        return;
    }
    n = net_msg_alloc();
    if (n != 0) {
        *n = net_msg_header_us(1, a1, net_time_us[0], 6, n);
    }
}
/* localdecomp:end func_L40_003F0D20 */
