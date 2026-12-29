#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_004D6288 */
#include "dnas.h"

typedef struct DnasSessionPathView {
    /* 0x00000 */ u8 pad0[0x10688];
    /* 0x10688 */ u64 unk_10688;
    /* 0x10690 */ u8 pad10690[0xA8];
    /* 0x10738 */ s32 unk_10738;
} DnasSessionPathView;

extern DnasSessionPathView dnas_session_us;
extern char dnas_error_number_format_us[];
extern void dnas_block_driver_us(s32, s32, s32, u32);
extern s32 dnas_mode_is(s32);
extern s32 dnas_random(void);
extern char *mp_strcpy_us(char *, char *);
extern s32 mp_strlen_us(char *);
extern s32 debug_snprintf_us(char *, s32, char *, s32);

static __inline__ void wipe_004D6488(void *buf, u32 n) {
    u8 *q = buf;
    u32 i;

    for (i = 0; i < n; i++) {
        q[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
}

/* Select the gateway path for mode or a configured test response. Write it to buf and return the
   character count. */
s32 dnas_format_path_us(s32 mode, char *buf) {
    char *msg;
    s32 err = 0;

    DNAS_BEGIN(func_L39_004D6288, 0, func_L39_004BD150);
    switch (dnas_session_us.unk_10738) {
    case -101:
        msg = DNAS_STRING("debug_fermat/ng/busy");
        break;
    case -102:
        msg = DNAS_STRING("debug_fermat/ng/before_dnas_service");
        break;
    case -103:
        msg = DNAS_STRING("debug_fermat/ng/after_dnas_service");
        break;
    case -104:
        msg = DNAS_STRING("debug_fermat/ng/dnas_service_finished");
        break;
    case -105:
        msg = DNAS_STRING("debug_fermat/ng/timeout");
        break;
    case -108:
        msg = DNAS_STRING("debug_fermat/ng/external_error");
        break;
    case -109:
        msg = DNAS_STRING("debug_fermat/ng/different_hdd");
        break;
    case -110:
        msg = DNAS_STRING("debug_fermat/ng/all_ok");
        break;
    case -106:
    case -107:
        msg = DNAS_STRING("debug_fermat/ng/busy");
        break;
    case -201:
    case -202:
    case -203:
    case -204:
        if ((dnas_session_us.unk_10688 & 0x3F00) != 0x2200) {
            goto connect;
        }
        switch (dnas_session_us.unk_10738) {
        case -201:
            msg = DNAS_STRING("debug_fermat/down_result/not_exist");
            goto print;
        case -202:
            msg = DNAS_STRING("debug_fermat/down_result/before_service");
            goto print;
        case -203:
            msg = DNAS_STRING("debug_fermat/down_result/service_finished");
            goto print;
        case -204:
            msg = DNAS_STRING("debug_fermat/down_result/not_modified");
            goto print;
        }
    case -701:
    case -702:
    case -703:
        if ((dnas_session_us.unk_10688 & 0x3800) != 0x800) {
            goto connect;
        }
        switch (dnas_session_us.unk_10738) {
        case -701:
            msg = DNAS_STRING("debug_fermat/id_result/not_registered");
            goto print;
        case -702:
            msg = DNAS_STRING("debug_fermat/id_result/invalid_category");
            goto print;
        case -703:
            msg = DNAS_STRING("debug_fermat/id_result/not_join_in_this_category");
            goto print;
        }
    default:
        if (dnas_session_us.unk_10738 < -805 && dnas_session_us.unk_10738 != -896) {
            msg = DNAS_STRING("debug_fermat/ng/unknown_ng/");
            err = 1;
            break;
        }
        dnas_session_us.unk_10738 = 0;
    case 0:
    connect:
        if (mode == 0) {
            if (dnas_mode_is(4) == 0) {
                msg = ASIA_OR(DNAS_STRING("gai-gw/v2.5_i-connect"), DNAS_STRING("us-gw/v2.5_i-connect"));
            } else {
                msg = ASIA_OR(DNAS_STRING("gai-gw/v2.5_d-connect"), DNAS_STRING("us-gw/v2.5_d-connect"));
            }
        } else {
            msg = ASIA_OR(DNAS_STRING("gai-gw/v2.5_others"), DNAS_STRING("us-gw/v2.5_others"));
        }
        break;
    }
print:
    mp_strcpy_us(buf, msg);
    if (err > 0) {
        s32 len = mp_strlen_us(buf);
        s32 n = -800 - dnas_session_us.unk_10738;
        debug_snprintf_us(buf + len, 3, dnas_error_number_format_us, n);
    }
    DNAS_END(func_L39_004D6288, 0, func_L39_004BD150);
    wipe_004D6488(&msg, 4);
    wipe_004D6488(&err, 4);
    return mp_strlen_us(buf);
}
/* localdecomp:end func_L39_004D6288 */
