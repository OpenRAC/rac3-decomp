#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_marker_update_mp.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_0055D6B0 */
#include "vu0.h"
typedef struct S_0055D6B0Inner {
    /* 0x0000 */ u8 pad0[0x40];
    /* 0x0040 */ u8 matrix_z[0x10];
    /* 0x0050 */ u8 pad50[0x50];
    /* 0x00A0 */ vu0_q position;
    /* 0x00B0 */ u8 pad_b0[0x24A8];
    /* 0x2558 */ s32 net_data;
} S_0055D6B0Inner;
extern void moby_remove(void *);
extern void vec_scale(void *, void *, f32);
extern void frame_draw_callback_add(void *, void *);
extern void draw_callback3_add(void *, void *);
extern void mp_hero_marker_draw(u8 *);
extern void moby_empty_update_6(void *);

/* Update of the hero marker: removes it when its hero's +0x2558 is 0, otherwise keeps it 2 units
   above him, registers its draw callbacks and runs the per-frame one. */
void hero_marker_update_mp(struct Moby *marker_bytes) {
    struct Moby *marker = (struct Moby *)marker_bytes;
    S_0055D6B0Inner **owner_slot = *(struct S_0055D6B0Inner * **)&marker->pvar;
    vu0_v4 v[2];
    if (*owner_slot != 0 && (*owner_slot)->net_data == 0) {
        moby_remove(marker_bytes);
        return;
    }
    *(vu0_q *)&v[0] = (*owner_slot)->position;
    vec_scale(&v[1], (*owner_slot)->matrix_z, 0.8f);
    vec_add_ab(&v[0], &v[0], &v[1]);
    if (marker_bytes->state == 0) {
        frame_draw_callback_add(mp_hero_marker_draw, marker);
        marker_bytes->state = 1;
    }
    *(vu0_q *)&marker->position = (*owner_slot)->position;
    marker_bytes->position.z += 2.0f;
    draw_callback3_add(moby_empty_update_6, marker);
}
/* localdecomp:end func_L39_0055D6B0 */
