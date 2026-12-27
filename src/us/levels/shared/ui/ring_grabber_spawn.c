#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_ui.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `ring_grabber_spawn` in src/levels/shared/ui/ring_shot_emit_sparkle.c.
 * Constants changed from PAL to NTSC-U: 0.02 -> 0.0166667.
 */
#include "vu0.h"

/* localdecomp:start func_L03_003B79E8 */
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_point_position_us(u8 *, s32, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ u8 *unk_68;
} RingGrabberSpawnData;


/* Spawns a moby (class 0x1C19) attached to a0, fills its data block with a scaled value and two
 * moby_point_position lookups at a1 and a1-0x20, and returns it (or 0). */
struct Moby *ring_grabber_spawn_us(RingGrabberSpawnData *a0, s32 a1, f32 f) {
    struct Moby *m = moby_spawn_us(0x1C19, 0x80);
    if (m != 0) {
        struct RingGrabber2Vars *pv = m->pvar;
        u8 *s;
        m->update_dist = 0xFF;
        m->draw_dist = 0x40;
        m->in_view = 1;
        m->parent = a0;
        pv->unk_20 = f * 0.0166666675f;
        pv->unk_28 = 0;
        pv->unk_2C = 0;
        pv->joint = a1;
        s = a0->unk_68;
        moby_point_position_us(*(u8 **)s, a1, &pv->position);
        moby_point_position_us(*(u8 **)s, a1 - 0x20, pv);
        pv->owner = *(s32 *)s;
        m->position = pv->position;
    }
    return m;
}
/* localdecomp:end func_L03_003B79E8 */
