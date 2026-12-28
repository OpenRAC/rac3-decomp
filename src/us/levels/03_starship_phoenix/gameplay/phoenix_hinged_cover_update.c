#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L03_003A08E0 */
typedef struct {
    /* 0x00 */ s32 cuboid;
    /* 0x04 */ f32 open_amount;
} PhoenixHingedCoverVars;

extern f32 D_001DE420_sda; __asm__(".extern D_001DE420_sda, 4");
extern f32 D_001DE41C_sda; __asm__(".extern D_001DE41C_sda, 4");
extern u8 hero_position_us[];
extern void phoenix_hinged_cover_init(void *);
extern int phoenix_hinged_cover_flags_complete();
extern void moby_set_state(void *, s32, s32);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern void help_show(s32, s32);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern f32 cosine_ease_us(f32, f32, f32);

/* Steps a moby state machine that raises and lowers a value (s->f4) by a step while a cuboid test
 * against the hero holds, using cosine_ease to set the rotation and moby_set_state to switch states
 * 2-5. */
void phoenix_hinged_cover_update_us(struct Moby *self) {
    PhoenixHingedCoverVars *s;
    struct MobyHit *t;
    phoenix_hinged_cover_init(self);
    s = self->pvar;
    switch (self->state) {
    case 1:
        if (phoenix_hinged_cover_flags_complete(self)) {
            moby_set_state(self, 5, -1);
        } else {
            t = damage_queue_get(self, 0x30000, 0);
            if (t != 0) {
                self->hit = 0xFF;
                if (t->attacker != 0) {
                    if (t->attacker->oclass == 0x47) {
                        help_show(0xA18, 5);
                    }
                }
            }
        }
        break;
    case 2:
        s->open_amount = s->open_amount + D_001DE420_sda;
        if (s->open_amount >= 1.0f) {
            s->open_amount = 1.0f;
            moby_set_state(self, 3, -1);
        }
        self->rotation.y = cosine_ease_us(0.0f, D_001DE41C_sda * DEG_TO_RAD(1.0f), s->open_amount);
        if (point_in_cuboid_us(hero_position_us, s->cuboid, 0) == 0) {
            moby_set_state(self, 4, -1);
        }
        break;
    case 3:
        if (point_in_cuboid_us(hero_position_us, s->cuboid, 0) == 0) {
            moby_set_state(self, 4, -1);
        }
        break;
    case 4:
        s->open_amount = s->open_amount - D_001DE420_sda;
        if (s->open_amount <= 0.0f) {
            s->open_amount = 0.0f;
            moby_set_state(self, 5, -1);
        }
        self->rotation.y = cosine_ease_us(0.0f, D_001DE41C_sda * DEG_TO_RAD(1.0f), s->open_amount);
        if (point_in_cuboid_us(hero_position_us, s->cuboid, 0) != 0) {
            moby_set_state(self, 2, -1);
        }
        break;
    case 5:
        if (point_in_cuboid_us(hero_position_us, s->cuboid, 0) != 0) {
            moby_set_state(self, 2, -1);
        }
        break;
    }
}
/* localdecomp:end func_L03_003A08E0 */
