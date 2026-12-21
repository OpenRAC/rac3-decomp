#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern s32 mp_start_disc_read(s32, s32, s32);
extern s32 mp_read_disc_sync(s32, s32, s32);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern s32 mp_submit_menu_read();
/* --- end of declarations from other files --- */

/* localdecomp:start mp_start_disc_read */
#include "vu0.h"
s32 sound_disc_read(s32, s32, s32, void *);             /* extern */
typedef struct { u8 pad0[0x4]; s16 state; u8 pad6[0x2]; s32 sector; u8 padC[0x4]; s32 sectors; s32 destination; s32 readCallback; s32 callbackArg; } DiscRead;
extern DiscRead mp_stream_state_0028D978[];

/* mp_start_disc_read: Request sectors into destination starting at sector. Return the accepted
   byte count, or zero for a busy, empty or unsuccessful request. */
s32 mp_start_disc_read(s32 destination, s32 sector, s32 sectors) {
    if ((mp_stream_state_0028D978->state == 0) && (sectors != 0)) {
        mp_stream_state_0028D978->readCallback = 0;
        mp_stream_state_0028D978->callbackArg = 0;
        if (sound_disc_read(sector, sectors, destination, (u8 *)mp_stream_state_0028D978 + 0x40) != 0) {
            mp_stream_state_0028D978->destination = destination;
            mp_stream_state_0028D978->state = 1;
            mp_stream_state_0028D978->sector = sector;
            mp_stream_state_0028D978->sectors = sectors;
            return sectors << 0xB;
        }
    }
    return 0;
}
/* localdecomp:end mp_start_disc_read */

LINKER_REMNANT("asm/mp_core/remnants", func_0028DA10);

/* localdecomp:start mp_submit_menu_read */
#include "vu0.h"
typedef struct { u8 bytes[4]; } __attribute__((packed)) MenuReadMode;
extern MenuReadMode mp_menu_disc_mode_template[];
extern u8 mp_disc_read_mode_0028DA18;
__asm__(".extern mp_disc_read_mode_0028DA18, 16");
extern s32 mp_menu_read_polls_0028DA18;
__asm__(".extern mp_menu_read_polls_0028DA18, 16");
extern s32 mp_menu_read_retry_0028DA18;
__asm__(".extern mp_menu_read_retry_0028DA18, 4");
extern s32 sound_disc_read(s32, s32, s32, void *);
extern void sound_before_pump_stub(void);
extern void sound_pump(void);

/* mp_submit_menu_read: Reset retry tracking and submit sectors starting at sector into
   destination using the menu read mode. Pump the service and return 1. */
s32 mp_submit_menu_read(s32 destination, s32 sector, s32 sectors)
{
    MenuReadMode mode = mp_menu_disc_mode_template[0];
    mode.bytes[1] = mp_disc_read_mode_0028DA18;
    mp_menu_read_polls_0028DA18 = 0;
    mp_menu_read_retry_0028DA18 = 0;
    sound_disc_read(sector, sectors, destination, &mode);
    sound_before_pump_stub();
    sound_pump();
    return 1;
}
/* localdecomp:end mp_submit_menu_read */

extern s16 mp_poll_disc_read(s32);
extern s32 mp_start_disc_read(s32, s32, s32);

/* localdecomp:start mp_read_disc_sync */
/* mp_read_disc_sync: Wait for prior reads, request sectors at sector into destination and wait
   for completion. Return the submitted byte count. */
s32 mp_read_disc_sync(s32 destination, s32 sector, s32 sectors) {
    s32 bytes;

    mp_poll_disc_read(1);
    bytes = mp_start_disc_read(destination, sector, sectors);
    mp_poll_disc_read(1);
    return bytes;
}
/* localdecomp:end mp_read_disc_sync */
