#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* The inventory counts this eight-byte assembly marker inside the exit routine at 00192F58. */
ASM_FUNC("asm/mp_core/handwritten", func_00192F60);

/* localdecomp:start mp_load_program_segments */
__asm__(".extern mp_archive_header, 16");
extern u32 *mp_archive_header;

typedef struct {
    u8 *dst;
    u32 size;
    u32 pad8;
    void *entry;
} ProgramSegment;

/* mp_load_program_segments: Copy consecutive records with the same entry point to their
 * destinations. Return that entry point to the launch loop. */
void *mp_load_program_segments(void)
{
    u8 *src;
    u8 *dst;
    ProgramSegment *segment;
    ProgramSegment *next;
    void *entry;
    u32 *header;

    entry = 0;
    header = mp_archive_header;
    next = (ProgramSegment *)(*header + (u32)header);
    while (segment = next, next = segment + 1, src = (u8 *)next, dst = segment->dst, entry == 0 ? (entry = segment->entry, 1) : entry == segment->entry) {
        /* Use doubleword copies only when the addresses and size are all aligned. */
        if ((segment->size & 7) == 0 && ((u32)src & 7) == 0 && ((u32)dst & 7) == 0) {
            unsigned long *source64 = (unsigned long *)next;
            unsigned long *destination64 = (unsigned long *)dst;
            unsigned long *end64 = (unsigned long *)(dst + segment->size);
            while (destination64 != end64) {
                *destination64++ = *source64++;
            }
        } else {
            u8 *end = dst + segment->size;
            while (dst != end) {
                *(u32 *)dst = *(u32 *)src;
                dst += 4;
                src += 4;
            }
        }
        next = (ProgramSegment *)((u8 *)next + segment->size);
    }
    return entry;
}
/* localdecomp:end mp_load_program_segments */

/* localdecomp:start mp_encode_launch_settings */
typedef struct {
    unsigned long displayMode : 1;
    unsigned long videoFlag : 1;
    unsigned long audioMode : 1;
    unsigned long groupOneVolume : 11;
    unsigned long effectsVolume : 11;
    unsigned long language : 3;
    u16 displayX;
    u16 displayY;
    u8 pad8[8];
} LaunchFields;
typedef struct {
    u8 pad0[8];
    u32 audioMode;
    u32 groupOneVolume;
    u32 effectsVolume;
    u8 pad14[0xAD - 0x14];
    u8 displayMode;
    u8 padAE[0xB7 - 0xAE];
    u8 language;
} LaunchSettings;
extern LaunchSettings mp_player_settings_00193038;
__asm__(".extern mp_video_mode_flag, 16");
__asm__(".extern mp_display_x, 16");
__asm__(".extern mp_display_y, 16");
extern u32 mp_video_mode_flag;
extern u16 mp_display_x;
extern u16 mp_display_y;
extern char mp_launch_byte_format[];
extern s32 func_00120048();
extern s32 func_001206F4();

/* mp_encode_launch_settings: Pack display mode, language, audio settings and display coordinates
 * into eight bytes. Write two hex digits per byte to dst. */
void mp_encode_launch_settings(char *dst)
{
    LaunchFields fields;
    u8 *bytes = (u8 *)&fields;
    char hex[16];
    u32 byteIndex;

    fields.videoFlag = mp_video_mode_flag;
    fields.displayMode = mp_player_settings_00193038.displayMode;
    fields.audioMode = mp_player_settings_00193038.audioMode;
    fields.groupOneVolume = mp_player_settings_00193038.groupOneVolume;
    fields.effectsVolume = mp_player_settings_00193038.effectsVolume;
    fields.language = mp_player_settings_00193038.language;
    fields.displayX = mp_display_x;
    fields.displayY = mp_display_y;
    for (byteIndex = 0; byteIndex < 8; byteIndex++) {
        func_00120048(hex, mp_launch_byte_format, bytes[byteIndex]);
        func_001206F4(dst, hex);
        dst += 2;
    }
}
/* localdecomp:end mp_encode_launch_settings */

