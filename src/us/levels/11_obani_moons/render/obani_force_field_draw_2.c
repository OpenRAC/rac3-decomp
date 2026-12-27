#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "structs/obani_moons_records.h"

#include "vu0.h"

/* localdecomp:start func_L11_003ACB98 */
__asm__(".extern D_L11_001DE168, 4");
__asm__(".extern D_L11_001DE16C, 4");
__asm__(".extern D_L11_001DE170, 4");
__asm__(".extern D_L11_001DE174, 4");
__asm__(".extern D_L11_001DE178, 4");
__asm__(".extern D_L11_001DE17C, 4");
__asm__(".extern D_L11_001DE180, 4");
extern s32 D_L11_001DE168;
extern s32 D_L11_001DE16C;
extern f32 obani_force_field_scale_x_us;
extern f32 obani_force_field_scale_y_us;
extern f32 obani_force_field_scale_z_us;
extern f32 obani_force_field_scroll_us;
extern f32 obani_force_field_scroll_speed_us;
extern void vec_scale_us(void *, void *, f32);
extern void fx_ring_fan_us(void *, s32, s32, f32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s32 unk_0C;
} ObaniForceFieldDraw2Data;


/*
 * Draws a green ring fan effect (fx_ring_fan) from the moby's basis vectors scaled by three
 * constants, advancing a looping 0-1 phase global each call; alpha comes from a variable.
 */
void obani_force_field_draw_us(struct ObaniForceFieldRecord *a0)
{
    vu0_q m[4];
    vu0_q p;
    ObaniForceFieldDraw2Data *v;
    f32 t;

    p = *(vu0_q *)&a0->unk_10;
    m[0] = *(vu0_q *)&a0->unk_C0;
    m[1] = *(vu0_q *)&a0->unk_D0;
    m[2] = *(vu0_q *)&a0->unk_E0;
    m[3] = p;
    v = a0->unk_68;
    vec_scale_us(&m[0], &m[0], obani_force_field_scale_x_us);
    vec_scale_us(&m[1], &m[1], obani_force_field_scale_y_us);
    vec_scale_us(&m[2], &m[2], obani_force_field_scale_z_us);
    t = obani_force_field_scroll_us + obani_force_field_scroll_speed_us;
    obani_force_field_scroll_us = t;
    if (1.0f < t) {
        obani_force_field_scroll_us = t - 1.0f;
    }
    fx_ring_fan_us(m, D_L11_001DE168, (v->unk_0C << 24) | 0x20AF20, obani_force_field_scroll_us, D_L11_001DE16C, 1);
}
/* localdecomp:end func_L11_003ACB98 */
