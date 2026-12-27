#include "common.h"
#include "structs/mp_core_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_sce_cd_get_error */
extern s32 func_00126280(s32);
extern s32 sce_sif_call_rpc();
extern int func_00126280();
extern s32 mp_cd_special_reply_00139048[];
extern u8 mp_cd_special_client_00139048[];
extern s32 mp_cd_special_lock_00139048[];

/*
 * Fetch the drive error through special command 4. Return the error word or -1 when the request
 * cannot run.
 */
s32 mp_sce_cd_get_error(void) {
    s32 status;
    struct MpCdSpecialReply *reply;
    s32 error;

    if (cd_acquire_special(3) == 0) {
        return -1;
    }
    reply = (struct MpCdSpecialReply *)mp_cd_special_reply_00139048;
    status = sce_sif_call_rpc(mp_cd_special_client_00139048, 4, 0, 0, 0, reply, 4, 0, 0);
    if (status < 0) {
        func_00126280(mp_cd_special_lock_00139048[0]);
        return -1;
    }
    error = *(s32 *)((u32)reply | 0x20000000);
    func_00126280(mp_cd_special_lock_00139048[0]);
    return error;
}
/* localdecomp:end mp_sce_cd_get_error */

extern s32 mp_cd_special_lock;
extern volatile s32 mp_cd_special_lock_001390E0;
extern volatile s32 mp_cd_command;
extern s32 mp_cd_special_reply[];
extern u8 mp_cd_special_client[];
extern s32 cd_acquire_special(s32);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* localdecomp:start mp_sce_cd_break */
/*
 * Request cancellation of the drive operation with special command 0x16. Return the drive reply or
 * zero on failure.
 */
s32 mp_sce_cd_break(void) {
    struct MpCdSpecialReply *reply;
    s32 result;

    if (cd_acquire_special(0x1E) == 0)
        return 0;
    reply = mp_cd_special_reply;
    mp_cd_command = 8;
    if (sce_sif_call_rpc(mp_cd_special_client, 0x16, 0, 0, 0, reply, 4, 0, 0) < 0) {
        func_00126280(mp_cd_special_lock_001390E0);
        mp_cd_command = 0;
        return 0;
    }
    mp_cd_command = 0;
    result = *(s32 *)((u32)reply | 0x20000000);
    func_00126280(mp_cd_special_lock_001390E0);
    return result;
}
/* localdecomp:end mp_sce_cd_break */
/* localdecomp:start cd_power_off */
/*
 * Issue special command 0x21 for the shutdown thread. Store the second reply word in status and
 * return the first, or zero on failure.
 */
s32 cd_power_off(s32 *status) {
    struct MpCdSpecialReply *reply;
    s32 result;

    if (cd_acquire_special(0x21) == 0)
        return 0;
    reply = mp_cd_special_reply;
    if (sce_sif_call_rpc(mp_cd_special_client, 0x21, 0, 0, 0, reply, 8, 0, 0) < 0) {
        func_00126280(mp_cd_special_lock);
        return 0;
    }
    *status = *(s32 *)((u32)&reply->unk_04 | 0x20000000);
    result = *(s32 *)((u32)reply | 0x20000000);
    func_00126280(mp_cd_special_lock);
    return result;
}
/* localdecomp:end cd_power_off */
TEXT_FILL(1);
