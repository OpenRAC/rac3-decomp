#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void mp_load_bank_from_memory(s32, s32);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern void mp_init_streams(void);
extern void mp_load_common_bank(void);
extern void mp_load_level_bank(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_configure_stream_buffers */
void sound_init_vag_streaming(s32, s32, s32, s32);

/* mp_configure_stream_buffers: Request four 0x8000-byte stream buffers during audio setup. */
void mp_configure_stream_buffers(void) {
    sound_init_vag_streaming(4, 0x8000, 0, 1);
}
/* localdecomp:end mp_configure_stream_buffers */

/* localdecomp:start mp_store_bank_handle */
/* mp_store_bank_handle: Store the returned bank handle at the callback address if supplied. */
void mp_store_bank_handle(s32 handle, long address) {

    s32 *destination = (s32 *)(u32)address;
    if (destination != 0) {
        *destination = handle;
    }
}
/* localdecomp:end mp_store_bank_handle */

/* localdecomp:start mp_load_common_bank */
extern s32 mp_store_bank_handle_0028C480();
extern void sound_load_bank_async(s32, s32, void *, unsigned long, s32);
typedef struct { u8 p0[0x79A4]; s32 baseSector; u8 p1[0x10]; s32 bankSector; } CommonBankDisc;
typedef struct { u8 p0[0x90]; u32 commonBank; } CommonBankState;
extern CommonBankDisc mp_disc_directory[];
extern CommonBankState mp_sound_state_0028C480[];
/* mp_load_common_bank: Mark the common sound bank pending and request a disc load with a handle
   callback. */
void mp_load_common_bank(void) {
    mp_sound_state_0028C480[0].commonBank = 0xFFFFFFFF;
    sound_load_bank_async(mp_disc_directory[0].bankSector + mp_disc_directory[0].baseSector, 0, &mp_store_bank_handle_0028C480, (unsigned long) ((long) &mp_sound_state_0028C480[0].commonBank << 0x20) >> 0x20, mp_disc_directory[0].baseSector);
}
/* localdecomp:end mp_load_common_bank */

/* localdecomp:start mp_load_bank_from_memory */
typedef struct { u8 pad[0x90]; u32 handles[1]; } BankSlots;
extern BankSlots mp_sound_state_0028C4D8[];
extern void mp_store_bank_handle();
extern void sound_load_bank_from_ee(s32, void *, unsigned long);
/* mp_load_bank_from_memory: Submit the bank image in memory and arrange for the callback to
   fill the indexed handle. */
void mp_load_bank_from_memory(s32 image, s32 index) {
    BankSlots *audio = mp_sound_state_0028C4D8;
    u32 *handles = audio->handles;
    u32 *destination = handles + index;
    *destination = 0xFFFFFFFF;
    sound_load_bank_from_ee(image, mp_store_bank_handle, (u32)destination);
}
/* localdecomp:end mp_load_bank_from_memory */

/* localdecomp:start mp_load_level_bank */
extern void sound_load_bank_async(s32, s32, void *, unsigned long, s32);
typedef struct { u8 pad[0x90]; u32 handles[1]; u32 levelBanks[1]; } LevelBankState;
typedef struct { s32 offset; s32 size; } BankEntry;
typedef struct { u8 pad0[0x79A4]; s32 baseSector; u8 pad1[0x79E8 - 0x79A8]; BankEntry entries[1]; } BankDirectory;
extern LevelBankState mp_sound_state_0028C520[];
extern BankDirectory mp_disc_directory_0028C520[];
extern void mp_store_bank_handle();
/* mp_load_level_bank: Request the indexed sound bank from disc. Store zero for an absent entry
   or -1 while waiting for its handle. */
void mp_load_level_bank(s32 index) {
    BankDirectory *disc = mp_disc_directory_0028C520;
    s32 offset = disc->entries[index].offset;
    LevelBankState *audio;
    u32 *handles;
    if (offset) {
        audio = mp_sound_state_0028C520;
        handles = audio->levelBanks;
        audio->handles[index + 1] = 0xFFFFFFFF;
        ((void (*)(s32, s32, void *, unsigned long))sound_load_bank_async)(offset + disc->baseSector, 0, mp_store_bank_handle, (u32)(handles + index));
    } else {
        mp_sound_state_0028C520->handles[index + 1] = 0;
    }
}
/* localdecomp:end mp_load_level_bank */

/* localdecomp:start mp_init_streams */
typedef struct {
    u8 p0[0x24];
    s32 pendingVoice;
    u8 p28[0x3C - 0x28];
    s16 nextTrack;
    u8 p3E[2];
    u8 level;
    u8 mode;
    u8 flags;
    u8 paused;
    s32 musicHandle;
    u8 p48[0x4E - 0x48];
    s16 musicState;
    u8 p50[0x6C - 0x50];
    s32 secondHandle;
    u8 p70[0x76 - 0x70];
    s16 secondState;
    u8 p78[0xBC - 0x78];
    s32 transitionHandle;
    u8 pC0[0xC6 - 0xC0];
    s16 transitionState;
} StreamSetup;
extern StreamSetup mp_stream_state_0028C5B8;
extern void mp_configure_stream_buffers(void);
extern void mp_register_disc_read_callback(void);

/* mp_init_streams: Clear channel handles and states, mark both pending tracks empty and
   configure stream buffers and callbacks. */
void mp_init_streams(void) {
    s32 noTrack = -1;
    mp_stream_state_0028C5B8.level = 0x20;
    mp_stream_state_0028C5B8.mode = 0;
    mp_stream_state_0028C5B8.flags = 0;
    mp_stream_state_0028C5B8.paused = 0;
    mp_stream_state_0028C5B8.musicHandle = 0;
    mp_stream_state_0028C5B8.musicState = 0;
    mp_stream_state_0028C5B8.secondHandle = 0;
    mp_stream_state_0028C5B8.secondState = 0;
    mp_stream_state_0028C5B8.transitionHandle = 0;
    mp_stream_state_0028C5B8.transitionState = 0;
    mp_stream_state_0028C5B8.pendingVoice = noTrack;
    mp_stream_state_0028C5B8.nextTrack = noTrack;
    mp_configure_stream_buffers();
    mp_register_disc_read_callback();
}
/* localdecomp:end mp_init_streams */

/* localdecomp:start mp_register_disc_read_callback */
extern void sound_set_disc_callback(void *);
extern u8 mp_disc_read_callback_address[];

/* mp_register_disc_read_callback: Install the disc read handler during stream setup.
   The data label at 0x28DB90 points to mp_disc_read_callback. */
void mp_register_disc_read_callback(void) {
    sound_set_disc_callback(mp_disc_read_callback_address);
}
/* localdecomp:end mp_register_disc_read_callback */

/* localdecomp:start mp_select_stream_group */
/* mp_select_stream_group: Write group 6 for track numbers starting at 6000 and group 2 for
   earlier tracks. */
void mp_select_stream_group(s32 track, s32 *group) {
    if (track >= 0x1770) {
        *group = 6;
    } else {
        *group = 2;
    }
}
/* localdecomp:end mp_select_stream_group */
