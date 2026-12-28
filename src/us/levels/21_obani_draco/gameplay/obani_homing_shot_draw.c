#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_21.h"

#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
extern f32 angle_add_us(f32, f32);
void obani_homing_shot_draw_us(struct Moby *arg0);

/* localdecomp:start func_L21_003AFAD8 */
typedef struct {
    u8 pad0[0x24];
    f32 angle;
    u8 pad28[0xC];
    s32 count;
    u8 pad38[0x8];
    vu0_q pos[4];
    f32 size[4];
} ObaniHomingShotTrail;

static __inline__ void copy_003B1690(vu0_q *d, vu0_q *src) {
    *d = *src;
}

void obani_homing_shot_square_draw(void *pos, s32 alpha, f32 ang);

/* Draw callback of the homing shot: spins it, draws it with up to three fading copies at its
   earlier positions, then shifts the position history. */
void obani_homing_shot_draw_us(struct Moby *moby) {
    ObaniHomingShotTrail *s;
    s32 i;
    s32 j;

    s = moby->pvar;
    s->angle = angle_add_us(s->angle, -DEG_TO_RAD(30.0f));
    obani_homing_shot_square_draw(&moby->position, 0xFF, s->angle);
    for (i = 0; i < s->count; i++) {
        obani_homing_shot_square_draw(&s->pos[i], 0xFF - i * 0x10, s->size[i]);
    }
    s->count++;
    if (s->count >= 4) {
        s->count = 3;
    }
    for (j = s->count; j >= 0; j--) {
        if (j == 0) {
            copy_003B1690(&s->pos[0], (vu0_q *)&moby->position);
            s->size[0] = s->angle;
        } else {
            copy_003B1690(&s->pos[j], &s->pos[j - 1]);
            s->size[j] = s->size[j - 1];
        }
    }
}
/* localdecomp:end func_L21_003AFAD8 */
