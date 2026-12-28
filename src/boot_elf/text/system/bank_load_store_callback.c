#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_00160c40.h"
#include "names/variants/boot_elf/text/system/bank_load_store_callback.h"
#include "structs/boot_elf_records.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/audio_types.h"
#include "structs/system_types.h"
#include "structs/stream.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 disc_read_start(s32, s32, s32);
extern void load_level_sound_bank(s32 a, s32 idx);
extern void stream_update();
extern s32 disc_read(s32, s32, s32);
extern void disc_read_cancel(void);
extern void stream_stop_all(void);
extern void stream_state_init(void);
extern s32 disc_read_blocking();
extern void sound_bank_load_global(void);
extern void sound_bank_load_entry(s32);
extern s32 disc_read_start_callback();
extern s32 disc_read();
/* --- end of declarations from other files --- */

/* declarations of 3A0EC0.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_003A1558 */
extern s32 snd_init_streaming(s32, s32, s32, s32);
/* Calls `snd_init_streaming` with (7, 0xA000, 0, 1) as part of starting up the sound and streaming
   system. */
void sound_stream_setup_command(void) {
    snd_init_streaming(7, 0xA000, 0, 1);
}
/* localdecomp:end func_003A1558 */

/* localdecomp:start func_003A1580 */
/* Load-completion callback: stores result at the address passed as user data, if there is one. */
void sound_load_store_handle(s32 result, long user_data) {

    s32 *dest = (s32 *)(u32)user_data;
    if (dest != 0) {
        *dest = result;
    }
}
/* localdecomp:end func_003A1580 */

/* localdecomp:start func_003A1598 */
extern s32 sound_load_store_handle_003A1598();
extern void snd_bank_load_async(s32, s32, void *, unsigned long, s32);
extern CommonBankToc disc_toc[];
extern struct SoundSlot sound_slots_base_003A1598[];
/* Starts loading the first sound bank from disc into bank slot 0, which reads -1 until the load
   finishes. */
void sound_bank_load_global(void) {
    sound_slots_base_003A1598[0].unk_90 = 0xFFFFFFFF;
    snd_bank_load_async(disc_toc[0].unk_79B8 + disc_toc[0].unk_79A4, 0, &sound_load_store_handle_003A1598, (unsigned long) ((long) &sound_slots_base_003A1598[0].unk_90 << 0x20) >> 0x20, disc_toc[0].unk_79A4);
}
/* localdecomp:end func_003A1598 */

/* localdecomp:start func_003A15F0 */
extern struct SoundSlot sound_slots_base_003A15F0[];
extern void sound_load_store_handle();
extern void func_13BC30(s32, void *, unsigned long);
/* Starts loading a sound bank from the given address into bank slot slot, which reads -1 until
   the load finishes. */
void load_level_sound_bank(s32 bank_data, s32 slot) {
    struct SoundSlot *sound = sound_slots_base_003A15F0;
    u32 *slots = (u8 *)&sound->unk_90;
    u32 *bank_slot = slots + slot;
    *bank_slot = 0xFFFFFFFF;
    func_13BC30(bank_data, sound_load_store_handle, (u32)bank_slot);
}
/* localdecomp:end func_003A15F0 */

/* localdecomp:start func_003A1638 */
typedef struct {
    /* 0x00 */ u8 pad[0x90];
    /* 0x90 */ u32 a[1];
    /* 0x94 */ u32 b[1];
} SoundBankSlotView;
typedef struct {
    /* 0x00 */ s32 sector;
    /* 0x04 */ s32 w;
} SoundBankTocEntry;
typedef struct {
    /* 0x0000 */ u8 pad0[0x79A4 + DISC_TOC_SHIFT];
    /* 0x79A4 */ s32 unk_79A4;
    /* 0x79A8 */ u8 pad1[0x79E8 - 0x79A8];
    /* 0x79E8 */ SoundBankTocEntry e[1];
} SoundBankToc;
extern SoundBankSlotView sound_slots_base_003A1638[];
extern SoundBankToc disc_toc_003A1638[];
/* Starts loading sound bank idx from disc into bank slot idx + 1, or clears that slot if the
   table of contents has no such bank. */
void sound_bank_load_entry(s32 bank) {
    SoundBankToc *toc = disc_toc_003A1638;
    s32 sector = toc->e[bank].sector;
    SoundBankSlotView *sound;
    u32 *slots;
    if (sector) {
        sound = sound_slots_base_003A1638;
        slots = sound->b;
        sound->a[bank + 1] = 0xFFFFFFFF;
        ((void (*)(s32, s32, void *, unsigned long))snd_bank_load_async)(sector + toc->unk_79A4, 0, sound_load_store_handle, (u32)(slots + bank));
    } else {
        sound_slots_base_003A1638->a[bank + 1] = 0;
    }
}
/* localdecomp:end func_003A1638 */

/* localdecomp:start func_003A16D0 */
extern StreamState sound_stream_state_003A16D0;
extern void sound_stream_setup_command(void);
extern void disc_callback_install(void);

/* Resets the sound and streaming state, with no music track or stream sound queued, then runs
   the low-level set-up and installs the disc read callback. */
void stream_state_init(void) {
    s32 none = -1;
    sound_stream_state_003A16D0.unk_40[0] = 0x20;
    sound_stream_state_003A16D0.unk_40[1] = 0;
    sound_stream_state_003A16D0.unk_40[2] = 0;
    sound_stream_state_003A16D0.unk_40[3] = 0;
    sound_stream_state_003A16D0.channels[0].handle = 0;
    sound_stream_state_003A16D0.channels[0].state = 0;
    sound_stream_state_003A16D0.channels[1].handle = 0;
    sound_stream_state_003A16D0.channels[1].state = 0;
    sound_stream_state_003A16D0.channels[3].handle = 0;
    sound_stream_state_003A16D0.channels[3].state = 0;
    sound_stream_state_003A16D0.voice_request = none;
    sound_stream_state_003A16D0.queued_track = none;
    sound_stream_setup_command();
    disc_callback_install();
}
/* localdecomp:end func_003A16D0 */

/* localdecomp:start func_003A1730 */
extern void CdSetReadCallback(void (*)());
extern void disc_read_done_callback();
 
