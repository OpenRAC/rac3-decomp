#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* mp_vblank_handler: Default interrupt 2 handler installed at startup and restored after movie
 * playback. The registration sites do not expose a return value. */
ASM_FUNC("asm/mp_core/handwritten", func_00194E50);

/* localdecomp:start mp_copy_directory_bytes */
/* mp_copy_directory_bytes: Copy length bytes from source to destination for the disc directory
 * cache. */
void mp_copy_directory_bytes(u8 *destination, u8 *source, s32 length) {
    s32 byteIndex;
    for (byteIndex = 0; byteIndex < length; byteIndex++) {
        destination[byteIndex] = source[byteIndex];
    }
}
/* localdecomp:end mp_copy_directory_bytes */

/* localdecomp:start mp_read_sectors */
extern s32 sound_disc_sync(s32);
extern s32 sound_pump(void);
extern s32 sound_disc_read(s32, s32, void *, u8 *);
extern u8 mp_disc_read_mode_00194ED8;
__asm__(".extern mp_disc_read_mode_00194ED8, 16");
/* mp_read_sectors: Read sectors at lba into buffer through the sound service. Pump pending work
 * and return the blocking disc sync result. */
s32 mp_read_sectors(s32 lba, s32 sectors, void *buffer) {
    u8 mode[4];
    mode[0] = 0x20;
    mode[1] = mp_disc_read_mode_00194ED8;
    mode[2] = 0;
    mode[3] = 0;
    sound_disc_read(lba, sectors, buffer, mode);
    sound_before_pump_stub();
    sound_pump();
    return sound_disc_sync(0);
}
/* localdecomp:end mp_read_sectors */

/* localdecomp:start mp_read_directory */
extern s32 mp_read_sectors(s32, s32, void *);
extern u8 mp_disc_directory[];
/* mp_read_directory: Read the 16-sector directory at sector 1001 for multiplayer startup. Return
 * the disc sync result. */
s32 mp_read_directory(void) {
    return mp_read_sectors(0x3E9, 0x10, mp_disc_directory);
}
/* localdecomp:end mp_read_directory */

LINKER_REMNANT("asm/mp_core/remnants", func_00194F50);

typedef struct {
    s32 sector;
    s32 length;
    s32 header;
    s32 headerSectors;
    s32 payload;
    s32 payloadSectors;
} DiscEntry;

typedef struct {
    u8 pad0[0x7400];
    DiscEntry entries[60];
    u8 header[0x60];
    u8 index[0x1818];
} DiscDirectory;

extern DiscDirectory mp_disc_directory_00194F58;
extern u8 mp_disc_entry_payload[];
extern void mp_copy_directory_bytes(u8 *, u8 *, s32);
extern s32 mp_read_sectors(s32, s32, void *);

/* localdecomp:start mp_load_directory_entry */
/* mp_load_directory_entry: Load the header and payload for index through buffer. Also cache the
 * shared index from entry 38. */
void mp_load_directory_entry(s32 index, void *buffer)
{
    mp_read_sectors(mp_disc_directory_00194F58.entries[index].header, 1, buffer);
    mp_copy_directory_bytes(mp_disc_directory_00194F58.header, buffer, sizeof(mp_disc_directory_00194F58.header));
    /* This four-sector read always uses entry 38, regardless of the selected entry. */
    mp_read_sectors(mp_disc_directory_00194F58.entries[38].sector, 4, buffer);
    mp_copy_directory_bytes(mp_disc_directory_00194F58.index, buffer, sizeof(mp_disc_directory_00194F58.index));
    mp_read_sectors(mp_disc_directory_00194F58.entries[index].payload, 5, buffer);
    mp_copy_directory_bytes(mp_disc_entry_payload, buffer, 0x26F0);
}
/* localdecomp:end mp_load_directory_entry */
