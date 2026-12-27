#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"
#include "structs/hero_types.h"

/*
 * NTSC-U version of `hero_footsteps_update_mp` in src/levels/shared/hero/hero_play_sound_mp.c:
 * timer thresholds 12 -> 15 and 18 -> 22.
 */
/* localdecomp:start func_L39_00637CF8 */

extern u8 hero_value_decode_table_us[];
extern s32 hero_anim_passed_frame_mp(void *, f32);
extern void hero_footstep_sound_mp(struct HeroFootstepsRecord *p, s32 a, s32 b, s32 en, s32 t);

typedef struct {
    /* 0x0000 */ u8 pad_00[0x43];
    /* 0x0043 */ u8 unk_43;
    /* 0x0044 */ u8 pad_44[0x24E0];
    /* 0x2524 */ u8 *unk_2524;
} HeroFootstepsUpdateMpData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x43];
    /* 0x43 */ u8 state;
} HeroFootstepsUpdateMpDataUnk2524;



/* reads an obfuscated 32-bit state stored as an index byte at q */
static __inline__ s32 get_state_00637CF8(u8 *q) {
    ProtectedValueBuf buf;
    u8 *b;
    s32 m;
    s32 k;
    s32 n;
    s32 i;
    long t;

    t = *q;
    if (t == 0) {
        return 0;
    }
    n = *q;
    m = n + 1;
    k = ((s32)q - n) & 7;
    b = buf.b;
    for (i = 0; i < 40; i += 5) {
        *b++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)q;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* Plays the multiplayer hero's footsteps: in state type 1, fires a footstep on each foot's frame
   of the walking animations (sequences 3, 4 and 20), plus one at frame 22 of state 2. */
void hero_footsteps_update_mp_us(struct HeroFootstepsRecord *o) {
    s32 id;

    if ((get_state_00637CF8(o->state_type) ^ 1) != 0) {
        return;
    }
    if ((get_state_00637CF8(o->unk_19E4) ^ 2) == 0 && o->state_timer < 15) {
        return;
    }
    id = o->ground_sound_class;
    if ((get_state_00637CF8(o->unk_19E4) ^ 2) == 0 && o->state_timer == 22) {
        hero_footstep_sound_mp(o, id, 0, 1, 30);
    }
    switch (((HeroFootstepsUpdateMpDataUnk2524 *)((HeroFootstepsUpdateMpData *)o)->unk_2524)->state) {
    case 3:
        if (o->anim_changing != 0) {
            return;
        }
        if (hero_anim_passed_frame_mp(o, 49.5f)) {
            hero_footstep_sound_mp(o, id, 0, 1, 30);
        }
        if (hero_anim_passed_frame_mp(o, 17.0f)) {
            hero_footstep_sound_mp(o, id, 1, 1, 30);
        }
        break;
    case 4:
        if (o->anim_changing != 0) {
            return;
        }
        if (hero_anim_passed_frame_mp(o, 12.5f)) {
            hero_footstep_sound_mp(o, id, 0, 1, 30);
        }
        if (hero_anim_passed_frame_mp(o, 1.0f)) {
            hero_footstep_sound_mp(o, id, 1, 1, 30);
        }
        break;
    case 20:
        if (o->anim_changing != 0) {
            return;
        }
        if (hero_anim_passed_frame_mp(o, 8.0f)) {
            hero_footstep_sound_mp(o, id, 0, 1, 30);
        }
        if (hero_anim_passed_frame_mp(o, 21.0f)) {
            hero_footstep_sound_mp(o, id, 1, 1, 30);
        }
        break;
    }
}
/* localdecomp:end func_L39_00637CF8 */