/* Installs `disc_read_done_callback` as the disc drive's completion callback. */
void disc_callback_install(void) {
    CdSetReadCallback(disc_read_done_callback);
}
/* localdecomp:end func_003A1730 */

/* localdecomp:start func_003A1750 */
/* Writes the volume group for a stream sound to group: 6 for sound ids from 6000 up, otherwise
   2. */
void stream_sound_group(s32 sound_id, s32 *group) {
    if (sound_id >= 0x1770) {
        *group = 6;
    } else {
        *group = 2;
    }
}
/* localdecomp:end func_003A1750 */

/* localdecomp:start func_003A1770 */
extern BankLoadStoreCallbackView disc_toc_003A1770;
extern StreamLanguageSectors D_1DBC0[];
extern StreamLanguageSectors D_169E60[];
extern StreamLanguageSectors D_169E64[];
extern StreamLanguageSectors D_1DBC4[];
extern struct DisplayIs50hz display_is_50hz;

typedef struct {
    /* 0x00 */ s32 offset;
    /* 0x04 */ u8 pad_04[0x4];
} Raw1DBC0Entry;


/* Looks up where stream sound id lies on disc. The id's thousands pick the table, and some
   tables depend on the byte at `display_is_50hz`+0xB7 (probably the language); main_sector and
   second_sector are left 0 when there is no such stream. */
void stream_sound_locate(s32 sound_id, s32 *main_sector, s32 *second_sector) {
    *main_sector = 0;
    *second_sector = 0;
    if (sound_id >= 7000) {
        s32 offset;
        s32 language = display_is_50hz.language;
        if (language) language--;
        offset = *(disc_toc_003A1770.a.t[language] - 7000 + sound_id);
        if (offset) *main_sector = offset + disc_toc_003A1770.g.base;
    } else if (sound_id >= 6000) {
        s32 offset;
        s32 language = display_is_50hz.language;
        if (language) language--;
        language -= 6000;
        offset = disc_toc_003A1770.b.e[sound_id + language].offset;
        if (offset) *main_sector = disc_toc_003A1770.b.base + offset;
    } else if (sound_id >= 5000) {
        s32 offset;
        offset = disc_toc_003A1770.c.t[sound_id - 5000].offset;
        if (offset) *main_sector = disc_toc_003A1770.d.base + offset;
    } else if (sound_id >= 4000) {
        s32 offset;
        offset = ((Raw1DBC0Entry *)&D_1DBC0[sound_id])[display_is_50hz.language].offset;
        if (offset) {
            s32 second_offset;
            *main_sector = disc_toc_003A1770.d.base + offset;
            second_offset = D_1DBC4[sound_id].l[display_is_50hz.language].offset;
            if (second_offset) *second_sector = disc_toc_003A1770.d.base + second_offset;
        }
    } else if (sound_id >= 3000) {
        s32 offset;
        offset = disc_toc_003A1770.b.e[sound_id - 3000].offset;
        if (offset) *main_sector = disc_toc_003A1770.b.base + offset;
    } else if (sound_id >= 2000) {
        s32 offset;
        s32 language = display_is_50hz.language;
        if (language) language--;
        language -= 2000;
        offset = disc_toc_003A1770.b.e[sound_id + language].offset;
        if (offset) *main_sector = disc_toc_003A1770.b.base + offset;
    } else if (sound_id >= 1000) {
        s32 offset;
        s32 language = display_is_50hz.language;
        if (language) language--;
        language -= 1000;
        offset = disc_toc_003A1770.g.t[sound_id + language];
        if (offset) *main_sector = disc_toc_003A1770.g.base + offset;
    } else {
        s32 offset;
        offset = ((DataEntry *)&D_169E60[sound_id])[display_is_50hz.language].offset;
        if (offset) {
            s32 second_offset;
            *main_sector = disc_toc_003A1770.h.base + offset;
            second_offset = D_169E64[sound_id].l[display_is_50hz.language].offset;
            if (second_offset) *second_sector = disc_toc_003A1770.h.base + second_offset;
        }
    }
}
/* localdecomp:end func_003A1770 */

/* localdecomp:start func_003A19D0 */
#include "vu0.h"
typedef union {
    vu0_q q;
    f32 f[4];
} StreamSoundPosition;
typedef struct {
    /* 0x00 */ u32 h;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 volume;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11[3];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ s32 moby;
    /* 0x20 */ StreamSoundPosition unk_20;
    /* 0x30 */ vu0_q unk_30;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[0x14];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u8 unk_5C[0x24];
} StreamSoundSlot;
typedef struct {
    /* 0x000 */ u8 pad[0xC0];
    /* 0x0C0 */ StreamSoundSlot r[1];
} StreamSoundSlotTable;
typedef struct {
    /* 0x00 */ u32 h;
    /* 0x04 */ s16 sound_id;
    /* 0x06 */ s16 volume;
    /* 0x08 */ s16 flags;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 moby;
    /* 0x20 */ s32 slot;
    /* 0x24 */ s32 unk_24;
} StreamSoundChannel;
typedef struct {
    /* 0x00 */ u8 p[0x1A];
    /* 0x1A */ s16 unk_1A;
} G_003A19D0;
extern StreamSoundSlotTable sound_slots_base_003A19D0;
__asm__(".extern D_001D6DC0_003A19D0, 8");
extern G_003A19D0 D_001D6DC0_003A19D0[] __attribute__((section(".sdata")));
extern void stream_sound_locate(s32, s32 *, s32 *);
extern void stream_sound_group(s32, s32 *);
extern s32 sound_find_free_slot(s32);
extern void stream_voice_started_callback(s32, long);
extern void snd_queue_command_2c_short(long,long,s32,s32,s16,s32,s32,s32,s32,s32,void*,unsigned long);
/* Starts stream sound sound_id into the given channel: takes a free sound slot, places it at the
   source moby (1 unit up) if there is one, and asks for the stream. Does nothing if the channel
   is busy, the sound has no data or no slot is free. */
