#include "common.h"
#include "version.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/audio/sound_bank_load_global.h"
#include "structs/frontbin_records.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/globals_audio.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/audio_types.h"
#include "structs/system_types.h"
#include "structs/pad.h"
#include "structs/stream.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 disc_read_start(s32, s32, s32);
extern void stream_update();
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void load_level_sound_bank(s32 a, s32 idx);
extern void disc_read_cancel(void);
extern void stream_stop_all(void);
extern s32 disc_read(s32, s32, s32);
extern s32 disc_read_blocking();
extern void sound_bank_load_global(void);
extern void sound_bank_load_entry(s32);
extern s32 disc_read_start_callback();
extern s32 disc_read();


/* localdecomp:start func_003A1158 */
extern s32 snd_init_streaming(s32, s32, s32, s32);
/* Calls `snd_init_streaming` with 7, 0xA000, 0 and 1, probably a sound system setup command. */
void sound_stream_setup_command(void) {
    snd_init_streaming(7, 0xA000, 0, 1);
}
/* localdecomp:end func_003A1158 */

/* localdecomp:start func_003A1180 */
/* Completion callback: stores value at the address carried in dest_addr. */
void sound_load_store_handle(s32 value, long dest_addr) {

    s32 *dest = (s32 *)(u32)dest_addr;
    if (dest != 0) {
        *dest = value;
    }
}
/* localdecomp:end func_003A1180 */

/* localdecomp:start func_003A1198 */
extern s32 sound_load_store_handle_003A1198();
extern void func_0013BAB8(s32, s32, void *, unsigned long, s32);
extern CommonBankToc disc_toc[];
extern struct SoundSlot sound_slots_base_003A1198[];
/* Starts loading a sound bank from its disc location in the table of contents, storing the
   handle in the sound state when done. */
void sound_bank_load_global(void) {
    sound_slots_base_003A1198[0].unk_90 = 0xFFFFFFFF;
    func_0013BAB8(disc_toc[0].unk_79B8 + disc_toc[0].unk_79A4, 0, &sound_load_store_handle_003A1198, (unsigned long) ((long) &sound_slots_base_003A1198[0].unk_90 << 0x20) >> 0x20, disc_toc[0].unk_79A4);
}
/* localdecomp:end func_003A1198 */

/* localdecomp:start func_003A11F0 */
extern struct SoundSlot sound_slots_base_003A11F0[];
extern void sound_load_store_handle();
extern void func_13BC30(s32, void *, unsigned long);
/* Starts loading a sound bank from a memory address into bank slot; the slot holds -1 until the
   load finishes. */
void load_level_sound_bank(s32 address, s32 slot) {
    struct SoundSlot *s = sound_slots_base_003A11F0;
    u32 *q = (u8 *)&s->unk_90;
    u32 *handle = q + slot;
    *handle = 0xFFFFFFFF;
    func_13BC30(address, sound_load_store_handle, (u32)handle);
}
/* localdecomp:end func_003A11F0 */

/* localdecomp:start func_003A1238 */
typedef struct {
    /* 0x00 */ u8 pad[0x90];
    /* 0x90 */ u32 a[1];
    /* 0x94 */ u32 b[1];
} SoundBankEntrySlots;
typedef struct {
    /* 0x00 */ s32 location;
    /* 0x04 */ s32 w;
} SoundBankDiscEntry;
typedef struct {
    /* 0x0000 */ u8 pad0[0x79A4 + DISC_TOC_SHIFT];
    /* 0x79A4 */ s32 unk_79A4;
    /* 0x79A8 */ u8 pad1[0x79E8 - 0x79A8];
    /* 0x79E8 */ SoundBankDiscEntry e[1];
} SoundBankDiscList;
extern SoundBankEntrySlots sound_slots_base_003A1238[];
extern SoundBankDiscList disc_toc_003A1238[];
extern void func_13BAB8(s32, s32, void *, unsigned long);
/* Starts loading entry index of the disc's sound bank list into bank slot index + 1, or clears
   the slot if the entry is empty. */
void sound_bank_load_entry(s32 index) {
    SoundBankDiscList *g = disc_toc_003A1238;
    s32 location = g->e[index].location;
    SoundBankEntrySlots *s;
    u32 *q;
    if (location) {
        s = sound_slots_base_003A1238;
        q = s->b;
        s->a[index + 1] = 0xFFFFFFFF;
        func_13BAB8(location + g->unk_79A4, 0, sound_load_store_handle, (u32)(q + index));
    } else {
        sound_slots_base_003A1238->a[index + 1] = 0;
    }
}
/* localdecomp:end func_003A1238 */

/* localdecomp:start func_003A12D0 */
extern struct StreamState stream_state_003A16D0;
extern void sound_stream_setup_command_003A12D0(void);
extern void disc_callback_install(void);

/* Resets the stream state, sets up sound and installs the disc read callback. */
void stream_state_init(void) {
    s32 minus_one = -1;
    stream_state_003A16D0.unk_40 = 0x20;
    stream_state_003A16D0.unk_41 = 0;
    stream_state_003A16D0.unk_42 = 0;
    stream_state_003A16D0.unk_43 = 0;
    stream_state_003A16D0.unk_44 = 0;
    stream_state_003A16D0.state = 0;
    stream_state_003A16D0.unk_6C = 0;
    stream_state_003A16D0.unk_76 = 0;
    stream_state_003A16D0.unk_BC = 0;
    stream_state_003A16D0.unk_C6 = 0;
    stream_state_003A16D0.voice_request = minus_one;
    stream_state_003A16D0.queued_track = minus_one;
    sound_stream_setup_command_003A12D0();
    disc_callback_install();
}
/* localdecomp:end func_003A12D0 */

/* localdecomp:start func_003A1330 */
extern void CdSetReadCallback(void (*)());
extern void disc_read_done_callback();
 
/* Installs the disc drive's completion callback. */
void disc_callback_install(void) {
    CdSetReadCallback(disc_read_done_callback);
}
/* localdecomp:end func_003A1330 */

/* localdecomp:start func_003A1350 */
/* Sets *group to 6 for sound ids of 6000 and up and to 2 otherwise, probably the volume group to
   play them in. */
void stream_sound_group(s32 sound_id, s32 *group) {
    if (sound_id >= 0x1770) {
        *group = 6;
    } else {
        *group = 2;
    }
}
/* localdecomp:end func_003A1350 */

