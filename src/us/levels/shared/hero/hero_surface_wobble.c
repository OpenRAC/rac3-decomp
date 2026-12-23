#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_004DF068 */
typedef struct {
    u8 reserved0[0x600];
    s32 field600;
    u8 reserved604[0x4C];
    f32 value650;
    u8 reserved654[8];
    s16 field65C;
    u8 reserved65E[0x25C0 - 0x65E];
    u8 *target25C0;
    s32 mode25C4;
} State_L01_004DF068;

extern State_L01_004DF068 hero_us;
extern void moby_wobble(u8 *, f32 *, f32 *, f32, f32, f32);

/* When the hero global's mode is 0x81 or 0x50, turns the target moby toward its two stored angles
 * via `moby_wobble`; then, if field 0x65C is set and 0x600 is clear, copies a float (0x650)
 * into the target's +0xF4. */
void hero_surface_wobble_us(void) {
    if ((*(State_L01_004DF068 *)&hero_us).mode25C4 == 0x81 ||
        (*(State_L01_004DF068 *)&hero_us).mode25C4 == 0x50) {
        moby_wobble((*(State_L01_004DF068 *)&hero_us).target25C0,
                           (f32 *)((u8 *)&hero_us + 0x740),
                           (f32 *)((u8 *)&hero_us + 0x744), 0.1745329252f,
                           0.02617994137f, 0.03490658849f);
    }
    if ((*(State_L01_004DF068 *)&hero_us).field65C == 0) {
        return;
    }
    if ((*(State_L01_004DF068 *)&hero_us).field600 != 0) {
        return;
    }
    *(f32 *)((*(State_L01_004DF068 *)&hero_us).target25C0 + 0xF4) =
        (*(State_L01_004DF068 *)&hero_us).value650;
}
/* localdecomp:end func_L01_004DF068 */
