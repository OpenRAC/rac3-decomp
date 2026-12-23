#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0063A030 */
extern void moby_play_sound_mp(s32, s32, s32);

/* Plays a sound on the multiplayer hero's moby with the given flags. */
void hero_play_sound_mp(u8 *ratchet, s32 sound, s32 flags) {
    moby_play_sound_mp(sound, flags, *(s32 *)(ratchet + 9508));
}
/* localdecomp:end func_L39_0063A030 */

/* localdecomp:start func_L39_0063A058 */
extern void moby_play_sound_mp(s32, s32, s32);
typedef struct {
    u8 pad0[0xD0];
    u8 bD0;
    u8 padD1[0xB];
    s32 wDC;
} S_637810_Ent;

typedef struct {
    u8 pad0[0x80];
} S_637810_Slot;

typedef struct {
    u8 pad0[0x2400];
    s32 handles[9];
    s32 keys[9];
} HeroLoopSounds;

extern S_637810_Slot mp_sound_block[];

/* Keeps looping sound slot loop of the hero playing on a moby: starts it unless the stored sound
   slot is still in use by that moby, and remembers the moby. */
void hero_loop_sound_mp(HeroLoopSounds *ratchet, s32 loop, s32 moby, s32 sound) {
    s32 handle = ratchet->handles[loop];
    if (handle != -1) {
        S_637810_Ent *slot = (S_637810_Ent *)&mp_sound_block[handle];
        if (slot->wDC == moby && slot->bD0 != 0) {
            goto done;
        }
    }
    ratchet->handles[loop] = ((s32 (*)(s32, s32, s32))moby_play_sound_mp)(sound, 4, moby);
done:
    ratchet->keys[loop] = moby;
}
/* localdecomp:end func_L39_0063A058 */

/* localdecomp:start func_L39_0063A0F0 */
extern void sound_stop_mp(s32);

/* Stops all nine of the hero's looping sounds: each is stopped if its sound slot still belongs
   to the remembered moby (or the hero's own), and its handle cleared. */
void hero_loop_sounds_stop_mp(HeroLoopSounds *ratchet) {
    s32 loop;
    for (loop = 0; loop < 9; loop++) {
        if (ratchet->keys[loop] != 0) {
            if (ratchet->handles[loop] != -1) {
                S_637810_Ent *slot = (S_637810_Ent *)&mp_sound_block[ratchet->handles[loop]];
                if (slot->wDC == ratchet->keys[loop] && slot->bD0 != 0) {
                    sound_stop_mp(ratchet->handles[loop]);
                }
            }
            ratchet->handles[loop] = -1;
        } else {
            if (ratchet->handles[loop] != -1) {
                S_637810_Ent *slot = (S_637810_Ent *)&mp_sound_block[ratchet->handles[loop]];
                if (slot->wDC == *(s32 *)((u8 *)ratchet + 0x2524) && slot->bD0 != 0) {
                    sound_stop_mp(ratchet->handles[loop]);
                }
            }
            ratchet->handles[loop] = -1;
        }
    }
}
/* localdecomp:end func_L39_0063A0F0 */

/* localdecomp:start func_L39_0063A1E8 */
typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
} Type1;
/* from rac4-decomp's func_0051FD70 */
void hero_queue_sound_mp(char *ratchet, s32 sound, s32 delay, s32 flags)
{
    Type1 *slot = (Type1 *)(ratchet + 0x23F0);
    s32 i = 0;
    do {
        i++;
        if (!slot->f0) {
            slot->f0 = 1;
            slot->f6 = flags;
            slot->f4 = delay;
            slot->f2 = sound;
            return;
        }
        slot++;
    } while (i < 2);
}
/* localdecomp:end func_L39_0063A1E8 */

/* localdecomp:start func_L39_0063A230 */
extern void hero_footstep_sound_mp(u8 *p, s32 a, s32 b, s32 en, s32 t);
extern void hero_play_sound_mp(u8 *a0, s32 a1, s32 a2);
typedef struct {
    s16 active;
    s16 type;
    s16 timer;
    s16 arg;
} HeroQueuedSound;

typedef struct {
    u8 pad0[891];
    u8 b891;
    u8 pad1[9200 - 892];
    HeroQueuedSound slots[2];
} HeroSoundQueueView;

extern s32 timer_tick_short(s16 *timer);

/* Ticks the two queued sounds and plays each when its delay runs out; sound 0x1C plays a
   footstep (`hero_footstep_sound_mp`) instead. */
void hero_queued_sounds_update_mp(HeroSoundQueueView *ratchet) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (timer_tick_short(&ratchet->slots[i].timer) == 2) {
            ratchet->slots[i].active = 0;
            if (ratchet->slots[i].type == 28) {
                ((void (*)(HeroSoundQueueView *ratchet, s32 a, s32 b, s32 c, s32 d))hero_footstep_sound_mp)(ratchet, ratchet->b891, 1, 1, 50);
            } else {
                ((void (*)(HeroSoundQueueView *ratchet, s32 type, s32 arg))hero_play_sound_mp)(ratchet, ratchet->slots[i].type, ratchet->slots[i].arg);
            }
        }
    }
}
/* localdecomp:end func_L39_0063A230 */

/* localdecomp:start func_L39_0063A2E8 */
/* Plays a footstep for one foot and queues another 6 frames later, probably the landing sound. */
void hero_landing_sound_mp(u8 *ratchet) {
    hero_footstep_sound_mp(ratchet, ratchet[0x37B], 0, 1, 50);
    hero_queue_sound_mp((char *)ratchet, 0x1C, 6, 0);
}
/* localdecomp:end func_L39_0063A2E8 */