void stream_voice_start(s32 sound_id, s32 flags, s32 moby, s32 *channel_words, s32 volume) {
    StreamSoundChannel *channel = (StreamSoundChannel *)channel_words;
    s32 main_sector, second_sector, volume_group;
    s32 slot, j, n;
    G_003A19D0 *entry;
    /* A non-zero handle means the channel is in use; -1 marks a request that has not come back
       yet. */
    if (channel->h != 0) return;
    stream_sound_locate(sound_id, &main_sector, &second_sector);
    stream_sound_group(sound_id, &volume_group);
    if (main_sector == 0) return;
    slot = sound_find_free_slot(moby);
    if (slot == -1) return;
    j = slot;
    channel->h = 0xFFFFFFFF;
    channel->sound_id = sound_id;
    channel->unk_0A = 1;
    channel->unk_14 = 10;
    channel->unk_18 = 0xBB80;
    channel->unk_24 = 0x258;
    channel->flags = flags;
    channel->volume = volume;
    channel->unk_10 = 0;
    channel->moby = moby;
    entry = D_001D6DC0_003A19D0;
    channel->slot = slot;
    sound_slots_base_003A19D0.r[slot].unk_0A = -1;
    sound_slots_base_003A19D0.r[slot].volume = volume;
    sound_slots_base_003A19D0.r[slot].unk_08 = entry->unk_1A;
    sound_slots_base_003A19D0.r[slot].unk_04 = entry;
    sound_slots_base_003A19D0.r[slot].moby = moby;
    sound_slots_base_003A19D0.r[slot].unk_40 = 0;
    qzero(&sound_slots_base_003A19D0.r[slot].unk_30);
    n = 0;
    if (moby != 0) {
        sound_slots_base_003A19D0.r[slot].unk_20.q = *(vu0_q *)&((struct Moby *)moby)->position;
        sound_slots_base_003A19D0.r[slot].unk_20.f[2] += 1.0f;
    } else {
        n = 0x11;
        qzero(&sound_slots_base_003A19D0.r[slot].unk_20.q);
    }
    sound_slots_base_003A19D0.r[j].unk_58 = n;
    sound_slots_base_003A19D0.r[j].unk_10 = 8;
    sound_slots_base_003A19D0.r[j].unk_0E = 0;
    sound_slots_base_003A19D0.r[j].unk_14 = 0;
    sound_slots_base_003A19D0.r[j].h = 0xFFFFFFFF;
    snd_queue_command_2c_short(main_sector, second_sector, 0, 0, channel->volume, 0, volume_group, 0, 0, 1, stream_voice_started_callback, (u32)channel);
}
/* localdecomp:end func_003A19D0 */

/* localdecomp:start func_003A1B98 */
extern void fill_words(void *, s32, s32);
extern void copy_memory_aligned(u8 *, u8 *, s32);
extern void snd_queue_command_2e(s32);
extern StreamState sound_stream_state_003A1B98[];
/* If the dialogue channel is idle and the queued one is ready, moves the queued channel into it
   and starts playback. Returns 1 if it did. */
