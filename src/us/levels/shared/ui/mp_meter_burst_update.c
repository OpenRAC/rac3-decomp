#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/levels.h"
#include "structs/moby.h"

/* localdecomp:start func_L40_004314B0 */
extern s16 D_001DC33C_sda;
__asm__(".extern D_001DC33C_sda, 2");
extern s16 D_001DC340_sda;
__asm__(".extern D_001DC340_sda, 2");
extern s16 D_001DC344_sda;
__asm__(".extern D_001DC344_sda, 2");
extern s16 D_001DC334_sda;
__asm__(".extern D_001DC334_sda, 2");
extern f32 D_001DC320_sda_004314B0;
__asm__(".extern D_001DC320_sda_004314B0, 4");
extern s32 D_001DC324_sda_004314B0;
__asm__(".extern D_001DC324_sda_004314B0, 4");
extern s32 D_001DC328_sda_004314B0;
__asm__(".extern D_001DC328_sda_004314B0, 4");
extern s32 D_001DC32C_sda_004314B0;
__asm__(".extern D_001DC32C_sda_004314B0, 4");
extern s32 D_001DC330_sda_004314B0;
__asm__(".extern D_001DC330_sda_004314B0, 4");
extern f32 D_001DC31C_sda;
__asm__(".extern D_001DC31C_sda, 4");

extern void lightning_arc_draw(void);
extern void moby_set_state(struct Moby *, s32, s32);
extern void draw_callback2_add(void (*)(void), struct Moby *);
extern f32 approach_float_us(f32 *, f32, f32);
extern void func_L01_003EBE40_004314B0(struct Moby *);
extern void moby_remove_us(struct Moby *);
extern void explosion_spawn_us(u8 *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Steps a moby's state machine: in state 1 it fills a meter to 1.0, then spawns a burst and goes to
 * state 2; later states advance a second meter, call camera_flythrough_check and remove the moby at
 * the end. */
void mp_meter_burst_update_us(struct Moby *obj) {
    u8 state = obj->state;
    struct ClassL40_004314b0Vars *s = obj->pvar;

    switch (state) {
    case 0:
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        draw_callback2_add(lightning_arc_draw, obj);
        approach_float_us(&s->unk_4C, 1.0f, s->unk_5C);
        if (1.0f <= s->unk_4C) {
            moby_set_state(obj, 2, -1);
            explosion_spawn_us(s->pos, D_001DC320_sda_004314B0, 0, D_001DC324_sda_004314B0, D_001DC328_sda_004314B0, D_001DC32C_sda_004314B0, D_001DC330_sda_004314B0,
                              D_001DC334_sda, 2, 0.0f, 0.0f, 2.0f,
                              0, D_001DC33C_sda, D_001DC340_sda, D_001DC344_sda, 1, 0, 0, s->owner,
                              0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
        break;
    case 2:
        if (s->unk_58 < 1.0f) {
            func_L01_003EBE40_004314B0(obj);
            approach_float_us(&s->unk_58, 1.0f, D_001DC31C_sda * 0.016666668f);
        } else {
            moby_remove_us(obj);
        }
        break;
    }
}
/* localdecomp:end func_L40_004314B0 */