/* localdecomp:start func_L39_0063A330 */
extern void moby_play_sound_mp(s32, s32, s32);

/* Plays a sound on the hero's moby chosen by that moby's class (+0xAA), probably a per-skin
   sound; unlisted classes get sound 0x13. */
void hero_play_skin_sound_mp(u8 *ratchet) {
    s32 sound;

    switch (*(s16 *)(*(u8 **)(ratchet + 0x2524) + 0xAA)) {
    case 0x1E69:
        sound = 0x1B;
        break;
    case 0x18CB:
    case 0x1ADC:
    case 0x1CFD:
    case 0x1E59:
    case 0x1E7A:
        sound = 0x1C;
        break;
    case 0x1CFB:
    case 0x1CFC:
        sound = 0x1D;
        break;
    case 0x1E68:
        sound = 0x1E;
        break;
    case 0x1E07:
        sound = 0x1F;
        break;
    case 0x16DB:
        sound = 0x20;
        break;
    case 0x18CD:
    case 0x1CFE:
    case 0x1E4C:
    case 0x1E4D:
    case 0x1E83:
        sound = 0x21;
        break;
    case 0x1E65:
        sound = 0x22;
        break;
    case 0x18CC:
        sound = 0x23;
        break;
    case 0x18CF:
        sound = 0x24;
        break;
    case 0x171C:
    default:
        sound = 0x13;
        break;
    }
    moby_play_sound_mp(sound, 0, *(s32 *)(ratchet + 0x2524));
}
/* localdecomp:end func_L39_0063A330 */

/* localdecomp:start func_L39_0063A4E0 */
extern void sound_play_variant_mp(s32, s32, s32, s32, s32, s32);
/* If enabled, starts a footstep sound (`sound_play_variant_mp`) on the hero's moby for the given
   surface and foot, with volume in thirtieths; the worn item 14 (+0x4C8) selects a variant. */
void hero_footstep_sound_mp(u8 *ratchet, s32 surface, s32 foot, s32 enabled, s32 volume) {
    s32 boots;
    if (enabled) {
        boots = 0;
        if (*(s32 *)(ratchet + 0x4A0)) {
            boots = *(s32 *)(ratchet + 0x4C8) == 14;
        }
        volume = (volume << 10) / 30;
        sound_play_variant_mp(surface, foot, boots, 0, *(s32 *)(ratchet + 0x2524), volume);
    }
}
/* localdecomp:end func_L39_0063A4E0 */

/* localdecomp:start func_L39_0063A540 */
typedef union ProtectedValueBuf {
    u8 b[8];
    u32 w[2];
} ProtectedValueBuf;

extern u8 hero_value_decode_table[];
extern s32 hero_anim_passed_frame_mp(void *, f32);
extern void hero_footstep_sound_mp(u8 *p, s32 a, s32 b, s32 en, s32 t);

/* Reads the protected state word whose one-byte handle is given (0 for an empty handle). */
static __inline__ s32 get_state_0063A540(u8 *handle) {
    ProtectedValueBuf buf;
    u8 *dst;
    s32 m;
    s32 k;
    s32 n;
    s32 i;
    long t;

    t = *handle;
    if (t == 0) {
        return 0;
    }
    n = *handle;
    m = n + 1;
    k = ((s32)handle - n) & 7;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)handle;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* Plays the multiplayer hero's footsteps: in state type 1, fires a footstep on each foot's frame
   of the walking animations (sequences 3, 4 and 20), plus one at frame 18 of state 2. */
void hero_footsteps_update_mp(u8 *ratchet) {
    s32 surface;

    if ((get_state_0063A540(ratchet + 0x19E6) ^ 1) != 0) {
        return;
    }
    if ((get_state_0063A540(ratchet + 0x19E4) ^ 2) == 0 && *(s32 *)(ratchet + 0x2F0) < 12) {
        return;
    }
    surface = ratchet[0x37B];
    if ((get_state_0063A540(ratchet + 0x19E4) ^ 2) == 0 && *(s32 *)(ratchet + 0x2F0) == 18) {
        hero_footstep_sound_mp(ratchet, surface, 0, 1, 30);
    }
    switch (*(u8 *)(*(u8 **)(ratchet + 0x2524) + 0x43)) {
    case 3:
        if (*(s32 *)(ratchet + 0x61C) != 0) {
            return;
        }
        if (hero_anim_passed_frame_mp(ratchet, 49.5f)) {
            hero_footstep_sound_mp(ratchet, surface, 0, 1, 30);
        }
        if (hero_anim_passed_frame_mp(ratchet, 17.0f)) {
            hero_footstep_sound_mp(ratchet, surface, 1, 1, 30);
        }
        break;
    case 4:
        if (*(s32 *)(ratchet + 0x61C) != 0) {
            return;
        }
        if (hero_anim_passed_frame_mp(ratchet, 12.5f)) {
            hero_footstep_sound_mp(ratchet, surface, 0, 1, 30);
        }
        if (hero_anim_passed_frame_mp(ratchet, 1.0f)) {
            hero_footstep_sound_mp(ratchet, surface, 1, 1, 30);
        }
        break;
    case 20:
        if (*(s32 *)(ratchet + 0x61C) != 0) {
            return;
        }
        if (hero_anim_passed_frame_mp(ratchet, 8.0f)) {
            hero_footstep_sound_mp(ratchet, surface, 0, 1, 30);
        }
        if (hero_anim_passed_frame_mp(ratchet, 21.0f)) {
            hero_footstep_sound_mp(ratchet, surface, 1, 1, 30);
        }
        break;
    }
}
/* localdecomp:end func_L39_0063A540 */
