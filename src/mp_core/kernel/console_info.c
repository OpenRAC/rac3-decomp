#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start console_read_version */
extern s8 console_version_buffer_00191E90[];
extern char console_version_path[];
extern s32 sce_open();
extern void sce_read();
extern s32 sce_close();

/*
 * Read up to 14 bytes of version data on first use. Return the cached buffer even if the file
 * could not be opened.
 */
s8 *console_read_version(void) {
    s32 file;
    if (console_version_buffer_00191E90[0] == 0) {
        file = sce_open(console_version_path, 1);
        if (file >= 0) {
            sce_read(file, console_version_buffer_00191E90, 0xE);
            sce_close(file);
        }
    }
    return console_version_buffer_00191E90;
}
/* localdecomp:end console_read_version */

/* localdecomp:start console_has_t_version */
extern u8 console_version_buffer[];
extern s8 *console_read_version_00191F00(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s8 unk_04;
} ConsoleInfoVersion;

/*
 * Return whether the fifth byte of the cached version is T. This selects the fallback console
 * settings.
 */
s32 console_has_t_version(void) {
    s8 *version = console_version_buffer;
    if (*version == 0) {
        console_read_version_00191F00();
    }
    return ((ConsoleInfoVersion *)version)->unk_04 == 0x54;
}
/* localdecomp:end console_has_t_version */

/* localdecomp:start console_get_language */
extern s32 console_has_t_version(void);
extern void func_00126310(u32 *);
extern u8 console_fallback_language[];
/*
 * Return the console language code for the menu. Use the fallback on T versions or the single
 * language bit on older configurations.
 */
s32 console_get_language(void) {
    u32 settings[4];
    s32 language;
    func_00126310(settings);
    if (console_has_t_version() != 0) {
        language = console_fallback_language[0];
    } else {
        func_00126310(settings);
        if (((settings[0] >> 13) & 7) == 0) {
            language = (settings[0] >> 4) & 1;
        } else {
            language = (settings[0] >> 16) & 0x1F;
        }
    }
    return language;
}
/* localdecomp:end console_get_language */

LINKER_REMNANT("asm/mp_core/remnants", func_00191FA0);