/* localdecomp:start func_003A1370 */
extern BankLoadStoreCallbackView disc_toc_003A1370;
extern StreamLanguageSectors cutscene_stream_sectors[];
extern StreamLanguageSectors D_169E60[];
extern StreamLanguageSectors D_169E64[];
extern StreamLanguageSectors cutscene_stream_second_sectors[];
extern struct GameSettings game_settings;


typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0x4];
} CutsceneStreamSectorEntry;


/* Looks up the disc location of streamed sound id in the table of contents, chosen by id range
   (one range per thousand) and in some ranges by language. Stores 0 when there is none; some ids
   also have a second file, returned in out2. */
void stream_sound_locate(s32 id, s32 *location, s32 *second_location) {
    *location = 0;
    *second_location = 0;
    if (id >= 7000) {
        s32 v;
        s32 l = game_settings.language;
        if (l) l--;
        v = *(disc_toc_003A1370.a.t[l] - 7000 + id);
        if (v) *location = v + disc_toc_003A1370.g.base;
    } else if (id >= 6000) {
        s32 v;
        s32 l = game_settings.language;
        if (l) l--;
        l -= 6000;
        v = disc_toc_003A1370.b.e[id + l].offset;
        if (v) *location = disc_toc_003A1370.b.base + v;
    } else if (id >= 5000) {
        s32 v;
        v = disc_toc_003A1370.c.t[id - 5000].offset;
        if (v) *location = disc_toc_003A1370.d.base + v;
    } else if (id >= 4000) {
        s32 v;
        v = ((CutsceneStreamSectorEntry *)&cutscene_stream_sectors[id])[game_settings.language].unk_00;
        if (v) {
            s32 w;
            *location = disc_toc_003A1370.d.base + v;
            w = cutscene_stream_second_sectors[id].l[game_settings.language].offset;
            if (w) *second_location = disc_toc_003A1370.d.base + w;
        }
    } else if (id >= 3000) {
        s32 v;
        v = disc_toc_003A1370.b.e[id - 3000].offset;
        if (v) *location = disc_toc_003A1370.b.base + v;
    } else if (id >= 2000) {
        s32 v;
        s32 l = game_settings.language;
        if (l) l--;
        l -= 2000;
        v = disc_toc_003A1370.b.e[id + l].offset;
        if (v) *location = disc_toc_003A1370.b.base + v;
    } else if (id >= 1000) {
        s32 v;
        s32 l = game_settings.language;
        if (l) l--;
        l -= 1000;
        v = disc_toc_003A1370.g.t[id + l];
        if (v) *location = disc_toc_003A1370.g.base + v;
    } else {
        s32 v;
        v = ((DataEntry *)&D_169E60[id])[game_settings.language].offset;
        if (v) {
            s32 w;
            *location = disc_toc_003A1370.h.base + v;
            w = D_169E64[id].l[game_settings.language].offset;
            if (w) *second_location = disc_toc_003A1370.h.base + w;
        }
    }
}
/* localdecomp:end func_003A1370 */

/* localdecomp:start func_003A15D0 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ s16 sound_id;
    /* 0x06 */ s16 volume;
    /* 0x08 */ s16 flags;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ u8 unk_12[2];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 moby;
    /* 0x20 */ s32 slot;
    /* 0x24 */ s32 unk_24;
} S_003A15D0_ch;
typedef struct {
    /* 0x00 */ u8 unk_00[0x1A];
    /* 0x1A */ u16 unk_1A;
} S_003A15D0_X;
__asm__(".extern D_001D6DC0, 4");
extern S_003A15D0_X stream_voice_sound_def[] __attribute__((section(".sdata")));
extern u8 sound_slots_base[];
extern void stream_sound_locate(s32, s32 *, s32 *);
extern void stream_sound_group(s32, s32 *);
extern s32 sound_find_free_slot(s32);
extern void stream_voice_started_callback(s32, long);
extern void snd_queue_command_2c_short(long, long, s32, s32, s16, s32, s32, s32, s32, s32, void *, unsigned long);

/* Starts streaming sound sound_id on a channel, attached to moby (or unattached when 0) at the
   given volume: takes a sound slot, records the request and begins the disc stream. Does nothing
   if the channel is busy, the sound does not exist or no slot is free. */
void stream_voice_start(s32 sound_id, s32 flags, s32 moby, s32 *channel, s32 volume) {
    S_003A15D0_ch *voice = (S_003A15D0_ch *)channel;
    s32 location, second_location, group;
    s32 slot;
    s32 i;
    s32 v;
    struct StreamVoiceStartRecord *e;
    struct SoundSlot *e2;
    S_003A15D0_X *px;

    if (voice->unk_00 == 0) {
        stream_sound_locate(sound_id, &location, &second_location);
        stream_sound_group(sound_id, &group);
        if (location == 0) return;
        slot = sound_find_free_slot(moby);
        if (slot == -1) return;
        voice->unk_00 = 0xFFFFFFFF;
        voice->unk_0A = 1;
        voice->sound_id = sound_id;
        voice->flags = flags;
        voice->unk_14 = 10;
        voice->unk_18 = 0xBB80;
        voice->unk_24 = 0x258;
        voice->volume = volume;
        voice->unk_10 = 0;
        voice->moby = moby;
        voice->slot = slot;
        i = voice->slot;
        px = stream_voice_sound_def;
        e = sound_slots_base + (i << 7);
        e->unk_CA = -1;
        e->volume = volume;
        e->unk_C8 = px->unk_1A;
        e->unk_C4 = px;
        e->moby = moby;
        e->unk_100 = 0;
        qzero(&sound_slots_base[(i << 7) + 0xF0]);
        v = 0;
        if (moby != 0) {
            *(vu0_q *)&sound_slots_base[(i << 7) + 0xE0] = *(vu0_q *)&((struct Moby *)moby)->position;
            e->unk_E8 += 1.0f;
        } else {
            v = 0x11;
            qzero(&sound_slots_base[(i << 7) + 0xE0]);
        }
        e2 = sound_slots_base + (i << 7);
        e2->flags = v;
        e2->state = 8;
        e2->unk_CE = 0;
        e2->pitch = 0;
        e2->unk_C0 = 0xFFFFFFFF;
        snd_queue_command_2c_short(location, second_location, 0, 0, voice->volume, 0, group, 0, 0, 1, stream_voice_started_callback, (u32)channel);
    }
}
/* localdecomp:end func_003A15D0 */