s32 stream_voice_play_preloaded(void) {
    StreamState *sound = sound_stream_state_003A1B98;

    if (sound->channels[1].state == 0 && sound->channels[2].state == 3) {
        if (sound->channels[2].handle != 0) {
            copy_memory_aligned((u8 *)&sound->channels[1].handle, (u8 *)&sound->channels[2].handle, 0x28);
            fill_words(&sound->channels[2].handle, 0, 0x28);
            sound->channels[2].track = -1;
            sound->channels[2].slot = -1;
            snd_queue_command_2e(sound->channels[1].handle);
            sound->channels[1].state = 4;
            return 1;
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_003A1B98 */

/* localdecomp:start func_003A1C38 */
extern StreamState sound_stream_state_003A1C38;
extern SoundBankLoadGlobalView disc_toc_003A1C38;
extern void music_started_callback(s32, long);
/* Starts preparing music track track on the main music channel, reading the track's two disc
   locations from the table of contents; the channel is ready when the callback comes. Does
   nothing if the channel is busy or the track has no data. */
void music_start_track(s32 track, s32 flags, s32 volume) {
 long first_sector, second_sector;
 if (sound_stream_state_003A1C38.channels[0].handle == 0) {
 if (disc_toc_003A1C38.e[track].a != 0) {
sound_stream_state_003A1C38.channels[0].handle = 0xFFFFFFFF;
sound_stream_state_003A1C38.channels[0].state = 1;
sound_stream_state_003A1C38.channels[0].track = track;
sound_stream_state_003A1C38.channels[0].volume = volume;
second_sector = disc_toc_003A1C38.e[track + 1].a + disc_toc_003A1C38.base;
first_sector = disc_toc_003A1C38.e[track].a + disc_toc_003A1C38.base;
sound_stream_state_003A1C38.channels[0].flags = flags;
sound_stream_state_003A1C38.channels[0].position = 10;
sound_stream_state_003A1C38.channels[0].time_left = 0xBB80;
sound_stream_state_003A1C38.channels[0].crossfade = 0;
snd_queue_command_2c_short((s32)first_sector, (s32)second_sector, 0, 0, volume, 0, 1, 0, 0, 1, music_started_callback, (u32)&sound_stream_state_003A1C38.channels[0].handle);
}}}
/* localdecomp:end func_003A1C38 */

/* localdecomp:start func_003A1D30 */
typedef struct {
    /* 0x0000 */ u8 unk_00[0x7A04 + DISC_TOC_SHIFT];
    /* 0x7A04 */ s32 unk_7A04;
    /* 0x7A08 */ s32 t[1];
} S_160_8A8;
extern StreamState sound_stream_state_003A1D30;
extern S_160_8A8 disc_toc_003A1D30;
extern void music_primary_start_callback();
/* Starts music track track on the main music channel. Does nothing if track is negative, the
   channel is busy or the track has no data. */
void music_restart_track(s32 track, s32 flags, s32 volume) {
 long first_sector, second_sector; s32 offset;
 if (track >= 0) { if (sound_stream_state_003A1D30.channels[0].handle == 0) { offset = disc_toc_003A1D30.t[track*2]; if (offset != 0) {
sound_stream_state_003A1D30.channels[0].track = track;
first_sector = offset + disc_toc_003A1D30.unk_7A04;
sound_stream_state_003A1D30.channels[0].handle = 0xFFFFFFFF;
sound_stream_state_003A1D30.channels[0].state = 1;
sound_stream_state_003A1D30.channels[0].flags = flags;
sound_stream_state_003A1D30.channels[0].position = 10;
sound_stream_state_003A1D30.channels[0].volume = volume;
sound_stream_state_003A1D30.channels[0].time_left = 0xBB80;
sound_stream_state_003A1D30.channels[0].crossfade = 0;
second_sector = disc_toc_003A1D30.t[(track+1)*2] + disc_toc_003A1D30.unk_7A04;
snd_queue_command_2c_short((s32)first_sector, (s32)second_sector, 0, 0, volume, 0, 1, 0, 0, 0, music_primary_start_callback, (unsigned long)((long)&sound_stream_state_003A1D30.channels[0].handle << 0x20) >> 0x20);
}}}}
/* localdecomp:end func_003A1D30 */

/* localdecomp:start func_003A1E28 */
typedef struct { u8 unk_00[0x7A04 + DISC_TOC_SHIFT]; s32 base; struct { s32 a; s32 b; } e[1]; } S_160C40_39C9A0;
extern StreamState sound_stream_state_003A1E28;
extern S_160C40_39C9A0 disc_toc_003A1E28;
extern void music_primary_replace_callback();
/* Asks for track track to take over from the music now playing on the main channel, passing the
   current handle so the stream follows it. Does nothing if that channel is empty, still waiting
   or already being replaced. */
void music_queue_next_part(s32 track, s32 flags, s32 volume) {
    u32 handle; long first_sector, second_sector;
    if (sound_stream_state_003A1E28.channels[0].state != 9) {
        handle = sound_stream_state_003A1E28.channels[0].handle;
        if (handle != 0) {
          if (handle != 0xFFFFFFFFu) {
            if (disc_toc_003A1E28.e[track + 1].a != 0) {
                sound_stream_state_003A1E28.channels[0].track = track;
                second_sector = disc_toc_003A1E28.e[track + 2].a + disc_toc_003A1E28.base;
                sound_stream_state_003A1E28.channels[0].state = 9;
                first_sector = disc_toc_003A1E28.e[track + 3].a + disc_toc_003A1E28.base;
                sound_stream_state_003A1E28.channels[0].position = 10;
                sound_stream_state_003A1E28.channels[0].time_left = 0xBB80;
                sound_stream_state_003A1E28.channels[0].volume = volume;
                sound_stream_state_003A1E28.channels[0].flags = flags;
                sound_stream_state_003A1E28.channels[0].crossfade = 0;
                snd_queue_command_2c_short((s32)first_sector, (s32)second_sector, 0, 0, volume, 0, 1, handle, 0, (flags & 1) << 2, music_primary_replace_callback, (u32)&sound_stream_state_003A1E28.channels[0].handle);
            }
          }
        }
    }
}
/* localdecomp:end func_003A1E28 */

/* localdecomp:start func_003A1F40 */
extern u8 sound_stream_state_003A1F40[];
extern int snd_queue_command_2c(int, int, int, int, int, int, int, int, int, int,
                         void (*)(int, long), unsigned long);
extern void music_transition_start_callback(int, long);

/* Starts the single stream at table entry index on the second music channel, used for the
   transition between tracks, and records track as its track number. Returns 1 if started, 0 if
   the channel is busy or there is no data. */
int music_start_transition(int track, int index, int flags, int volume)
{
    StreamState *sound = (StreamState *)sound_stream_state_003A1F40;
    StreamStartFromTableSoundTable *toc;
    long sector;
    int offset;
    if (sound->channels[3].handle == 0) {
        toc = (StreamStartFromTableSoundTable *)disc_toc;
        offset = toc->entries[index].offset;
        if (offset) {
            sound->channels[3].flags = flags;
            sound->channels[3].handle = 0xffffffffU;
            sound->channels[3].track = track;
            sound->channels[3].position = 10;
            sound->channels[3].time_left = 48000;
            sound->channels[3].state = 1;
            sound->channels[3].crossfade = 1;
            sound->channels[3].volume = volume;
            sector = offset + toc->base;
            snd_queue_command_2c(sector, 0, 0, 0, (short)volume, 0, 1, 0, 0, 32,
                          music_transition_start_callback, (unsigned int)&sound->channels[3]);
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_003A1F40 */

extern StreamState sound_stream_state_003A2028;
extern s32 stream_stopping_all_003A2028;
extern s32 D_001D9FF0_003A2028;
extern s32 snd_Pump_003A2028();
extern void func_13CA28(void);
extern void snd_queue_command_34();
extern s32 sce_gs_sync_v(s32);
extern void snd_send_sync_command_36();
/* localdecomp:start func_003A2028 */
/* from frontbin's `stream_stop_all` (its twin); the struct, `sound_stream_state_003A2028`, `stream_stopping_all_003A2028`,
   D_001D9FF0_003A2028 and the callees are declared by the source file right above the marker. */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro). */
extern s32 D_001D9FF0_003A2028_lui;
__asm__(".extern D_001D9FF0_003A2028_lui, 16");
__asm__(".extern D_001D6DB8_003A2028, 4");
/* Stops all streaming: waits up to 180 vblanks for the sound library to finish, stops the
   streams and clears every channel. A queued music track is kept as the main channel's track
   number. */
void stream_stop_all(void) {
    StreamState *sound;
    s32 frames_left;
    stream_stopping_all_003A2028 = 1;
    D_001D9FF0_003A2028 = 0xB4;
    func_13CA28();
    snd_queue_command_34();
    while (snd_Pump_003A2028() != 0) {
        sce_gs_sync_v(0);
        frames_left = D_001D9FF0_003A2028_lui;
        if (frames_left == 0) {
            break;
        }
        D_001D9FF0_003A2028_lui = frames_left - 1;
    }
    snd_send_sync_command_36(1);
    sound = &sound_stream_state_003A2028;
    sound->channels[0].state = 0;
    sound->channels[0].flags = 0;
    sound->channels[0].handle = 0;
    if (sound->queued_track != -1) {
        sound->channels[0].track = sound->queued_track;
    }
    sound->channels[1].state = 0;
    sound->channels[1].flags = 0;
    sound->channels[1].handle = 0;
    sound->channels[2].state = 0;
    sound->channels[2].flags = 0;
    sound->channels[2].handle = 0;
    sound->channels[3].state = 0;
    sound->channels[3].flags = 0;
    sound->channels[3].handle = 0;
    sound->track_change_step = 0;
    sound->queued_track = -1;
    sound->queued_transition = -1;
    stream_stopping_all_003A2028 = 0;
}
/* localdecomp:end func_003A2028 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A20F8);


/* localdecomp:start func_003A2100 */

// Apply a single-zero address suffix identity here
extern StreamState sound_stream_state_003A2100;

/* Sets the pause word of the two music channels and the dialogue channel to 4, which clears a
   pause so the channel update resumes them. */
void stream_resume(void) {
    // Route assignments to point directly to the single-zero alias target
    sound_stream_state_003A2100.channels[0].control = 4;
    sound_stream_state_003A2100.channels[3].control = 4;
    sound_stream_state_003A2100.channels[1].control = 4;
}
/* localdecomp:end func_003A2100 */

/* localdecomp:start func_003A2120 */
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
/* Per-frame update of one stream channel: carries out a requested stop, pauses or resumes it
   from the 0x8000 bit of its pause word, and otherwise asks the sound library for its position,
   remaining time and whether it is still alive. */
void stream_channel_update(StreamPollChannel *channel) {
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
/* localdecomp:end func_003A2120 */

/* localdecomp:start func_003A2330 */
extern StreamState sound_stream_state_003A2330;
__asm__(".extern D_001D6DB0, 4");
__asm__(".extern D_001D6DB4, 4");
extern f32 stream_music_volume;
extern f32 stream_sound_volume;
extern s32 timer_tick(void *);
extern void stream_voice_start(s32, s32, s32, s32 *, s32);
extern s32 snd_queue_command_21(s32, s32, s32, s32, s32, s32, void *, long);
extern void snd_queue_command_21_no_callback(s32, s32, s32, s32, s32, s32);
extern s32 sound_set_volume(u32, s32);
extern s32 snd_CheckLoadInProgress(s32);
/* Per-frame update of music and stream sounds: starts or replaces the main music, steps the
   crossfade to a queued track, starts a requested stream sound, applies the volume settings,
   updates the four channels and handles finished or failed disc reads. */
void stream_update(void) {
    s32 volume;
    s16 read_state;
    if (sound_stream_state_003A2330.suspended != 0) return;
    if (!(sound_stream_state_003A2330.channels[0].control & 0x8000) && !(sound_stream_state_003A2330.channels[0].state & 0x8000)) {
        if (sound_stream_state_003A2330.channels[0].handle == 0 && (sound_stream_state_003A2330.channels[0].flags & 1) && sound_stream_state_003A2330.queued_track == -1) {
            music_restart_track(sound_stream_state_003A2330.channels[0].track, sound_stream_state_003A2330.channels[0].flags, sound_stream_state_003A2330.channels[0].volume);
        } else if (sound_stream_state_003A2330.channels[0].handle != 0 && sound_stream_state_003A2330.channels[0].handle != 0xFFFFFFFF && sound_stream_state_003A2330.channels[0].state == 8) {
            music_queue_next_part(sound_stream_state_003A2330.channels[0].track, sound_stream_state_003A2330.channels[0].flags, sound_stream_state_003A2330.channels[0].volume);
        }
    }
    if (timer_tick(&sound_stream_state_003A2330.change_delay) != 0 && sound_stream_state_003A2330.queued_track != -1 && sound_stream_state_003A2330.track_change_step == 0) {
        if (sound_stream_state_003A2330.channels[0].track != sound_stream_state_003A2330.queued_track) {
        if (sound_stream_state_003A2330.queued_transition == -1) {
            if (sound_stream_state_003A2330.channels[0].state & 0x8000) {
                sound_stream_state_003A2330.track_change_step = 3;
                sound_stream_state_003A2330.channels[0].state = 5;
            } else {
                sound_stream_state_003A2330.fade_length = 12;
                sound_stream_state_003A2330.channels[3].time_left = 12;
                sound_stream_state_003A2330.track_change_step = 6;
            }
            sound_stream_state_003A2330.change_delay = 250;
        } else if (music_start_transition(sound_stream_state_003A2330.queued_track, sound_stream_state_003A2330.queued_transition, sound_stream_state_003A2330.channels[0].flags, sound_stream_state_003A2330.channels[0].volume) != 0) {
            sound_stream_state_003A2330.change_delay = 0x15E;
        }
        } else sound_stream_state_003A2330.queued_track = -1;
    }
    if (sound_stream_state_003A2330.voice_request >= 0) {
        if (sound_stream_state_003A2330.channels[2].handle == 0) {
            stream_voice_start(sound_stream_state_003A2330.voice_request, 0, sound_stream_state_003A2330.voice_request_moby, &sound_stream_state_003A2330.channels[2].handle, 0x400);
            sound_stream_state_003A2330.voice_request_moby = 0;
            sound_stream_state_003A2330.voice_request = -1;
        } else if (sound_stream_state_003A2330.channels[2].state != 6 && sound_stream_state_003A2330.channels[2].state != 7) {
            sound_stream_state_003A2330.channels[2].state = 5;
        }
    }
    if (sound_stream_state_003A2330.channels[0].state != 9 && sound_stream_state_003A2330.channels[0].handle != 0xFFFFFFFF && !(sound_stream_state_003A2330.channels[0].control & 0x8000) && !(sound_stream_state_003A2330.channels[0].state & 0x8000)
        && (sound_stream_state_003A2330.queued_transition == -1 || (!(sound_stream_state_003A2330.channels[3].control & 0x8000) && !(sound_stream_state_003A2330.channels[3].state & 0x8000)))) {
        /* Crossfade phase: 6 and 2 fade the main track out, 3 loads the queued one, 4 and 5 wait
           for the transition track to end. */
        switch (sound_stream_state_003A2330.track_change_step) {
        case 6: {
            u32 handle = sound_stream_state_003A2330.channels[0].handle;
            sound_stream_state_003A2330.channels[0].handle = 0xFFFFFFFF;
            snd_queue_command_21(handle, 5, sound_stream_state_003A2330.channels[0].volume * sound_stream_state_003A2330.channels[3].time_left / sound_stream_state_003A2330.fade_length, 0, 0, 0, stream_poll_callback, (long)&sound_stream_state_003A2330.channels[0].handle);
            if (timer_tick(&sound_stream_state_003A2330.channels[3].time_left) != 0) {
                sound_stream_state_003A2330.track_change_step = 3;
                sound_stream_state_003A2330.channels[0].state = 5;
            }
            break;
        }
        case 2: {
            s32 faded_volume = sound_stream_state_003A2330.channels[0].volume * (sound_stream_state_003A2330.fade_length - (sound_stream_state_003A2330.fade_start - sound_stream_state_003A2330.channels[3].time_left)) / sound_stream_state_003A2330.fade_length;
            if (faded_volume <= 0 || !((sound_stream_state_003A2330.channels[3].state == 4 && sound_stream_state_003A2330.channels[3].crossfade != 0) || sound_stream_state_003A2330.channels[3].handle != 0) || sound_stream_state_003A2330.channels[0].handle == 0) {
                sound_stream_state_003A2330.track_change_step = 3;
                sound_stream_state_003A2330.channels[0].state = 5;
            } else if (sound_stream_state_003A2330.channels[0].state != 9) {
                u32 handle = sound_stream_state_003A2330.channels[0].handle;
                sound_stream_state_003A2330.channels[0].handle = 0xFFFFFFFF;
                snd_queue_command_21(handle, 5, faded_volume, 0, 0, 0, stream_poll_callback, (long)&sound_stream_state_003A2330.channels[0].handle);
            }
            break;
        }
        case 3:
            if (sound_stream_state_003A2330.channels[0].state == 0 && (sound_stream_state_003A2330.channels[3].crossfade != 0 || sound_stream_state_003A2330.channels[3].handle == 0)) {
                music_start_track(sound_stream_state_003A2330.queued_track, sound_stream_state_003A2330.channels[0].flags, sound_stream_state_003A2330.channels[0].volume);
                sound_stream_state_003A2330.queued_track = -1;
                sound_stream_state_003A2330.track_change_step = 4;
            }
            break;
        case 4:
            if (sound_stream_state_003A2330.channels[0].state == 3 && (sound_stream_state_003A2330.channels[3].time_left < sound_stream_state_003A2330.fade_length || sound_stream_state_003A2330.channels[3].state != 4 || (sound_stream_state_003A2330.channels[3].crossfade == 0 && sound_stream_state_003A2330.channels[3].handle == 0))) {
                snd_queue_command_2e(sound_stream_state_003A2330.channels[0].handle);
                sound_stream_state_003A2330.channels[0].state = 8;
                sound_stream_state_003A2330.track_change_step = 5;
            }
            break;
        case 5:
            if (sound_stream_state_003A2330.channels[3].state != 4 || sound_stream_state_003A2330.channels[3].crossfade == 0) sound_stream_state_003A2330.track_change_step = 0;
            break;
        }
    }
    {
        StreamUpdateChannel *channel;
        volume = stream_music_volume * 1024.0f;
        channel = &sound_stream_state_003A2330.channels[0];
        if (channel->st == 4 && sound_stream_state_003A2330.channels->handle != 0xFFFFFFFF) snd_queue_command_21_no_callback(sound_stream_state_003A2330.channels->handle, 1, volume, 0, 0, 0);
        volume = stream_sound_volume * 1024.0f;
        channel = &sound_stream_state_003A2330.channels[1];
        if (channel->st == 4 && channel->h != 0xFFFFFFFF && channel->slot != -1) sound_set_volume(channel->slot, volume);
    }
    stream_channel_update((void *)&sound_stream_state_003A2330.channels[0].handle);
    stream_channel_update((void *)&sound_stream_state_003A2330.channels[3].handle);
    stream_channel_update((void *)&sound_stream_state_003A2330.channels[1].handle);
    stream_channel_update((void *)&sound_stream_state_003A2330.channels[2].handle);
    if (sound_stream_state_003A2330.channels[2].state == 2 && sound_stream_state_003A2330.channels[2].timer < 0) {
        if (sound_stream_state_003A2330.channels[1].state != 6 && sound_stream_state_003A2330.channels[1].state != 7) sound_stream_state_003A2330.channels[1].state = 5;
        if (sound_stream_state_003A2330.channels[2].state != 6 && sound_stream_state_003A2330.channels[2].state != 7) sound_stream_state_003A2330.channels[2].state = 5;
    } else {
        sound_stream_state_003A2330.channels[2].timer--;
    }
    if (sound_stream_state_003A2330.read_break != 0) {
        if (snd_CheckLoadInProgress(1) == 0) {
            sound_stream_state_003A2330.read_status = 0;
            sound_stream_state_003A2330.read_break = 0;
            if (sound_stream_state_003A2330.read_callback != 0) {
                void (*callback_fn)(s32, s32) = sound_stream_state_003A2330.read_callback;
                s32 a = sound_stream_state_003A2330.read_callback_arg;
                sound_stream_state_003A2330.read_callback = 0;
                sound_stream_state_003A2330.read_callback_arg = 0;
                callback_fn(a, 0);
            }
        }
    } else {
        read_state = sound_stream_state_003A2330.read_status;
        if (read_state == 2) {
            sound_stream_state_003A2330.read_status = 0;
            disc_read_start(sound_stream_state_003A2330.read_dest, sound_stream_state_003A2330.read_sector, sound_stream_state_003A2330.read_count);
            if (sound_stream_state_003A2330.read_status == 0) sound_stream_state_003A2330.read_status = read_state;
        }
    }
}
/* localdecomp:end func_003A2330 */

/* localdecomp:start func_003A2958 */
extern StreamState sound_stream_state_003A2958[];
extern s32 CdStopRead(void);
/* If a disc read is under way, asks the drive to stop it and marks the read as aborted. */
void disc_read_cancel(void) {
    if (sound_stream_state_003A2958->read_status != 0) {
        CdStopRead();
        sound_stream_state_003A2958->read_break = 1;
    }
}
/* localdecomp:end func_003A2958 */

/* localdecomp:start func_003A2998 */
s32 cd_start_read_short(s32, s32, s32, void *);             /* extern */
extern StreamState sound_stream_state_003A2998[];

/* Starts reading count sectors from sector into buffer without waiting. Returns the size in
   bytes, or 0 if a read is already under way, count is 0 or the drive refuses. */
s32 disc_read_start(s32 buffer, s32 sector, s32 count) {
    if ((sound_stream_state_003A2998->read_status == 0) && (count != 0)) {
        sound_stream_state_003A2998->read_callback = 0;
        sound_stream_state_003A2998->read_callback_arg = 0;
        if (cd_start_read_short(sector, count, buffer, &sound_stream_state_003A2998->unk_40) != 0) {
            sound_stream_state_003A2998->read_dest = buffer;
            sound_stream_state_003A2998->read_status = 1;
            sound_stream_state_003A2998->read_sector = sector;
            sound_stream_state_003A2998->read_count = count;
            return count << 0xB;
        }
    }
    return 0;
}
/* localdecomp:end func_003A2998 */

/* localdecomp:start func_003A2A30 */
extern s32 sound_stream_state_003A2A30[];
/* Starts an asynchronous disc read like `disc_read_start` and, if it started, records a completion
   callback and its argument. Returns the size in bytes, or 0. */
s32 disc_read_start_callback(s32 buffer, s32 sector, s32 count, s32 callback_fn, s32 callback_arg) {
    s32 size = disc_read_start(buffer, sector, count);
    if (size != 0) {
    sound_stream_state_003A2A30[6] = callback_fn;
    sound_stream_state_003A2A30[7] = callback_arg;
    }
    return size;
}
/* localdecomp:end func_003A2A30 */

extern void cd_start_read();
extern void func_0013CA28();
extern void snd_Pump();
/* localdecomp:start func_003A2A80 */
extern struct DiscReadDefaultMode disc_read_default_mode[];
extern u8 disc_read_spindle_mode;
__asm__(".extern D_001D52E0_003A2A80, 16");
extern s32 transition_load_wait_frames;
__asm__(".extern D_001D4D00_003A2A80, 16");
extern s32 D_001D4D04_003A2A80;
__asm__(".extern D_001D4D04_003A2A80, 4");
extern void cd_start_read(s32, s32, s32, struct DiscReadDefaultMode *);
extern void func_0013CA28(void);
extern void snd_Pump(void);

/* Reads count sectors from sector into buffer and pumps the sound library once, using the
   default read mode with the speed byte from `disc_read_spindle_mode`. Returns 1. */
s32 disc_read_blocking(s32 buffer, s32 sector, s32 count)
{
    struct DiscReadDefaultMode mode = disc_read_default_mode[0];
    mode.unk_01 = disc_read_spindle_mode;
    transition_load_wait_frames = 0;
    D_001D4D04_003A2A80 = 0;
    cd_start_read(sector, count, buffer, &mode);
    func_0013CA28();
    snd_Pump();
    return 1;
}
/* localdecomp:end func_003A2A80 */

/* localdecomp:start func_003A2AF0 */
extern s32 disc_read_update(s32);
/* Reads count sectors from sector into buffer, waiting both for any earlier read and for this
   one. Returns what `disc_read_start` returned. */
s32 disc_read(s32 buffer, s32 sector, s32 count) {
    s32 size;
    disc_read_update(1);
    size = disc_read_start(buffer, sector, count);
    disc_read_update(1);
    return size;
}
/* localdecomp:end func_003A2AF0 */

/* localdecomp:start func_003A2B50 */
extern StreamState sound_stream_state_003A2B50;
extern void func_13CA28();
extern s32 snd_Pump_short(void);
extern void func_13CA20();
extern void spin_delay();
/* Runs the stream update and pumps the sound library once; with wait non-zero it repeats until
   no disc read is under way. Returns the read state. */
s32 disc_read_update(s32 wait) {
    if (wait) {
        do {
            stream_update();
            func_13CA28();
            snd_Pump_short();
            func_13CA20();
            if (sound_stream_state_003A2B50.read_status == 0) break;
            spin_delay(0x2710);
        } while (sound_stream_state_003A2B50.read_status != 0);
    } else {
        stream_update();
        func_13CA28();
        snd_Pump_short();
        func_13CA20();
    }
    return sound_stream_state_003A2B50.read_status;
}
/* localdecomp:end func_003A2B50 */

/* localdecomp:start func_003A2BF8 */
s32 flush_cache_syscall(s32);                       /* extern */
s32 CdGetLoadStatus();                                  /* extern */
extern StreamState sound_stream_state_003A2BF8[];

/* Disc drive callback; acts only when reason is 1 (a read finished). On a drive error it marks
   the read for retry, otherwise it ends the read and calls the recorded callback with its
   argument and 1, or 0 if the read was aborted. */
void disc_read_done_callback(s32 reason) {
    s32 (*callback_fn)(s32, s32);
    s32 callback_arg;
    s32 succeeded;

    if (reason == 1) {
        if (sound_stream_state_003A2BF8->read_status == 0) {
            sound_stream_state_003A2BF8->read_callback = 0;
            sound_stream_state_003A2BF8->read_callback_arg = 0;
            return;
        }
        if (CdGetLoadStatus() != 0) {
            sound_stream_state_003A2BF8->read_status = 2;
            return;
        }
        flush_cache_syscall(0);
        callback_fn = (s32 (*)(s32, s32))sound_stream_state_003A2BF8->read_callback;
        sound_stream_state_003A2BF8->read_status = 0;
        succeeded = sound_stream_state_003A2BF8->read_break == 0;
        sound_stream_state_003A2BF8->read_break = 0U;
        if (callback_fn != 0) {
            callback_arg = sound_stream_state_003A2BF8->read_callback_arg;
            sound_stream_state_003A2BF8->read_callback = 0;
            sound_stream_state_003A2BF8->read_callback_arg = 0;
            callback_fn(callback_arg, succeeded);
        }
    }
}
/* localdecomp:end func_003A2BF8 */

/* localdecomp:start func_003A2C88 */
/* Sound library callback for a channel: moves its state from 2 to 3 (ready) when the result is
   non-zero. */
void music_channel_ready_callback(s32 result, long user_data) {
    s16 *channel = (s16 *)(u32)user_data;
    if (channel != 0 && result != 0 && channel[5] == 2) {
        channel[5] = 3;
    }
}
/* localdecomp:end func_003A2C88 */

/* localdecomp:start func_003A2CB8 */
extern StreamState sound_stream_state;
extern u8 sound_slots_base[];
/* Completion callback for a stream sound: stores the handle in the channel and its sound slot
   and moves the state from 1 to 2. If the stream failed, it requests the queued sound again. */
void stream_voice_started_callback(s32 handle, long user_data) {
    struct StreamVoiceStartedChannel *channel = (struct StreamVoiceStartedChannel *)(s32)user_data;
    s32 slot;
    if (channel == 0) return;
    slot = channel->slot;
    channel->handle = handle;
    if (slot >= 0) { struct SoundSlot *sound_slot = (struct SoundSlot *)(sound_slots_base + (slot << 7)); sound_slot->unk_C0 = handle; };
    if (handle != 0) {
        if (channel->unk_0A == 1) channel->unk_0A = 2;
    } else {
        stream_voice_start(sound_stream_state.channels[2].track, sound_stream_state.channels[2].flags, sound_stream_state.channels[2].moby, &sound_stream_state.channels[2].handle, sound_stream_state.channels[2].volume);
    }
}
/* localdecomp:end func_003A2CB8 */

/* localdecomp:start func_003A2D38 */
extern s32 stream_stopping_all;
extern void music_start_track(s32, s32, s32);
/* Completion callback for preparing a music track: stores the handle and moves the state from 1
   to 2. If it failed, it tries again, unless streams are being stopped. */
void music_started_callback(s32 handle, long user_data) {
    struct StreamVoiceStartedChannel *channel = (struct StreamVoiceStartedChannel *)(s32)user_data;
    if (channel == 0) return;
    *(s32 *)channel = handle;
    if (handle != 0) {
        if (channel->unk_0A == 1) channel->unk_0A = 2;
    } else if (stream_stopping_all == 0) {
        music_start_track(sound_stream_state.channels[0].track, sound_stream_state.channels[0].flags, sound_stream_state.channels[0].volume);
    } else {
        channel->unk_0A = 0;
    }
}
/* localdecomp:end func_003A2D38 */

/* localdecomp:start func_003A2DA8 */
extern s16 stream_crossfade_phase[];
/* Completion callback for the transition track: stores the handle and moves the state from 1 to
   4, starting the crossfade if the channel asks for one. A zero handle idles the channel. */
void music_transition_start_callback(s32 handle, long user_data) {
    struct MusicTransitionStartChannel *channel = (struct MusicTransitionStartChannel *)(s32)user_data;
    if (channel != 0) {
        channel->handle = handle;
        if (handle != 0) {
            if (channel->unk_0A == 1) {
                channel->unk_0A = 4;
                if (channel->unk_10 != 0) {
                    stream_crossfade_phase[0] = 1;
                }
            }
        } else {
            channel->unk_0A = 0;
        }
    }
}
/* localdecomp:end func_003A2DA8 */

/* localdecomp:start func_003A2DF8 */
/* Completion callback for replacing the main track: moves the state from 9 to 4 and starts the
   crossfade if asked. The handle is stored only when its top bit is set; a zero result idles the
   channel. */
void music_primary_replace_callback(s32 handle, long user_data) {
    MusicReplaceChannel *channel = (MusicReplaceChannel *)(s32)user_data;
    if (channel) {
        if (handle < 0) channel->unk_00 = handle;
        if (handle != 0) {
            if (channel->unk_0A == 9) {
                channel->unk_0A = 4;
                if (channel->unk_10) stream_crossfade_phase[0] = 1;
            }
        } else {
            channel->unk_0A = 0;
        }
    }
}
/* localdecomp:end func_003A2DF8 */

/* localdecomp:start func_003A2E50 */
/* Completion callback for starting the main track: stores the handle and moves the state from 1
   to 8, or idles the channel if the handle is 0. */
void music_primary_start_callback(s32 handle, long user_data) {
    struct StreamVoiceStartedChannel *channel = (struct StreamVoiceStartedChannel *)(s32)user_data;
    if (channel == 0) return;
    *(s32 *)channel = handle;
    if (handle != 0) {
        if (channel->unk_0A == 1) channel->unk_0A = 8;
    } else {
        channel->unk_0A = 0;
    }
}
/* localdecomp:end func_003A2E50 */

/* localdecomp:start func_003A2E90 */
/* Status callback: if the channel is still waiting (handle -1), stores the returned handle; a
   zero handle puts the channel in state 7 (finished). */
void stream_poll_callback(s32 handle, long user_data) {
    struct StreamVoiceStartedChannel *channel = (struct StreamVoiceStartedChannel *)(s32)user_data;
    if (channel == 0) return;
    if (*(u32 *)channel == 0xFFFFFFFF) {
        *(s32 *)channel = handle;
        if (handle == 0) channel->unk_0A = 7;
    }
}
/* localdecomp:end func_003A2E90 */

/* localdecomp:start func_003A2ED0 */
/* Sound library callback that stores the value returned (probably the play position) in the word
   at offset 0x14 of the channel. */
void stream_channel_position_callback(s32 value, long user_data) {

    s32 *channel = (s32 *)(u32)user_data;
    if (channel != 0) {
        channel[5] = value;
    }
}
/* localdecomp:end func_003A2ED0 */

/* localdecomp:start func_003A2EE8 */
extern StreamState sound_stream_state_003A2EE8[];
/* Stores a stream's remaining time in its channel. When a crossfade is waiting to start on a
   channel that asks for one, it begins the fade over that time, with a length of a quarter of
   it. */
void music_remaining_time_callback(s32 time_left, long user_data) {
    StreamChannel *channel = (StreamChannel *)(s32)user_data;
    if (channel) {
        channel->time_left = time_left;
        if (channel->crossfade) {
            StreamState *sound = sound_stream_state_003A2EE8;
            if (sound->track_change_step == 1 && time_left != 0) {
                sound->track_change_step = 2;
                sound->fade_start = channel->time_left;
                sound->fade_length = channel->time_left / 4;
            }
        }
    }
}
/* localdecomp:end func_003A2EE8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A2F58);


/* localdecomp:start func_003A2F68 */
extern StreamState sound_stream_state_003A2F68;
extern s32 stream_sound_requests_blocked;
/* Queues stream sound sound_id, coming from moby, to be started by the next stream update.
   Ignored while `stream_sound_requests_blocked` is non-zero. */
void stream_voice_request(s32 sound_id, s32 moby) {
    if (stream_sound_requests_blocked == 0) {
        sound_stream_state_003A2F68.voice_request = sound_id;
        sound_stream_state_003A2F68.voice_request_moby = moby;
    }
}
/* localdecomp:end func_003A2F68 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A2F88);
