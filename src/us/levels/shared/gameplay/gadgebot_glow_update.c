#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"


typedef vu0_v4 t0v;


#include "vu0.h"
extern s32 D_L19_001DF240_003336C8;
extern f32 fast_sin_us(f32);
extern f32 angle_add_us(f32, f32);
#include "vu0.h"
extern u16 *D_L19_0021C260_003336C8[];
extern u8 *D_L19_001DF71C_003336C8;
extern s32 D_L19_001DF758_003336C8 __attribute__((section(".sdata")));
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/gameplay_types.h"
extern void gadgebot_glow_update_us(void *a);

/* localdecomp:start func_L19_003336C8 */
extern f32 gadgebot_idle_glow_pulse_speed_us;
__asm__(".extern D_L19_001DCC68, 4");
extern f32 gadgebot_command_glow_pulse_speed_us;
__asm__(".extern D_L19_001DCC6C, 4");
extern f32 D_L19_001DCC70_003336C8;
__asm__(".extern D_L19_001DCC70_003336C8, 4");
extern f32 gadgebot_mode8_glow_pulse_speed_us;
__asm__(".extern D_L19_001DCC74, 4");
extern s32 D_L19_001DCC28_003336C8[2];
__asm__(".extern D_L19_001DCC28_003336C8, 8");
extern s32 D_L19_001DCC30_003336C8[2];
__asm__(".extern D_L19_001DCC30_003336C8, 8");
extern s32 D_L19_001DCC38_003336C8[2];
__asm__(".extern D_L19_001DCC38_003336C8, 8");
extern s32 gadgebot_device_glow_colours_us[2];
__asm__(".extern D_L19_001DCC40, 8");
extern s32 D_L19_001DCC50_003336C8[2];
__asm__(".extern D_L19_001DCC50_003336C8, 8");
extern s32 gadgebot_lift_glow_colours_us[2];
__asm__(".extern D_L19_001DCC58, 8");
extern s32 D_L19_001DCC60_003336C8[2];
__asm__(".extern D_L19_001DCC60_003336C8, 8");
extern s32 colour_lerp_us(s32, s32, f32);
extern void draw_callback2_add(void *, void *);
extern void gadgebot_group_glow_draw(u8 *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x368];
    /* 0x368 */ s32 unk_368;
} GadgebotGlowUpdateVars;


/* Pulses a visible Gadgebot's glow color, with colors and speed chosen by its command, and once a
   frame registers one glow draw for its whole group. */
void gadgebot_glow_update_us(void *a) {
    struct GadgebotGlowRecord *a0 = a;
    struct GadgebotGlowRecord2 *p = a0->pvar;
    GadgebotGlowColours c;
    f32 w;
    u16 *q;
    struct Moby *e;

    if (a0->in_view == 0) {
        return;
    }
    switch (a0->state) {
    case 1:
    case 7:
        c.a = D_L19_001DCC30_003336C8[0];
        c.b = D_L19_001DCC30_003336C8[1];
        w = D_L19_001DCC70_003336C8 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
        break;
    case 8:
        c.a = D_L19_001DCC38_003336C8[0];
        c.b = D_L19_001DCC38_003336C8[1];
        w = gadgebot_mode8_glow_pulse_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
        break;
    case 2:
        c.a = D_L19_001DCC38_003336C8[0];
        c.b = D_L19_001DCC38_003336C8[1];
        w = gadgebot_command_glow_pulse_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
        break;
    case 3:
        c.a = D_L19_001DCC50_003336C8[0];
        c.b = D_L19_001DCC50_003336C8[1];
        w = gadgebot_command_glow_pulse_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
        break;
    case 4:
        c.a = D_L19_001DCC60_003336C8[0];
        c.b = D_L19_001DCC60_003336C8[1];
        w = gadgebot_command_glow_pulse_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
        break;
    case 5:
        c.a = gadgebot_lift_glow_colours_us[0];
        c.b = gadgebot_lift_glow_colours_us[1];
        w = gadgebot_command_glow_pulse_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
        break;
    case 6:
        c.a = gadgebot_device_glow_colours_us[0];
        c.b = gadgebot_device_glow_colours_us[1];
        w = gadgebot_command_glow_pulse_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
        break;
    case 0:
    default:
        c.a = D_L19_001DCC28_003336C8[0];
        c.b = D_L19_001DCC28_003336C8[1];
        w = gadgebot_idle_glow_pulse_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
        break;
    }
    p->angle = angle_add_us(p->angle, w);
    a0->color = colour_lerp_us(c.a, c.b, fast_sin_us(p->angle) * 0.5f + 0.5f);
    if (p->unk_368 != D_L19_001DF240_003336C8) {
        for (q = D_L19_0021C260_003336C8[a0->group];
             a0->group != 0xFF && a0->group <= D_L19_001DF758_003336C8 && q != 0 &&
             ((s16)q[-1] >= 0 || q == D_L19_0021C260_003336C8[a0->group]);
             q++) {
            e = (struct Moby *)(D_L19_001DF71C_003336C8 + ((*q & 0x7FFF) << 8));
            if (e == 0)
                break;
            ((GadgebotGlowUpdateVars *)e->pvar)->unk_368 = D_L19_001DF240_003336C8;
        }
        draw_callback2_add(gadgebot_group_glow_draw, a0);
    }
}
/* localdecomp:end func_L19_003336C8 */
