#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/*
 * NTSC-U version of `ranger_bot_init_state`. Constants changed from PAL to NTSC-U: 0.0004 ->
 * 0.000277778; 0.02 -> 0.0166667; 0.00392 -> 0.00272222; 0.04 -> 0.0333333; 0.0100531 ->
 * 0.00698132; 0.251327 -> 0.20944.
 */

/* localdecomp:start func_L40_003F0EE0 */
extern f32 ranger_bot_walk_accel_us;
extern f32 ranger_bot_walk_top_speed_us;
__asm__(".extern D_L40_00246F70, 4");
__asm__(".extern D_L40_00246F74, 4");
extern s32 moby_get_colour_packed(void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_if_changed(u8 *, s32);


/* Initialises a walker moby's vars: stores its position, sets default speeds, sizes, colours and
 * angles, and installs the walker parameters. */
s32 ranger_bot_init_state_us(struct Moby *o) {
    struct SquadVars *v = o->pvar;

    v->position3 = o->position;
    v->unk_294 = 0;
    v->unk_298 = moby_get_colour_packed(o);
    v->unk_170 = 0x1C;
    v->unk_1A8 = 3;
    v->unk_190 = 0.5f;
    v->unk_194 = 0.5f;
    v->unk_19C = 0.15f;
    v->unk_1D7 = 1;
    v->unk_1DC = -1;
    if (v->damage.max_health == 0) {
        v->damage.max_health = 5;
        v->damage.health = 5.0f;
    }
    v->damage.life_state = 1;
    v->damage.aim_height = 0.2f;
    v->rotation2_z = o->rotation.z;
    v->unk_167 = 0x80;
    v->unk_168 = 0;
    v->unk_169 = 0;
    v->unk_70 = 0.6f;
    v->unk_74 = 0.3f;
    v->unk_78 = 1.0f;
    v->unk_7C = 1.0f;
    v->unk_80 = DEG_TO_RAD(80.0f);
    v->unk_A0 = DEG_TO_RAD(20.0f);
    v->unk_9C = 0.00272222236f;
    v->unk_A4 = 0.0333333351f;
    v->unk_AC = -1;
    v->unk_16C = 4;
    v->unk_16E = 0xF;
    walker_set_params(o, ranger_bot_walk_accel_us * 0.000277777785f, ranger_bot_walk_top_speed_us * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    o->update_dist = 0xFF;
    o->draw_dist = 0xFF;
    v->unk_288 = 0;
    v->unk_284 = 0x10001;
    moby_set_state(o, 1, 0);
    ((void (*)(u8 *, s32, s32, s32))moby_anim_blend_if_changed)(o, 0, 0, 0);
    return 0;
}
/* localdecomp:end func_L40_003F0EE0 */
