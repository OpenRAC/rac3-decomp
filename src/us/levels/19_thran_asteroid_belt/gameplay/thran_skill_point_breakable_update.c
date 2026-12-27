#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `thran_skill_point_breakable_update`. Constants changed from PAL to NTSC-U:
 * 400 -> 480.
 */

/* localdecomp:start func_L19_00336010 */
__asm__(".extern D_L19_001DCDE0, 4");
__asm__(".extern D_L19_001DCDC0, 8");
__asm__(".extern D_L19_001DCDB8, 8");
__asm__(".extern D_L19_001DCDB0, 8");
extern s32 thran_blast_kept_bangle_us;
extern u8 thran_blast_debris_velocity_range_us[8];
extern u8 thran_blast_debris_spin_range_us[8];
extern u8 thran_blast_debris_gravity_range_us[8];
extern f32 D_L19_001E1010_00336010;
extern f32 D_L19_001D7EC4_00336010;
extern u8 *damage_queue_get(struct Moby *, s32, s32);
extern f32 vec_distance_us(void *, void *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_play_sound_us(s32, s32, struct Moby *);
extern void moby_burst_debris_thran_us(struct Moby *, void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void thran_blast_particle_burst_us(struct Moby *);
extern void skill_point_award(s32);
extern s32 text_fit_scale_forward_us(void *);
extern void moby_remove_us(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 *unk_20;
} ThranSkillPointBreakableUpdateData;


/* Steps a moby's state machine: state 0 switches to state 1, state 1 waits for the other moby it
 * collides with to be in line of sight (collision test) before switching to state 2, then continues
 * in later states. */
void thran_blast_moby_update_us(struct Moby *obj) {
    struct ThranVars *p = obj->pvar;
    ThranSkillPointBreakableUpdateData *h;
    vu0_v4 a;
    vu0_v4 *pa;
    vu0_v4 b;
    s32 r;
    s32 res;

    switch (obj->state) {
    case 0:
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (p->unk_00 == 0) {
            h = damage_queue_get(obj, 0x8010000, 0);
            if (h != 0) {
                pa = &a;
                a = *(vu0_v4 *)&obj->position;
                a.z = a.z + 0.5f;
                r = 1;
                if (h->unk_20 != 0) {
                    b = ((ThranSkillPointBreakableUpdateState *)h->unk_20)->attacker_point;
                    b.z = b.z + 0.5f;
                    if (vec_distance_us(&b, pa) < 64.0f) {
                        res = coll_line_us(&b, pa, 2, obj, 0);
                        r = 0;
                        if (res == 0)
                            r = 1;
                    }
                }
                if (r != 0)
                    moby_set_state(obj, 2, -1);
            }
        }
        obj->hit = 0xFF;
        break;
    case 2:
        moby_play_sound_us(0, 0, obj);
        moby_burst_debris_thran_us(obj, thran_blast_debris_velocity_range_us, thran_blast_debris_spin_range_us, thran_blast_debris_gravity_range_us, 0xFFF, -1, thran_blast_kept_bangle_us, 0x10, 0xFFFF, 0xFF, 0);
        thran_blast_particle_burst_us(obj);
        p->timer = 0x1E0;
        skill_point_award(0x16);
        if (thran_blast_kept_bangle_us >= 0)
            obj->bangles = (1 << thran_blast_kept_bangle_us) | 0x8000;
        else
            obj->mode_flags |= 0x41;
        moby_set_state(obj, 3, -1);
        break;
    case 3:
        if (text_fit_scale_forward_us(&p->timer) != 0) {
            D_L19_001D7EC4_00336010 = D_L19_001E1010_00336010;
            moby_remove_us(obj);
        }
        break;
    }
}
/* localdecomp:end func_L19_00336010 */
