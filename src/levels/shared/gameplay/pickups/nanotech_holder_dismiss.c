#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef int s128 __attribute__((mode(TI)));

/* localdecomp:start func_L01_00303658 */
extern void *nanotech_holder_leader[];
extern void particle_free(void *);
extern void moby_remove(u8 *);

/* Frees the holder's eight orb particles, then removes the holder, except the first holder,
   which goes to state 4 and stays. */
void nanotech_holder_dismiss(u8 *moby) {
    void **orb = (void **)(*(u8 **)(moby + 0x68) + 0x30);
    s32 i;

    for (i = 7; i >= 0; i--, orb++) {
        if (*orb != 0) {
            particle_free(*orb);
            *orb = 0;
        }
    }
    if (nanotech_holder_leader[0] == moby) {
        moby[0x20] = 4;
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_00303658 */
