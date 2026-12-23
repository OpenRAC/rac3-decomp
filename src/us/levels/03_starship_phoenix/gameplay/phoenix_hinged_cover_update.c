#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_003A20E0 (src/levels/03_starship_phoenix/L03_003A20E0.c) */
/* localdecomp:start func_L03_003A08E0 */
typedef struct { s32 w0; f32 f4; } PhoenixHingedCoverVars;
typedef struct { u8 pad0[0x20]; u8 state; u8 pad1[0x47]; PhoenixHingedCoverVars *s; u8 pad2[0x3C]; u8 fA8; u8 padA9; s16 hAA; u8 padAC[0x48]; f32 fF4; } PhoenixHingedCoverMoby;
typedef struct { u8 pad[0x20]; PhoenixHingedCoverMoby *q; } PhoenixHingedCoverHit;

extern f32 D_001DE420_sda; __asm__(".extern D_001DE420_sda, 4");
extern f32 D_001DE41C_sda; __asm__(".extern D_001DE41C_sda, 4");
extern u8 hero_position_us[];
extern void phoenix_hinged_cover_init(void *);
extern int phoenix_hinged_cover_flags_complete();
extern void moby_set_state(void *, s32, s32);
extern PhoenixHingedCoverHit *damage_queue_get(void *, s32, s32);
extern void help_show(s32, s32);
extern s32 func_0037E0F0(void *, s32, s32);
extern f32 func_003BE6A8(f32, f32, f32);

/* Steps a moby state machine that raises and lowers a value (s->f4) by a step while a cuboid test
 * against the hero holds, using cosine_ease to set the rotation and moby_set_state to switch states
 * 2-5. */
void phoenix_hinged_cover_update_us(PhoenixHingedCoverMoby *self) {
    PhoenixHingedCoverVars *s;
    PhoenixHingedCoverHit *t;
    phoenix_hinged_cover_init(self);
    s = self->s;
    switch (self->state) {
    case 1:
        if (phoenix_hinged_cover_flags_complete(self)) {
            moby_set_state(self, 5, -1);
        } else {
            t = damage_queue_get(self, 0x30000, 0);
            if (t != 0) {
                self->fA8 = 0xFF;
                if (t->q != 0) {
                    if (t->q->hAA == 0x47) {
                        help_show(0xA18, 5);
                    }
                }
            }
        }
        break;
    case 2:
        s->f4 = s->f4 + D_001DE420_sda;
        if (s->f4 >= 1.0f) {
            s->f4 = 1.0f;
            moby_set_state(self, 3, -1);
        }
        self->fF4 = func_003BE6A8(0.0f, D_001DE41C_sda * 0.017453292f, s->f4);
        if (func_0037E0F0(hero_position_us, s->w0, 0) == 0) {
            moby_set_state(self, 4, -1);
        }
        break;
    case 3:
        if (func_0037E0F0(hero_position_us, s->w0, 0) == 0) {
            moby_set_state(self, 4, -1);
        }
        break;
    case 4:
        s->f4 = s->f4 - D_001DE420_sda;
        if (s->f4 <= 0.0f) {
            s->f4 = 0.0f;
            moby_set_state(self, 5, -1);
        }
        self->fF4 = func_003BE6A8(0.0f, D_001DE41C_sda * 0.017453292f, s->f4);
        if (func_0037E0F0(hero_position_us, s->w0, 0) != 0) {
            moby_set_state(self, 2, -1);
        }
        break;
    case 5:
        if (func_0037E0F0(hero_position_us, s->w0, 0) != 0) {
            moby_set_state(self, 2, -1);
        }
        break;
    }
}
/* localdecomp:end func_L03_003A08E0 */