/* localdecomp:start func_003A1798 */
extern void fill_words(void *, s32, s32);
extern void copy_memory_aligned(u8 *, u8 *, s32);
extern void snd_queue_command_2e(s32);
extern StreamState stream_state_003A1798[];
/* Moves a preloaded voice from the waiting channel to the playing channel and starts it, if the
   playing channel is idle. Returns 1 if it started one. */
s32 stream_voice_play_preloaded(void) {
    StreamState *stream = stream_state_003A1798;

    if (stream->channels[1].state == 0 && stream->channels[2].state == 3) {
        if (stream->channels[2].handle != 0) {
            copy_memory_aligned((u8 *)&stream->channels[1].handle, (u8 *)&stream->channels[2].handle, 0x28);
            fill_words(&stream->channels[2].handle, 0, 0x28);
            stream->channels[2].track = -1;
            stream->channels[2].slot = -1;
            snd_queue_command_2e(stream->channels[1].handle);
            stream->channels[1].state = 4;
            return 1;
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_003A1798 */

/* localdecomp:start func_003A1838 */
extern struct StreamState stream_state_003A1838;
extern SoundBankLoadGlobalView disc_toc_003A1838;
extern void music_started_callback(s32, long);
extern void snd_queue_command_2c_short(long,long,s32,s32,s16,s32,s32,s32,s32,s32,void*,unsigned long);
/* Starts music track on the music channel, if it is idle and the track exists. flags and volume
   are stored on the channel. */
void music_start_track(s32 track, s32 flags, s32 volume) {
 long y4, y5;
 if (stream_state_003A1838.unk_44 == 0) {
 if (disc_toc_003A1838.e[track].a != 0) {
stream_state_003A1838.unk_44 = 0xFFFFFFFF;
stream_state_003A1838.state = 1;
stream_state_003A1838.track = track;
stream_state_003A1838.volume = volume;
y5 = disc_toc_003A1838.e[track + 1].a + disc_toc_003A1838.base;
y4 = disc_toc_003A1838.e[track].a + disc_toc_003A1838.base;
stream_state_003A1838.flags = flags;
stream_state_003A1838.unk_58 = 10;
stream_state_003A1838.unk_5C = 0xBB80;
stream_state_003A1838.unk_54 = 0;
snd_queue_command_2c_short((s32)y4, (s32)y5, 0, 0, volume, 0, 1, 0, 0, 1, music_started_callback, (u32)&stream_state_003A1838.unk_44);
}}}
/* localdecomp:end func_003A1838 */

/* localdecomp:start func_003A1930 */
typedef struct {
    /* 0x0000 */ u8 unk_00[0x7A04 + DISC_TOC_SHIFT];
    /* 0x7A04 */ s32 unk_7A04;
    /* 0x7A08 */ s32 t[1];
} S_160_8A8;
extern struct StreamState stream_state_003A1930;
extern S_160_8A8 disc_toc_003A1930;
extern void music_primary_start_callback();
/* Restarts music track on the idle music channel with the given flags and volume; used for
   tracks that loop. */
void music_restart_track(s32 track, s32 flags, s32 volume) {
 long first_location, next_location; s32 offset;
 if (track >= 0) { if (stream_state_003A1930.unk_44 == 0) { offset = disc_toc_003A1930.t[track*2]; if (offset != 0) {
stream_state_003A1930.track = track;
first_location = offset + disc_toc_003A1930.unk_7A04;
stream_state_003A1930.unk_44 = 0xFFFFFFFF;
stream_state_003A1930.state = 1;
stream_state_003A1930.flags = flags;
stream_state_003A1930.unk_58 = 10;
stream_state_003A1930.volume = volume;
stream_state_003A1930.unk_5C = 0xBB80;
stream_state_003A1930.unk_54 = 0;
next_location = disc_toc_003A1930.t[(track+1)*2] + disc_toc_003A1930.unk_7A04;
snd_queue_command_2c_short((s32)first_location, (s32)next_location, 0, 0, volume, 0, 1, 0, 0, 0, music_primary_start_callback, (unsigned long)((long)&stream_state_003A1930.unk_44 << 0x20) >> 0x20);
}}}}
/* localdecomp:end func_003A1930 */

/* localdecomp:start func_003A1A28 */
typedef struct { u8 unk_00[0x7A04 + DISC_TOC_SHIFT]; s32 base; struct { s32 a; s32 b; } e[1]; } S_160C40_39C9A0;
extern struct StreamState stream_state_003A1A28;
extern S_160C40_39C9A0 disc_toc_003A1A28;
extern void music_primary_replace_callback();
/* Queues the following part of music track (its second pair of files) behind the stream that is
   playing, so that it continues without a gap. */
void music_queue_next_part(s32 track, s32 flags, s32 volume) {
    u32 handle; long next_location, location;
    if (stream_state_003A1A28.state != 9) {
        handle = stream_state_003A1A28.unk_44;
        if (handle != 0) {
          if (handle != 0xFFFFFFFFu) {
            if (disc_toc_003A1A28.e[track + 1].a != 0) {
                stream_state_003A1A28.track = track;
                location = disc_toc_003A1A28.e[track + 2].a + disc_toc_003A1A28.base;
                stream_state_003A1A28.state = 9;
                next_location = disc_toc_003A1A28.e[track + 3].a + disc_toc_003A1A28.base;
                stream_state_003A1A28.unk_58 = 10;
                stream_state_003A1A28.unk_5C = 0xBB80;
                stream_state_003A1A28.volume = volume;
                stream_state_003A1A28.flags = flags;
                stream_state_003A1A28.unk_54 = 0;
                snd_queue_command_2c_short((s32)next_location, (s32)location, 0, 0, volume, 0, 1, handle, 0, (flags & 1) << 2, music_primary_replace_callback, (u32)&stream_state_003A1A28.unk_44);
            }
          }
        }
    }
}
/* localdecomp:end func_003A1A28 */

/* localdecomp:start func_003A1B40 */
extern u8 stream_state_003A1B40[];
extern int snd_queue_command_2c(int, int, int, int, int, int, int, int, int, int,
                         void (*)(int, long), unsigned long);
extern void music_transition_start_callback(int, long);

/* Starts the transition piece number index on its own channel, leading into music track track.
   Returns 1 if started, 0 if the channel is busy or the entry is empty. */
int music_start_transition(int track, int index, int mode, int volume)
{
    StreamState *s = (StreamState *)stream_state_003A1B40;
    StreamStartFromTableSoundTable *d;
    long first;
    int offset;
    if (s->channels[3].handle == 0) {
        d = (StreamStartFromTableSoundTable *)disc_toc;
        offset = d->entries[index].offset;
        if (offset) {
            s->channels[3].flags = mode;
            s->channels[3].handle = 0xffffffffU;
            s->channels[3].track = track;
            s->channels[3].position = 10;
            s->channels[3].time_left = 48000;
            s->channels[3].state = 1;
            s->channels[3].crossfade = 1;
            s->channels[3].volume = volume;
            first = offset + d->base;
            snd_queue_command_2c(first, 0, 0, 0, (short)volume, 0, 1, 0, 0, 32,
                          music_transition_start_callback, (unsigned int)&s->channels[3]);
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_003A1B40 */

/*
 * Retail reaches the counter `stream_stop_wait_frames` through $gp for the one-off store of 0xB4
 * (it sits in a branch delay slot), but through lui/%hi + %lo for the loop load and store. The
 * file's own sized declaration (small data under -G8) gives the $gp store; the loop accesses use
 * the counter's PAL address directly, which gcc splits into lui %hi / %lo like retail (and keeps
 * the store's address in the assembler scratch $at, as retail does).
 */

/* localdecomp:start func_003A1C28 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 stream_stop_wait_frames_003A1C28_lui;
__asm__(".extern D_001D9FF0_003A1C28_lui, 16");
__asm__(".extern D_001D6DB8_003A1C28, 4");
extern struct StreamState stream_state_003A1C28;
extern s32 stream_stopping_003A1C28;
extern s32 stream_stop_wait_frames_003A1C28;
extern s32 snd_Pump_003A1C28();
extern void func_13CA28(void);
extern void snd_queue_command_34();
extern s32 sce_gs_sync_v(s32);
extern void snd_send_sync_command_36();
/* Stops all streaming: waits up to 180 frames for the drive, then clears every channel. A queued
   music track is remembered as the current one. */
void stream_stop_all(void) {
    struct StreamState *stream;
    s32 frames_left;
    stream_stopping_003A1C28 = 1;
    stream_stop_wait_frames_003A1C28 = 0xB4;
    func_13CA28();
    snd_queue_command_34();
    while (snd_Pump_003A1C28() != 0) {
        sce_gs_sync_v(0);
        frames_left = stream_stop_wait_frames_003A1C28_lui;
        if (frames_left == 0) {
            break;
        }
        stream_stop_wait_frames_003A1C28_lui = frames_left - 1;
    }
    snd_send_sync_command_36(1);
    stream = &stream_state_003A1C28;
    stream->state = 0;
    stream->flags = 0;
    stream->unk_44 = 0;
    if (stream->queued_track != -1) {
        stream->track = stream->queued_track;
    }
    stream->unk_76 = 0;
    stream->unk_74 = 0;
    stream->unk_6C = 0;
    stream->unk_9E = 0;
    stream->flags2 = 0;
    stream->channel_words = 0;
    stream->unk_C6 = 0;
    stream->unk_C4 = 0;
    stream->unk_BC = 0;
    stream->track_change_step = 0;
    stream->queued_track = -1;
    stream->queued_transition = -1;
    stream_stopping_003A1C28 = 0;
}
/* localdecomp:end func_003A1C28 */

LINKER_REMNANT("asm/remnants", func_003A1CF8);


/* localdecomp:start func_003A1D00 */

// Apply a single-zero address suffix identity here
extern struct StreamState stream_state_003A1D00;

/* Writes 4 to the control word of the music, playing voice and transition channels, which lifts
   a pause. */
void stream_resume(void) {
    // Route assignments to point directly to the single-zero alias target
    stream_state_003A1D00.control = 4;
    stream_state_003A1D00.unk_C8 = 4;
    stream_state_003A1D00.unk_78 = 4;
}
/* localdecomp:end func_003A1D00 */

/* localdecomp:start func_003A1D20 */
typedef struct {
    /* 0x00 */ u32 handle;
    /* 0x04 */ s16 track;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 state;
    /* 0x0C */ s16 control;
    /* 0x0E */ u8 unk_0E[2];
} SoundBankLoadGlobalStreamPollChannel;
extern void snd_queue_command_15(s32);
extern void snd_queue_command_2d(s32);
extern void snd_queue_command_2e_short(s32);
extern void snd_queue_command_30(s32, void *, unsigned long);
extern void snd_queue_command_32(s32, void *, unsigned long);
extern void snd_queue_command_19(s32, void *, unsigned long);
extern void snd_queue_command_4f(s32, void *, unsigned long);
extern s32 timer_tick_short(void *);
extern void stream_channel_position_callback(s32, long);
extern void music_remaining_time_callback(s32, long);
extern void stream_poll_callback(s32, long);
extern void music_channel_ready_callback(s32, long);
/* Per-frame update of one stream channel: handles stopping, pausing and resuming, and polls the
   sound driver for the stream's progress. */
void stream_channel_update(SoundBankLoadGlobalStreamPollChannel *channel) {
    s32 handle;
    if (channel->state != 9 && channel->handle != 0 && channel->handle != 0xFFFFFFFF) {
        if (channel->state == 5) {
            if (channel->handle == 0) {
                channel->state = 0;
            } else {
                snd_queue_command_15(channel->handle);
                channel->state = 6;
            }
        } else if (channel->state == 6) {
            if (channel->handle == 0) channel->state = 0;
        }
        if (channel->handle != 0) {
            if (channel->control & 0x8000) {
                if (!(channel->state & 0x8000)) {
                    snd_queue_command_2d(channel->handle);
                    channel->state |= 0x8000;
                }
                if (timer_tick_short(channel->unk_0E) == 2) channel->control = 4;
            } else if (channel->state & 0x8000) {
                snd_queue_command_2e_short(channel->handle);
                channel->state ^= 0x8000;
            }
            if (!(channel->state & 0x8000)) {
                if (channel->state == 1 || channel->state == 8 || channel->state == 9) {
                } else if (channel->state != 2 && channel->state != 3) {
                    handle = channel->handle;
                    channel->handle = 0xFFFFFFFF;
                    snd_queue_command_30(handle, stream_channel_position_callback, (u32)channel);
                    snd_queue_command_32(handle, music_remaining_time_callback, (u32)channel);
                    snd_queue_command_19(handle, stream_poll_callback, (u32)channel);
                } else if (channel->handle != 0xFFFFFFFF && channel->state == 2) {
                    snd_queue_command_4f(channel->handle, music_channel_ready_callback, (u32)channel);
                }
            }
        }
    } else if (channel->state == 7 || channel->handle == 0) {
        channel->state = 0;
    }
    if (channel->state == 0) channel->track = -1;
}
/* localdecomp:end func_003A1D20 */

#define D (*(StreamUpdateState *)&D_1CCFD0_003A1838)
extern f32 stream_music_volume;
extern f32 stream_voice_volume;
extern s32 timer_tick(void *);
extern void stream_voice_start(s32, s32, s32, s32 *, s32);
extern s32 music_start_transition(s32, s32, s32, s32);
extern s32 sound_set_volume(u32, s32);
#undef D
/* localdecomp:start func_003A1F30 */
/* from boot_elf `stream_update` (twin) */
typedef struct {
    /* 0x00 */ u32 h;
    /* 0x04 */ s16 track;
    /* 0x06 */ s16 volume;
    /* 0x08 */ s16 flags;
    /* 0x0A */ s16 state;
    /* 0x0C */ s16 control;
    /* 0x0E */ u8 unk_0E[2];
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ u8 unk_12[2];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 time_left;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s32 slot;
    /* 0x24 */ s32 timeout;
} StreamChannelState;
extern StreamState stream_state_003A1F30;
__asm__(".extern D_001D6DB0, 4");
__asm__(".extern D_001D6DB4, 4");
extern s32 snd_queue_command_21(s32, s32, s32, s32, s32, s32, void *, long);
extern void snd_queue_command_21_no_callback(s32, s32, s32, s32, s32, s32);
extern s32 snd_CheckLoadInProgress(s32);
/* Per-frame update of the sound streams: restarts or continues looping music, runs the change to
   a queued music track (fade, transition piece, new track), starts requested voices, sets
   volumes, updates each channel and retries a failed disc read. */
void stream_update(void) {
    s32 x;
    s16 h;
    if (stream_state_003A1F30.suspended != 0) return;
    if (!(stream_state_003A1F30.channels[0].control & 0x8000) && !(stream_state_003A1F30.channels[0].state & 0x8000)) {
        if (stream_state_003A1F30.channels[0].handle == 0 && (stream_state_003A1F30.channels[0].flags & 1) && stream_state_003A1F30.queued_track == -1) {
            music_restart_track(stream_state_003A1F30.channels[0].track, stream_state_003A1F30.channels[0].flags, stream_state_003A1F30.channels[0].volume);
        } else if (stream_state_003A1F30.channels[0].handle != 0 && stream_state_003A1F30.channels[0].handle != 0xFFFFFFFF && stream_state_003A1F30.channels[0].state == 8) {
            music_queue_next_part(stream_state_003A1F30.channels[0].track, stream_state_003A1F30.channels[0].flags, stream_state_003A1F30.channels[0].volume);
        }
    }
    if (timer_tick(&stream_state_003A1F30.change_delay) != 0 && stream_state_003A1F30.queued_track != -1 && stream_state_003A1F30.track_change_step == 0) {
        if (stream_state_003A1F30.channels[0].track != stream_state_003A1F30.queued_track) {
        if (stream_state_003A1F30.queued_transition == -1) {
            if (stream_state_003A1F30.channels[0].state & 0x8000) {
                stream_state_003A1F30.track_change_step = 3;
                stream_state_003A1F30.channels[0].state = 5;
            } else {
                stream_state_003A1F30.fade_length = 12;
                stream_state_003A1F30.channels[3].time_left = 12;
                stream_state_003A1F30.track_change_step = 6;
            }
            stream_state_003A1F30.change_delay = 250;
        } else if (music_start_transition(stream_state_003A1F30.queued_track, stream_state_003A1F30.queued_transition, stream_state_003A1F30.channels[0].flags, stream_state_003A1F30.channels[0].volume) != 0) {
            stream_state_003A1F30.change_delay = 0x15E;
        }
        } else stream_state_003A1F30.queued_track = -1;
    }
    if (stream_state_003A1F30.voice_request >= 0) {
        if (stream_state_003A1F30.channels[2].handle == 0) {
            stream_voice_start(stream_state_003A1F30.voice_request, 0, stream_state_003A1F30.voice_request_moby, &stream_state_003A1F30.channels[2].handle, 0x400);
            stream_state_003A1F30.voice_request_moby = 0;
            stream_state_003A1F30.voice_request = -1;
        } else if (stream_state_003A1F30.channels[2].state != 6 && stream_state_003A1F30.channels[2].state != 7) {
            stream_state_003A1F30.channels[2].state = 5;
        }
    }
    if (stream_state_003A1F30.channels[0].state != 9 && stream_state_003A1F30.channels[0].handle != 0xFFFFFFFF && !(stream_state_003A1F30.channels[0].control & 0x8000) && !(stream_state_003A1F30.channels[0].state & 0x8000)
        && (stream_state_003A1F30.queued_transition == -1 || (!(stream_state_003A1F30.channels[3].control & 0x8000) && !(stream_state_003A1F30.channels[3].state & 0x8000)))) {
        switch (stream_state_003A1F30.track_change_step) {
        case 6: {
            u32 old = stream_state_003A1F30.channels[0].handle;
            stream_state_003A1F30.channels[0].handle = 0xFFFFFFFF;
            snd_queue_command_21(old, 5, stream_state_003A1F30.channels[0].volume * stream_state_003A1F30.channels[3].time_left / stream_state_003A1F30.fade_length, 0, 0, 0, stream_poll_callback, (long)&stream_state_003A1F30.channels[0].handle);
            if (timer_tick(&stream_state_003A1F30.channels[3].time_left) != 0) {
                stream_state_003A1F30.track_change_step = 3;
                stream_state_003A1F30.channels[0].state = 5;
            }
            break;
        }
        case 2: {
            s32 v = stream_state_003A1F30.channels[0].volume * (stream_state_003A1F30.fade_length - (stream_state_003A1F30.fade_start - stream_state_003A1F30.channels[3].time_left)) / stream_state_003A1F30.fade_length;
            if (v <= 0 || !((stream_state_003A1F30.channels[3].state == 4 && stream_state_003A1F30.channels[3].crossfade != 0) || stream_state_003A1F30.channels[3].handle != 0) || stream_state_003A1F30.channels[0].handle == 0) {
                stream_state_003A1F30.track_change_step = 3;
                stream_state_003A1F30.channels[0].state = 5;
            } else if (stream_state_003A1F30.channels[0].state != 9) {
                u32 old = stream_state_003A1F30.channels[0].handle;
                stream_state_003A1F30.channels[0].handle = 0xFFFFFFFF;
                snd_queue_command_21(old, 5, v, 0, 0, 0, stream_poll_callback, (long)&stream_state_003A1F30.channels[0].handle);
            }
            break;
        }
        case 3:
            if (stream_state_003A1F30.channels[0].state == 0 && (stream_state_003A1F30.channels[3].crossfade != 0 || stream_state_003A1F30.channels[3].handle == 0)) {
                music_start_track(stream_state_003A1F30.queued_track, stream_state_003A1F30.channels[0].flags, stream_state_003A1F30.channels[0].volume);
                stream_state_003A1F30.queued_track = -1;
                stream_state_003A1F30.track_change_step = 4;
            }
            break;
        case 4:
            if (stream_state_003A1F30.channels[0].state == 3 && (stream_state_003A1F30.channels[3].time_left < stream_state_003A1F30.fade_length || stream_state_003A1F30.channels[3].state != 4 || (stream_state_003A1F30.channels[3].crossfade == 0 && stream_state_003A1F30.channels[3].handle == 0))) {
                snd_queue_command_2e(stream_state_003A1F30.channels[0].handle);
                stream_state_003A1F30.channels[0].state = 8;
                stream_state_003A1F30.track_change_step = 5;
            }
            break;
        case 5:
            if (stream_state_003A1F30.channels[3].state != 4 || stream_state_003A1F30.channels[3].crossfade == 0) stream_state_003A1F30.track_change_step = 0;
            break;
        }
    }
    {
        StreamChannelState *e;
        x = stream_music_volume * 1024.0f;
        e = &stream_state_003A1F30.channels[0];
        if (e->state == 4 && stream_state_003A1F30.channels->handle != 0xFFFFFFFF) snd_queue_command_21_no_callback(stream_state_003A1F30.channels->handle, 1, x, 0, 0, 0);
        x = stream_voice_volume * 1024.0f;
        e = &stream_state_003A1F30.channels[1];
        if (e->state == 4 && e->h != 0xFFFFFFFF && e->slot != -1) sound_set_volume(e->slot, x);
    }
    stream_channel_update((void *)&stream_state_003A1F30.channels[0].handle);
    stream_channel_update((void *)&stream_state_003A1F30.channels[3].handle);
    stream_channel_update((void *)&stream_state_003A1F30.channels[1].handle);
    stream_channel_update((void *)&stream_state_003A1F30.channels[2].handle);
    if (stream_state_003A1F30.channels[2].state == 2 && stream_state_003A1F30.channels[2].timer < 0) {
        if (stream_state_003A1F30.channels[1].state != 6 && stream_state_003A1F30.channels[1].state != 7) stream_state_003A1F30.channels[1].state = 5;
        if (stream_state_003A1F30.channels[2].state != 6 && stream_state_003A1F30.channels[2].state != 7) stream_state_003A1F30.channels[2].state = 5;
    } else {
        stream_state_003A1F30.channels[2].timer--;
    }
    if (stream_state_003A1F30.read_break != 0) {
        if (snd_CheckLoadInProgress(1) == 0) {
            stream_state_003A1F30.read_status = 0;
            stream_state_003A1F30.read_break = 0;
            if (stream_state_003A1F30.read_callback != 0) {
                void (*fn)(s32, s32) = stream_state_003A1F30.read_callback;
                s32 a = stream_state_003A1F30.read_callback_arg;
                stream_state_003A1F30.read_callback = 0;
                stream_state_003A1F30.read_callback_arg = 0;
                fn(a, 0);
            }
        }
    } else {
        h = stream_state_003A1F30.read_status;
        if (h == 2) {
            stream_state_003A1F30.read_status = 0;
            disc_read_start(stream_state_003A1F30.read_dest, stream_state_003A1F30.read_sector, stream_state_003A1F30.read_count);
            if (stream_state_003A1F30.read_status == 0) stream_state_003A1F30.read_status = h;
        }
    }
}
/* localdecomp:end func_003A1F30 */

/* localdecomp:start func_003A2558 */
extern struct StreamState stream_state_003A2558[];
extern s32 CdStopRead(void);
/* If a disc read is in progress, asks the drive to break it off. */
void disc_read_cancel(void) {
    if (stream_state_003A2558->read_status != 0) {
        CdStopRead();
        stream_state_003A2558->read_break = 1;
    }
}
/* localdecomp:end func_003A2558 */

/* localdecomp:start func_003A2598 */
s32 cd_start_read_short(s32, s32, s32, void *);             /* extern */
extern StreamState stream_state_003A2598[];

/* Starts an asynchronous disc read of a run of sectors, starting at sector, into dest, if no
   read is in progress. Returns the byte count, or 0 if nothing was started. */
s32 disc_read_start(s32 dest, s32 sector, s32 sectors) {
    if ((stream_state_003A2598->read_status == 0) && (sectors != 0)) {
        stream_state_003A2598->read_callback = 0;
        stream_state_003A2598->read_callback_arg = 0;
        if (cd_start_read_short(sector, sectors, dest, &stream_state_003A2598->unk_40) != 0) {
            stream_state_003A2598->read_dest = dest;
            stream_state_003A2598->read_status = 1;
            stream_state_003A2598->read_sector = sector;
            stream_state_003A2598->read_count = sectors;
            return sectors << 0xB;
        }
    }
    return 0;
}
/* localdecomp:end func_003A2598 */

/* localdecomp:start func_003A2630 */
extern s32 stream_state_003A2630[];
/* Starts an asynchronous disc read and, if it started, sets the callback and its argument to be
   run when it ends. */
s32 disc_read_start_callback(s32 dest, s32 sector, s32 sectors, s32 callback, s32 callback_arg) {
    s32 bytes = disc_read_start(dest, sector, sectors);
    if (bytes != 0) {
    stream_state_003A2630[6] = callback;
    stream_state_003A2630[7] = callback_arg;
    }
    return bytes;
}
/* localdecomp:end func_003A2630 */

extern void cd_start_read();
extern void func_0013CA28();
extern void snd_Pump();
/* localdecomp:start func_003A2680 */
extern struct DiscReadMode disc_read_mode[];
extern u8 disc_read_spindle_mode;
__asm__(".extern D_001D52E0_003A2680, 16");
extern s32 archive_load_stall_frames;
__asm__(".extern D_001D4D00_003A2680, 16");
extern s32 archive_load_spindle_fallback;
__asm__(".extern D_001D4D04_003A2680, 4");
extern void cd_start_read(s32, s32, s32, struct DiscReadMode *);
extern void func_0013CA28(void);
extern void snd_Pump(void);

/* Reads sectors from a start sector into dest and waits for the drive to finish. Always returns
   1. */
s32 disc_read_blocking(s32 dest, s32 sector, s32 sectors)
{
    struct DiscReadMode mode = disc_read_mode[0];
    mode.unk_01 = disc_read_spindle_mode;
    archive_load_stall_frames = 0;
    archive_load_spindle_fallback = 0;
    cd_start_read(sector, sectors, dest, &mode);
    func_0013CA28();
    snd_Pump();
    return 1;
}
/* localdecomp:end func_003A2680 */

/* localdecomp:start func_003A26F0 */
extern s32 disc_read_update(s32);
/* Reads sectors from a start sector into dest: finishes any pending read, starts this one and
   waits for it. Returns the byte count, or 0 if nothing was started. */
s32 disc_read(s32 dest, s32 sector, s32 sectors) {
    s32 bytes;
    disc_read_update(1);
    bytes = disc_read_start(dest, sector, sectors);
    disc_read_update(1);
    return bytes;
}
/* localdecomp:end func_003A26F0 */

/* localdecomp:start func_003A2750 */
extern struct StreamState stream_state_003A2750;
extern void func_13CA28();
extern s32 snd_Pump_short(void);
extern void func_13CA20();
extern void spin_delay();
/* Runs one update of the streams and disc requests; with a non-zero wait it repeats until the
   pending disc read is done. Returns the read status (0 when idle). */
s32 disc_read_update(s32 wait) {
    if (wait) {
        do {
            stream_update();
            func_13CA28();
            snd_Pump_short();
            func_13CA20();
            if (stream_state_003A2750.read_status == 0) break;
            spin_delay(0x2710);
        } while (stream_state_003A2750.read_status != 0);
    } else {
        stream_update();
        func_13CA28();
        snd_Pump_short();
        func_13CA20();
    }
    return stream_state_003A2750.read_status;
}
/* localdecomp:end func_003A2750 */

/* localdecomp:start func_003A27F8 */
s32 flush_cache_syscall(s32);                       /* extern */
s32 CdGetLoadStatus();                                  /* extern */
extern StreamState stream_state_003A27F8[];

/* Disc drive callback for a finished read (event 1): marks it for retry on a drive error,
   otherwise runs the reader's callback with a flag that is 0 if the read was broken off. */
void disc_read_done_callback(s32 event) {
    s32 (*callback)(s32, s32);
    s32 callback_arg;
    s32 completed;

    if (event == 1) {
        if (stream_state_003A27F8->read_status == 0) {
            stream_state_003A27F8->read_callback = 0;
            stream_state_003A27F8->read_callback_arg = 0;
            return;
        }
        if (CdGetLoadStatus() != 0) {
            stream_state_003A27F8->read_status = 2;
            return;
        }
        flush_cache_syscall(0);
        callback = (s32 (*)(s32, s32))stream_state_003A27F8->read_callback;
        stream_state_003A27F8->read_status = 0;
        completed = stream_state_003A27F8->read_break == 0;
        stream_state_003A27F8->read_break = 0U;
        if (callback != 0) {
            callback_arg = stream_state_003A27F8->read_callback_arg;
            stream_state_003A27F8->read_callback = 0;
            stream_state_003A27F8->read_callback_arg = 0;
            callback(callback_arg, completed);
        }
    }
}
/* localdecomp:end func_003A27F8 */

/* localdecomp:start func_003A2888 */
/* Sound driver callback: moves a channel from state 2 to state 3 when result is non-zero. */
void music_channel_ready_callback(s32 result, long channel_addr) {
    s16 *channel = (s16 *)(u32)channel_addr;
    if (channel != 0 && result != 0 && channel[5] == 2) {
        channel[5] = 3;
    }
}
/* localdecomp:end func_003A2888 */

/* localdecomp:start func_003A28B8 */
extern struct StreamState stream_state;

typedef struct {
    /* 0x00 */ u8 pad_00[0xC0];
    /* 0xC0 */ s32 unk_C0;
} SoundBankLoadGlobalData;

/* Callback for a voice stream start: stores the handle in the channel and its sound slot. If the
   start failed, the waiting voice is requested again. */
void stream_voice_started_callback(s32 handle, long channel_addr) {
    struct StreamVoiceStartedCallbackChannel *channel = channel_addr;
    s32 slot;
    if (channel == 0) return;
    slot = channel->slot;
    *(s32 *)channel = handle;
    if (slot >= 0) { SoundBankLoadGlobalData *e = sound_slots_base + (slot << 7); e->unk_C0 = handle; };
    if (handle != 0) {
        if (channel->unk_0A == 1) channel->unk_0A = 2;
    } else {
        stream_voice_start(stream_state.sound_id, stream_state.flags2, stream_state.moby, &stream_state.channel_words, stream_state.volume2);
    }
}
/* localdecomp:end func_003A28B8 */

/* localdecomp:start func_003A2938 */
extern s32 stream_stopping;
extern void music_start_track(s32, s32, s32);
/* Callback for a music stream start: stores the handle. On failure it tries the track again
   unless streaming is being shut down. */
void music_started_callback(s32 handle, long channel_addr) {
    struct StreamVoiceStartedCallbackChannel *channel = (struct StreamVoiceStartedCallbackChannel *)(s32)channel_addr;
    if (channel == 0) return;
    *(s32 *)channel = handle;
    if (handle != 0) {
        if (channel->unk_0A == 1) channel->unk_0A = 2;
    } else if (stream_stopping == 0) {
        music_start_track(stream_state.track, stream_state.flags, stream_state.volume);
    } else {
        channel->unk_0A = 0;
    }
}
/* localdecomp:end func_003A2938 */

/* localdecomp:start func_003A29A8 */
extern s16 music_change_step[];
/* Callback for a transition piece start: stores the handle and marks it playing, flagging the
   music change to begin when this piece crossfades. */
void music_transition_start_callback(s32 handle, long channel_addr) {
    struct MusicTransitionStartCallbackChannel *channel = channel_addr;
    if (channel != 0) {
        *(s32 *)channel = handle;
        if (handle != 0) {
            if (channel->unk_0A == 1) {
                channel->unk_0A = 4;
                if (channel->unk_10 != 0) {
                    music_change_step[0] = 1;
                }
            }
        } else {
            channel->unk_0A = 0;
        }
    }
}
/* localdecomp:end func_003A29A8 */

/* localdecomp:start func_003A29F8 */
/* Callback for queuing the next part of a track: on success returns the channel from state 9 to
   playing, otherwise makes it idle. */
void music_primary_replace_callback(s32 result, long channel_addr) {
    MusicReplaceChannel *channel = (MusicReplaceChannel *)(s32)channel_addr;
    if (channel) {
        if (result < 0) channel->unk_00 = result;
        if (result != 0) {
            if (channel->unk_0A == 9) {
                channel->unk_0A = 4;
                if (channel->unk_10) music_change_step[0] = 1;
            }
        } else {
            channel->unk_0A = 0;
        }
    }
}
/* localdecomp:end func_003A29F8 */

/* localdecomp:start func_003A2A50 */
/* Callback for a music restart: stores the handle and sets state 8, or idle if it failed. */
void music_primary_start_callback(s32 handle, long channel_addr) {
    struct StreamVoiceStartedCallbackChannel *channel = (struct StreamVoiceStartedCallbackChannel *)(s32)channel_addr;
    if (channel == 0) return;
    *(s32 *)channel = handle;
    if (handle != 0) {
        if (channel->unk_0A == 1) channel->unk_0A = 8;
    } else {
        channel->unk_0A = 0;
    }
}
/* localdecomp:end func_003A2A50 */

/* localdecomp:start func_003A2A90 */
/* Sound driver callback for a channel waiting on a reply (handle -1): restores the handle, and
   marks the stream ended if it is 0. */
void stream_poll_callback(s32 handle, long channel_addr) {
    struct StreamVoiceStartedCallbackChannel *channel = (struct StreamVoiceStartedCallbackChannel *)(s32)channel_addr;
    if (channel == 0) return;
    if (*(u32 *)channel == 0xFFFFFFFF) {
        *(s32 *)channel = handle;
        if (handle == 0) channel->unk_0A = 7;
    }
}
/* localdecomp:end func_003A2A90 */

/* localdecomp:start func_003A2AD0 */
/* Sound driver callback: stores value at offset 0x14 of the channel. */
void stream_channel_position_callback(s32 value, long channel_addr) {

    s32 *channel = (s32 *)(u32)channel_addr;
    if (channel != 0) {
        channel[5] = value;
    }
}
/* localdecomp:end func_003A2AD0 */

/* localdecomp:start func_003A2AE8 */
extern StreamState stream_state_003A2AE8[];
/* Sound driver callback: stores the channel's time value. For a crossfading transition piece it
   also starts the music fade, lasting a quarter of that value. */
void music_remaining_time_callback(s32 time, long channel_addr) {
    StreamChannel *channel = (StreamChannel *)(s32)channel_addr;
    if (channel) {
        channel->time_left = time;
        if (channel->crossfade) {
            StreamState *stream = stream_state_003A2AE8;
            if (stream->track_change_step == 1 && time != 0) {
                stream->track_change_step = 2;
                stream->fade_start = channel->time_left;
                stream->fade_length = channel->time_left / 4;
            }
        }
    }
}
/* localdecomp:end func_003A2AE8 */

LINKER_REMNANT("asm/remnants", func_003A2B58);

/* localdecomp:start func_003A2B68 */
extern struct StreamState stream_state_003A2B68;
extern s32 stream_voice_requests_blocked;
/* Requests streamed voice sound sound_id attached to moby; the stream update starts it. Ignored
   while `stream_voice_requests_blocked` is set. */
void stream_voice_request(s32 sound_id, s32 moby) {
    if (stream_voice_requests_blocked == 0) {
        stream_state_003A2B68.voice_request = sound_id;
        stream_state_003A2B68.voice_request_moby = moby;
    }
}
/* localdecomp:end func_003A2B68 */

LINKER_REMNANT("asm/remnants", func_003A2B88);

/* localdecomp:start func_003A2BC0 */
extern struct Pad D_001CD0C0[];
extern struct Pad *pad_player;
extern struct Pad *second_port_pad;
extern struct Pad *second_port_pad_backup;
__asm__(".extern D_001D52FC, 16");
__asm__(".extern D_001D5300, 16");
__asm__(".extern D_001D5304, 16");
extern void mtap_init(void);
extern void sce_pad_init(s32);
extern void mtap_port_open(s32);
extern s32 mtap_get_connection(s32);
extern s32 sce_pad_port_open(s32, s32, struct Pad *);
extern void pad_reset_input();

/* Initializes controller input: opens the multitap ports and all eight pad ports and clears
   their state. */
void pads_init(void) {
    s32 i;
    s32 port;
    s32 slot;
    s32 multitap_state[2];
    mtap_init();
    sce_pad_init(0);
    mtap_port_open(0);
    multitap_state[0] = mtap_get_connection(0);
    mtap_port_open(1);
    multitap_state[1] = mtap_get_connection(1);
    i = 0;
    do {
        port = i > 3;
        slot = i % 4;
        pad_reset_input(&D_001CD0C0[i]);
        sce_pad_port_open(port, slot, &D_001CD0C0[i]);
        D_001CD0C0[i].slot = slot;
        D_001CD0C0[i].port = port;
        D_001CD0C0[i].setup_step = 0;
        D_001CD0C0[i].multitap = multitap_state[port];
        D_001CD0C0[i].input_filter = 0;
        D_001CD0C0[i].input_filter_arg = 0;
        i++;
    } while (i < 8);
    pad_player = D_001CD0C0;
    second_port_pad_backup = second_port_pad = D_001CD0C0 + 4;
}
/* localdecomp:end func_003A2BC0 */

/* localdecomp:start func_003A2CD8 */

/* Clears a pad's button and stick state, including the queued input frames. */
void pad_reset_input(struct Pad *pad) {
    s32 i, j, frame, n;

    for (i = 0; i < pad->history_count; i++) {
        frame = (pad->history_index - i + 7) % 7;
        pad->button_history[frame] = 0;
        pad->raw_button_history[frame] = 0;
        for (j = 15; j >= 0; j--) pad->analog_history[frame][j] = 0.0f;
    }
    pad->raw_held = 0;
    pad->held = 0;
    pad->pressed = 0;
    pad->released = 0;
    pad->no_buttons = 1;
    pad->hands_off_stick = 1;
    pad->raw_pressed = 0;
    pad->raw_released = 0;
    pad->menu_held = 0;
    pad->menu_pressed = 0;
    pad->menu_released = 0;
    pad->stick_moved = 0;
    for (n = 0; n < 16; n++) {
        pad->analog[n] = 0.0f;
        pad->analog_unblocked[n] = 0.0f;
    }
}
/* localdecomp:end func_003A2CD8 */
