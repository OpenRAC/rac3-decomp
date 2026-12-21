#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_sce_cd_mmode */
extern s32 mp_cd_media_mode;
extern s32 mp_cd_media_operation;
extern s32 mp_cd_media_send_size;
extern s32 mp_cd_media_reply_size;
extern u8 mp_cd_special_reply[];
extern u8 mp_cd_special_client[];
extern s32 mp_cd_special_lock_00139250;
extern s32 cd_acquire_special(s32);
extern void func_001293E0(void *, s32);
extern s32 sce_sif_call_rpc();
extern s32 func_00126280(s32);

/* mp_sce_cd_mmode: Set the drive media mode using the configured special command. Return the
 * reply or zero on failure. */
s32 mp_sce_cd_mmode(s32 mode)
{
    s32 *request = &mp_cd_media_mode;
    s32 result;

    if (cd_acquire_special(0x22) == 0) {
        return 0;
    }
    *request = mode;
    func_001293E0(request, 4);
    if (sce_sif_call_rpc(mp_cd_special_client, mp_cd_media_operation, 0, request, mp_cd_media_send_size, mp_cd_special_reply, mp_cd_media_reply_size, 0, 0) < 0) {
        func_00126280(mp_cd_special_lock_00139250);
        return 0;
    }
    result = *(s32 *)((u32)mp_cd_special_reply | 0x20000000);
    func_00126280(mp_cd_special_lock_00139250);
    return result;
}
/* localdecomp:end mp_sce_cd_mmode */

LINKER_REMNANT("asm/mp_core/remnants", func_00139320);

/* localdecomp:start sce_cd_read_clock */
extern s32 func_00126280(s32);
extern int func_00126280();
extern u8 mp_cd_special_client[];
extern int cd_acquire_special(int n);
extern s32 cd_acquire_special(s32);

typedef struct {
    u8 bytes[8];
} DiscClock_12BE28;

extern u8 mp_cd_special_reply[];
extern s32 mp_cd_special_lock_00139328;
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* sce_cd_read_clock: Read the console clock through disc special command 1. Copy eight clock
 * bytes to clock and return the server status or zero on failure. */
s32 sce_cd_read_clock(DiscClock_12BE28 *clock) {
    s32 result;

    if (cd_acquire_special(0xF) == 0) {
        return 0;
    }
    if (sce_sif_call_rpc(&mp_cd_special_client, 1, 0, 0, 0, mp_cd_special_reply, 0x10, 0, 0) < 0) {
        func_00126280(mp_cd_special_lock_00139328);
        return 0;
    }
    *clock = *(DiscClock_12BE28 *)((u32)(mp_cd_special_reply + 4) | 0x20000000);
    result = *(s32 *)((u32)mp_cd_special_reply | 0x20000000);
    func_00126280(mp_cd_special_lock_00139328);
    return result;
}
/* localdecomp:end sce_cd_read_clock */
TEXT_FILL(1);
