#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/veldin_records.h"
#include "vu0.h"

/* localdecomp:start func_L01_0046E318 */
extern u8 *D_L01_002212A8[];
extern f32 D_L01_001D7F34;
__asm__(".extern D_L01_001D7F34, 4");
extern s32 timer_tick_short_us(void *);
extern void particle_free_us(struct ClassL01_0046e318Record *);

/*
 * Update of particle type 0x64: moves it by its velocity and an optional second one, applies
 * gravity once its timer has run out, grows it when it uses the first texture of its list, and
 * frees it below its floor height.
 */
void particle_floor_fall_update_us(struct ClassL01_0046e318Record *p) {
    struct ClassL01_0046e318Puff *puff = &p->puff;
    if (timer_tick_short_us(p->unk_0A)) {
        puff->unk_08 = puff->unk_08 - puff->unk_18;
    }
    vec_add_ab(&p->position, &p->position, &p->puff);
    if (puff->unk_1C != 0) {
        vec_add_ba(&p->position, &p->position, puff->unk_1C);
    }
    p->spin = p->spin + puff->spin;
    if (p->texture == *D_L01_002212A8[0]) {
        p->size = p->size + D_L01_001D7F34 * 0.016666668f * 210000.0f;
    }
    if (p->position.z < puff->floor_z) {
        particle_free_us(p);
    }
}
/* localdecomp:end func_L01_0046E318 */
