#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"

/* localdecomp:start func_L01_004A9E58 */
#include "vu0.h"
typedef struct {
    u8 pad00[0x10];
    vu0_v4 v10;
    u8 f20;
    u8 pad21[0x9F];
    u8 mC0[0x40];
} SoundOwnerMoby;
typedef struct {
    u8 pad00[0x18];
    u8 f18;
    u8 f19;
    s16 f1A;
    s32 f1C;
} SoundDef;
typedef struct {
    u32 handle;
    SoundDef *info;
    u8 pad08[4];
    s16 vol;
    u8 pad0E[2];
    u8 state;
    u8 pad11[2];
    u8 f13;
    s32 f14;
    s32 f18;
    SoundOwnerMoby *owner;
    vu0_v4 pos;
    vu0_v4 local_offset;
    s32 f40;
    u8 pad44[8];
    s32 f4C;
    u8 pad50[8];
    u32 flags;
    u8 pad5C[0x24];
} SoundSlot;
typedef struct {
    s32 group_volume[6];
    u8 pad18[0x28];
    u8 reverb_type;
    u8 reverb_delay;
    u8 reverb_feedback;
    u8 reverb_dirty;
    s32 f44;
    u8 pad48[0x48];
    s32 bank_handles[9];
    s32 reverb_depth;
    u8 padB8[8];
    SoundSlot ent[52];
    u8 pad1AC0[0x60];
    s32 volume_dirty;
} SoundSystemState;
extern u8 sound_slots_base[];
extern s32 split_screen_extra_views;
__asm__(".extern D_L01_001D6698, 16");
extern s32 underwater_loop_sound_on[];
extern u8 camera_transform[];
extern s32 sound_volume_reserve;
__asm__(".extern D_L01_001D52E4, 16");
extern s32 game_mode_current;
extern s32 snd_Pump(void);
extern void sound_group_volumes_rebuild(void);
extern void snd_queue_command_50(s32, s32, s32, s32, s32);
extern void snd_queue_command_10(s32, s32, s32, s32);
extern void snd_queue_command_09(s32, s32);
extern void fill_words(void *, s32, s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 sound_volume_at(void *, void *, void *, void *);
extern s32 sound_pan(void *, void *);
extern void snd_queue_command_15(s32);
extern void snd_queue_command_19(s32, void *, void *);
extern void snd_queue_command_21(s32, s32, s32, s32, s32, s32, void *, void *);
extern void snd_queue_command_11(s32, s32, s32, s32, s32, s32, void *, void *);
extern void voice_update_callback(s32, long);
extern void sound_slot_start_callback(s32, long);
extern void stream_update(void);
extern void func_0013CA28(void);
extern void func_0013CA20(void);

static __inline__ void track_004A9E58(vu0_v4 *vel, vu0_v4 *cur, vu0_v4 *prev) {
    vec_sub_ab(vel, cur, prev);
    *prev = *cur;
}

/* The per-frame sound update: applies pending reverb and group volume changes, moves and
   attenuates every active sound slot for each listener view, then starts, updates or stops the
   voices. Returns 0. */
s32 sound_update(void) {
    s32 *listener_volumes[4];
    vu0_v4 movement;
    f32 zero;
    s32 listener_count;
    s32 dim;
    s32 i;
    s32 ja, jb, jc, jd, je;
    u8 *p;
    u32 *actions;

    listener_count = split_screen_extra_views + 1;
    dim = underwater_loop_sound_on[0];
    snd_Pump();
    zero = 0.0f;
    sound_group_volumes_rebuild();
    if (((SoundSystemState *)sound_slots_base)->reverb_dirty & 8) {
        snd_queue_command_50(2, 0, 0, 0, 0);
    } else if (((SoundSystemState *)sound_slots_base)->reverb_dirty & 0x13) {
        snd_queue_command_50(2, ((SoundSystemState *)sound_slots_base)->reverb_type, ((SoundSystemState *)sound_slots_base)->reverb_depth, ((SoundSystemState *)sound_slots_base)->reverb_delay, ((SoundSystemState *)sound_slots_base)->reverb_feedback);
    } else if (((SoundSystemState *)sound_slots_base)->reverb_dirty & 4) {
        snd_queue_command_10(2, ((SoundSystemState *)sound_slots_base)->reverb_depth, 0xC, 3);
    }
    ((SoundSystemState *)sound_slots_base)->reverb_dirty = 0;
    if (((SoundSystemState *)sound_slots_base)->volume_dirty & 2) {
        s32 v = ((SoundSystemState *)sound_slots_base)->group_volume[1];
        if (dim) {
            v = v * 3 / 5;
        }
        ((SoundSystemState *)sound_slots_base)->group_volume[1] = v;
        snd_queue_command_09(1, v);
    }
    if (((SoundSystemState *)sound_slots_base)->volume_dirty & 1) {
        snd_queue_command_09(0, ((SoundSystemState *)sound_slots_base)->group_volume[0]);
    }
    if (((SoundSystemState *)sound_slots_base)->volume_dirty & 8) {
        snd_queue_command_09(3, ((SoundSystemState *)sound_slots_base)->group_volume[3]);
    }
    if (((SoundSystemState *)sound_slots_base)->volume_dirty & 0x10) {
        snd_queue_command_09(4, ((SoundSystemState *)sound_slots_base)->group_volume[4]);
    }
    if (((SoundSystemState *)sound_slots_base)->volume_dirty & 4) {
        snd_queue_command_09(2, ((SoundSystemState *)sound_slots_base)->group_volume[2]);
        snd_queue_command_09(6, ((SoundSystemState *)sound_slots_base)->group_volume[2]);
    }
    if (((SoundSystemState *)sound_slots_base)->volume_dirty & 0x20) {
        snd_queue_command_09(5, ((SoundSystemState *)sound_slots_base)->group_volume[5]);
    }

    actions = (u32 *)0x70000000;
    p = (u8 *)0x70000000 + 0xD0;
    for (ja = 0; ja < listener_count; ja++) {
        listener_volumes[ja] = (s32 *)p;
        p += 0xD0;
    }
    fill_words((void *)0x70000000, 0, p - (u8 *)0x70000000);

    for (i = 0; i < 52; i++) {
        SoundOwnerMoby *obj;
        s32 owner_gone;
        s32 mode;

        if (((SoundSystemState *)sound_slots_base)->ent[i].state != 7) {
            if (((SoundSystemState *)sound_slots_base)->ent[i].handle == 0) {
                continue;
            }
            if (((SoundSystemState *)sound_slots_base)->ent[i].handle == 0xFFFFFFFF) {
                continue;
            }
        }
        obj = ((SoundSystemState *)sound_slots_base)->ent[i].owner;
        owner_gone = 0;
        if (obj != 0) {
            u8 st = obj->f20;
            if (st == 0xFE) {
                goto is_dead;
            }
            if (st == 0xFD) {
            is_dead:
                owner_gone = 1;
            }
        }
        if (owner_gone) {
            ((SoundSystemState *)sound_slots_base)->ent[i].owner = 0;
        }
        if (((SoundSystemState *)sound_slots_base)->ent[i].state == 4 || (((SoundSystemState *)sound_slots_base)->ent[i].state != 6 && owner_gone && ((SoundSystemState *)sound_slots_base)->ent[i].info->f18 != 0)) {
            actions[i] = 0x20;
            continue;
        }
        mode = game_mode_current;
        if (mode != 0 && mode != 2 && mode != 6 && ((SoundSystemState *)sound_slots_base)->ent[i].state != 7) {
            actions[i] = 0x10;
            continue;
        }
        {
            if (((SoundSystemState *)sound_slots_base)->ent[i].owner != 0 && !(((SoundSystemState *)sound_slots_base)->ent[i].flags & 8)) {
                if (((SoundSystemState *)sound_slots_base)->ent[i].flags & 0x40) {
                    vu0_v4 tmp;
                    vec_rotate_by_matrix(&tmp, &((SoundSystemState *)sound_slots_base)->ent[i].local_offset, obj->mC0);
                    vec_add_ba(&tmp, &tmp, &obj->v10);
                    track_004A9E58(&movement, &tmp, &((SoundSystemState *)sound_slots_base)->ent[i].pos);
                } else {
                    ((SoundSystemState *)sound_slots_base)->ent[i].pos.z -= 1.0f;
                    track_004A9E58(&movement, &((SoundSystemState *)sound_slots_base)->ent[i].owner->v10, &((SoundSystemState *)sound_slots_base)->ent[i].pos);
                    ((SoundSystemState *)sound_slots_base)->ent[i].pos.z += 1.0f;
                }
            } else {
                qzero(&movement);
            }
        }
        {
            s32 share[4];
            if (!(((SoundSystemState *)sound_slots_base)->ent[i].flags & 0x10)) {
                for (jb = 0; jb < listener_count; jb++) {
                    share[jb] = sound_volume_at(&((SoundSystemState *)sound_slots_base)->ent[i], &((SoundSystemState *)sound_slots_base)->ent[i].pos, camera_transform + jb * 0x460, (void *)1);
                    listener_volumes[jb][i] = share[jb] * ((SoundSystemState *)sound_slots_base)->ent[i].vol / 1024;
                }
                if (!(((SoundSystemState *)sound_slots_base)->ent[i].info->f19 & 2)) {
                    actions[i] |= 8;
                }
            } else {
                for (jc = 0; jc < listener_count; jc++) {
                    share[jc] = 0x400;
                    listener_volumes[jc][i] = ((SoundSystemState *)sound_slots_base)->ent[i].vol;
                }
            }
            if (dim && !(((SoundSystemState *)sound_slots_base)->ent[i].info->f19 & 4) && zero < ((SoundSystemState *)sound_slots_base)->ent[i].pos.z) {
                for (jd = 0; jd < listener_count; jd++) {
                    listener_volumes[jd][i] /= 2;
                }
            }
            actions[i] |= 1;
            {
                s32 audibility_total = 0;
                s32 volume_total = 0;
                for (je = 0; je < listener_count; je++) {
                    audibility_total += share[je];
                    volume_total += listener_volumes[je][i];
                }
                audibility_total = audibility_total < 0x400 - sound_volume_reserve ? audibility_total : 0x400 - sound_volume_reserve;
                volume_total = volume_total < 0x400 - sound_volume_reserve ? volume_total : 0x400 - sound_volume_reserve;
                if (audibility_total < 0x20 && volume_total < 0x20 && (((SoundSystemState *)sound_slots_base)->ent[i].flags & 4)) {
                    actions[i] = 0x20;
                }
            }
        }
    }

    for (i = 0; i < 52; i++) {
        u32 f;
        u32 h;
        if (actions[i] == 0) {
            continue;
        }
        h = ((SoundSystemState *)sound_slots_base)->ent[i].handle;
        ((SoundSystemState *)sound_slots_base)->ent[i].handle = 0xFFFFFFFF;
        f = actions[i];
        if (f & 0x20) {
            if (((SoundSystemState *)sound_slots_base)->ent[i].state == 7) {
                ((SoundSystemState *)sound_slots_base)->ent[i].owner = 0;
                ((SoundSystemState *)sound_slots_base)->ent[i].f40 = 0;
                ((SoundSystemState *)sound_slots_base)->ent[i].state = 0;
                continue;
            }
            snd_queue_command_15(h);
            ((SoundSystemState *)sound_slots_base)->ent[i].state = 6;
            snd_queue_command_19(h, voice_update_callback, &((SoundSystemState *)sound_slots_base)->ent[i]);
            ((SoundSystemState *)sound_slots_base)->ent[i].f4C = ((SoundSystemState *)sound_slots_base)->ent[i].f13;
        } else if (f & 0x10) {
            snd_queue_command_19(h, voice_update_callback, &((SoundSystemState *)sound_slots_base)->ent[i]);
            ((SoundSystemState *)sound_slots_base)->ent[i].f4C = ((SoundSystemState *)sound_slots_base)->ent[i].f13;
        } else {
            s32 f14 = ((SoundSystemState *)sound_slots_base)->ent[i].f14;
            s32 mode = f14 ? 0x11 : 1;
            s32 f18 = ((SoundSystemState *)sound_slots_base)->ent[i].f18;
            s32 pan = 0;
            s32 aux = 0;
            s32 sum;
            s32 k;
            SoundDef *info;
            if (f18) {
                aux = f18;
                mode |= 8;
            }
            if (f & 2) {
                mode |= 6;
                pan = sound_pan(&((SoundSystemState *)sound_slots_base)->ent[i], &((SoundSystemState *)sound_slots_base)->ent[i].pos);
            }
            sum = 0;
            for (k = 0; k < listener_count; k++) {
                sum += listener_volumes[k][i];
            }
            sum = sum < 0x400 - sound_volume_reserve ? sum : 0x400 - sound_volume_reserve;
            if (((SoundSystemState *)sound_slots_base)->ent[i].state != 7) {
                snd_queue_command_21(h, mode, sum, pan, aux, f14, voice_update_callback, &((SoundSystemState *)sound_slots_base)->ent[i]);
                ((SoundSystemState *)sound_slots_base)->ent[i].f4C = ((SoundSystemState *)sound_slots_base)->ent[i].f13;
            } else {
                info = ((SoundSystemState *)sound_slots_base)->ent[i].info;
                if (info == 0 || ((SoundSystemState *)sound_slots_base)->bank_handles[info->f1C] == -1 || ((SoundSystemState *)sound_slots_base)->bank_handles[info->f1C] == 0) {
                    ((SoundSystemState *)sound_slots_base)->ent[i].owner = 0;
                    ((SoundSystemState *)sound_slots_base)->ent[i].f40 = 0;
                    ((SoundSystemState *)sound_slots_base)->ent[i].state = 0;
                } else {
                    ((SoundSystemState *)sound_slots_base)->ent[i].state = 1;
                    snd_queue_command_11(((SoundSystemState *)sound_slots_base)->bank_handles[info->f1C], info->f1A, sum, pan, aux, f14, sound_slot_start_callback, &((SoundSystemState *)sound_slots_base)->ent[i]);
                }
            }
        }
    }
    stream_update();
    func_0013CA28();
    snd_Pump();
    func_0013CA20();
    ((SoundSystemState *)sound_slots_base)->f44 = 0;
    return 0;
}
/* localdecomp:end func_L01_004A9E58 */

/* localdecomp:start func_L01_004AA710 */
extern u8 sound_slots_base[];

/* Returns 1 if `slot` belongs to `owner` and is in state 1, 2 or 7 (starting, playing or waiting
   to start), otherwise 0. */
int sound_slot_active_for_moby(int owner, int slot)
{
    if (slot >= 0) {
        u8 *slot_base = sound_slots_base + slot * 128;
        if (*(int *)(slot_base + 220) == owner) {
            u8 state = slot_base[208];
            if ((u32)(state - 1) < 2 || state == 7) {
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L01_004AA710 */

/* localdecomp:start func_L01_004AA760 */
typedef struct {
    u8 pad0[10];
    s16 f10;
    u8 pad12[16];
    s32 f28;
    u8 pad32[96];
} Ent_004A6D70;

extern Ent_004A6D70 sound_slots[];
extern void sound_stop(s32);

/* Stops every sound slot playing sound `sound_index`; a nonzero `owner` limits this to slots
   owned by that object. */
void class_sounds_stop(s32 sound_index, s32 owner)
{
    Ent_004A6D70 *slot;
    s32 i;

    slot = sound_slots;
    for (i = 0; i < 52; i++, slot++) {
        if ((owner == 0 || owner == slot->f28) && sound_index == slot->f10) {
            sound_stop(i);
        }
    }
}
/* localdecomp:end func_L01_004AA760 */

/* localdecomp:start func_L01_004AA7E8 */
extern Ent_004A6D70 sound_slots[];
typedef struct {
    u8 pad0[28];
    u8 *owner;
    u8 pad20[56];
    s32 flags;
    u8 pad5C[36];
} Entry_004A6DF8;

extern void sound_stop(s32);

/* Stops the sound slots owned by `owner`, or only those with flag 4 set when `flagged_only` is
   nonzero, then writes 0xFF to the object's byte at +0x6D. */
void moby_sounds_stop(u8 *owner, s32 flagged_only)
{
    s32 i;
    Entry_004A6DF8 *slot;

    if (owner == 0) {
        return;
    }
    slot = ((Entry_004A6DF8 *)&sound_slots);
    for (i = 0; i < 52; i++, slot++) {
        if (owner == slot->owner) {
            if (flagged_only == 0 || (slot->flags & 4)) {
                sound_stop(i);
            }
        }
    }
    owner[109] = 255;
}
/* localdecomp:end func_L01_004AA7E8 */