/* localdecomp:start mp_decode_launch_settings */
__asm__(".extern mp_video_mode_flag_00193178, 16");
__asm__(".extern mp_display_x_00193178, 16");
__asm__(".extern mp_display_y_00193178, 16");
typedef union {
    u8 bytes[8];
    unsigned long word;
    struct { u32 displayMode : 1; } bits;
    u16 halfwords[4];
} LaunchPacket;
typedef struct {
    u8 pad0[8];
    s32 audioMode;
    s32 groupOneVolume;
    s32 effectsVolume;
    u8 pad14[0xAD - 0x14];
    u8 displayMode;
    u8 padAE[0xB7 - 0xAE];
    u8 language;
} RestoredSettings;
extern RestoredSettings mp_player_settings;
extern s32 mp_video_mode_flag_00193178;
extern s32 mp_display_x_00193178;
extern s32 mp_display_y_00193178;
/* mp_decode_launch_settings: Read the uppercase hex pairs in str and restore the display, audio
 * and language settings passed across program launches. */
void mp_decode_launch_settings(char *str) {
    LaunchPacket packed;
    u8 *digits = (u8 *)str;
    u8 *bytes = packed.bytes;
    s32 hi, lo;
    s32 videoBits, languageBits, audioBits, groupOneBits, effectsBits;
    while (*digits != 0) {
        hi = -1;
        lo = -1;
        if (*digits >= '0' && *digits <= '9') {
            hi = *digits - '0';
        } else if (*digits >= 'A' && *digits <= 'F') {
            hi = *digits - 'A' + 10;
        }
        if (digits[1] >= '0' && digits[1] <= '9') {
            lo = digits[1] - '0';
        } else if (digits[1] >= 'A' && digits[1] <= 'F') {
            lo = digits[1] - 'A' + 10;
        }
        digits += 2;
        *bytes++ = (hi << 4) + lo;
    }
    /* The first three bits are flags. Two 11-bit values precede the language. */
    videoBits = (s32)(packed.word >> 1);
    audioBits = (s32)(packed.word >> 2);
    groupOneBits = (s32)(packed.word >> 3);
    effectsBits = (s32)(packed.word >> 14);
    languageBits = (s32)(packed.word >> 25);
    mp_video_mode_flag_00193178 = videoBits & 1;
    mp_player_settings.displayMode = packed.bits.displayMode;
    mp_player_settings.audioMode = audioBits & 1;
    mp_player_settings.groupOneVolume = groupOneBits & 0x7FF;
    mp_player_settings.effectsVolume = effectsBits & 0x7FF;
    mp_player_settings.language = languageBits & 7;
    mp_display_x_00193178 = packed.halfwords[2];
    mp_display_y_00193178 = packed.halfwords[3];
}
/* localdecomp:end mp_decode_launch_settings */

/* localdecomp:start mp_program_main */
extern u8 mp_launch_flag_count;
extern char mp_launch_settings_prefix[];
extern char mp_launch_flag_argument[];
extern void func_0012E820(void);
extern s32 func_00120B70(char *, char *, s32);
extern s32 func_001205B0(char *, char *);
extern void mp_decode_launch_settings(char *);
extern void *mp_load_program_segments(void);
extern void func_001264E0(s32);
__asm__(".extern mp_launch_flag_count_001932A0, 16");
extern u8 mp_launch_flag_count_001932A0;

/* mp_program_main: Scan argc arguments in argv for saved settings and startup flags. Run the
 * initial program, then load and call each next entry point indefinitely. */
void mp_program_main(s32 argc, char **argv) {
    extern void mp_front_end_loop(void);
    void (*entry)(void);

    func_0012E820();
    mp_launch_flag_count = 0;
    if (argc > 0) {
        do {
            if (func_00120B70(*argv, mp_launch_settings_prefix, 5) == 0) {
                mp_decode_launch_settings(*argv + 5);
                mp_launch_flag_count_001932A0 = mp_launch_flag_count + 1;
            } else if (func_001205B0(*argv, mp_launch_flag_argument) == 0) {
                mp_launch_flag_count_001932A0 = mp_launch_flag_count + 1;
            }
            argv++;
        } while (--argc != 0);
    }
    entry = mp_front_end_loop;
    for (;;) {
        entry();
        entry = (void (*)(void))mp_load_program_segments();
        func_001264E0(0);
        func_001264E0(2);
    }
}
/* localdecomp:end mp_program_main */
