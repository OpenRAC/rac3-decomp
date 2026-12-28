#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

extern s32 museum_walker_init_us(void *);
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L24_00353F00 */
#include "vu0.h"
extern f32 raycast_down_height_us(void *, s32, void *, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 rand_below_us(s32);
extern void moby_sounds_stop(void *, s32);
__asm__(".extern D_L24_001DD558_00353F00, 4");
__asm__(".extern D_L24_001DD55C_00353F00, 4");
__asm__(".extern D_L24_001DD560_00353F00, 4");
__asm__(".extern D_L24_001DD564_00353F00, 4");
extern f32 D_L24_001DD558_00353F00;
extern f32 D_L24_001DD55C_00353F00;
extern f32 D_L24_001DD560_00353F00;
extern f32 D_L24_001DD564_00353F00;

/* Sets up the museum's walker: animation numbers, speeds and turn rates, each only once. */
s32 museum_walker_init_us(void *o) {
    struct Moby *obj = o;
    struct MuseumWalkerVars *s = obj->pvar;

    s->unk_1A8 = 3;
    s->unk_170 = 0x16;
    s->unk_176 = 0xE;
    s->unk_1D3 = 0x10;
    s->unk_1D2 = 0xB;
    s->unk_1DA = 3;
    s->unk_171 = 0xC;
    s->unk_172 = 0xC;
    s->unk_1CC = 0;
    s->unk_1CD = 0;
    s->unk_1D8 = 3;
    s->unk_1D9 = 3;
    s->unk_190 = 0.8f;
    s->unk_194 = 1.2f;
    s->unk_19C = 0.15f;
    s->unk_1D7 = 1;
    s->unk_1DB = 0xFF;
    s->unk_17C = 0.33333334f;
    s->unk_184 = 0.0069444445f;
    s->unk_180 = NTSC_FRAME_TIME;
    s->unk_188 = 0.009722223f;
    s->unk_18C = 0.0013888889f;
    s->unk_1A0 = 5.0f;
    s->unk_208 = 0.5f;
    if (s->unk_2E4 == 0) {
        s->unk_1A9 = 1;
    }
    if (s->unk_350 != -1) {
        s->unk_1DC = s->unk_350;
    }
    if (s->unk_2E4 == 0) {
        obj->position.z = raycast_down_height_us(&obj->position, 0, obj, 0.5f);
    }
    s->position = obj->position;
    if (s->unk_350 != -1) {
        s->unk_AC = s->unk_350;
    }
    s->unk_15C = 0.8f;
    s->unk_78 = 1.2f;
    s->unk_70 = 1.1f;
    s->unk_74 = 0.4f;
    s->unk_7C = 1.5f;
    s->unk_80 = DEG_TO_RAD(90.0f);
    s->unk_A0 = DEG_TO_RAD(14.0f);
    s->unk_9C = 0.083333336f;
    walker_set_params(obj, D_L24_001DD55C_00353F00 * 0.00027777778f, D_L24_001DD558_00353F00 * NTSC_FRAME_TIME, D_L24_001DD564_00353F00 * DEG_TO_RAD(1.0f) * 0.00027777778f, D_L24_001DD560_00353F00 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
    s->damage.look_distance = 0x14;
    s->damage.look_height = 0xE;
    if (s->damage.max_health == 0) {
        s->damage.max_health = 10;
        s->damage.health = 10.0f;
    }
    s->damage.aim_height = 1.2f;
    s->damage.hit_sound = 1;
    s->damage.life_state = 1;
    s->unk_2DC = 0;
    moby_set_state(obj, 1, 0);
    if (obj->cur_seq != 0) {
        moby_anim_blend_us(obj, 0, 0, 0);
    }
    if (s->unk_2F4 != -1) {
        if (obj->cur_seq != 4) {
            moby_anim_blend_us(obj, 4, 0, 0);
        }
        moby_set_state(obj, 2, -1);
    } else if (s->unk_2E4 == 0 && s->unk_338 == 0) {
        if (obj->cur_seq != 4) {
            moby_anim_blend_us(obj, 4, rand_below_us(3), rand_below_us(6));
        }
        moby_set_state(obj, 6, -1);
    }
    if (s->unk_2E4 != 0) {
        obj->mode_flags = (obj->mode_flags | 0x41) & 0xEFFF;
        obj->collision = 0;
        moby_sounds_stop(obj, 1);
        if (s->unk_2E4 != 0 && s->unk_2EC != -1) {
            moby_set_state(obj, 7, 5);
        }
    }
    return 0;
}
/* localdecomp:end func_L24_00353F00 */
