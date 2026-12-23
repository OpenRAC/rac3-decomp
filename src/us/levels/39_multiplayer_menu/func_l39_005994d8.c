#include "common.h"
#include "names/us/levels/level_39.h"

/* localdecomp:start func_L39_005994D8 */
typedef struct {
    s32 f00;
    s32 f04;
    u8 pad08[0x20 - 0x08];
    s32 f20;
    s32 f24;
} S_00498AA0;

typedef struct {
    u8 pad00[8];
    s32 f08;
    u8 pad0C[4];
} Ent_005994D8;

typedef struct {
    u8 pad00[0x70];
    s16 h70;
    u8 pad72[4];
    u16 h76;
    u8 pad78[0x98 - 0x78];
    s16 h98;
    u8 pad9A[4];
    u16 h9E;
} S_002257E0;

extern S_00498AA0 help_box_mp_us;
extern S_002257E0 mp_stream_state_level_us;
typedef struct {
    u8 pad00[0x2648];
    s32 w2648[1];
} S_001F0B80;
extern S_001F0B80 mp_disc_directory_level_us;
__asm__(".extern D_L39_001F0B80, 16");
__asm__(".extern D_001E0530_sda, 4");
extern Ent_005994D8 *D_001E0530_sda;

/* If a pending entry is set, checks its target against the two held slot values and sets those
 * slots' counters to 5 when they are not 6 or 7, then clears the pending entry. */
void func_L39_005994D8(void) {
    s32 a;
    s32 i;
    Ent_005994D8 *tbl;
    Ent_005994D8 *e;

    if (help_box_mp_us.f00 != 0) {
        i = help_box_mp_us.f20;
        tbl = D_001E0530_sda;
        if (i != -1) {
            e = (Ent_005994D8 *)(i * 16 + (s32)tbl);
            a = e->f08;
            if (a != -1 && mp_disc_directory_level_us.w2648[a] != 0) {
                if (a == mp_stream_state_level_us.h98 - 0x1B58 || a == mp_stream_state_level_us.h70 - 0x1B58) {
                    if ((u16)(mp_stream_state_level_us.h76 - 6) >= 2) {
                        mp_stream_state_level_us.h76 = 5;
                    }
                    if ((u16)(mp_stream_state_level_us.h9E - 6) >= 2) {
                        mp_stream_state_level_us.h9E = 5;
                    }
                }
            }
        }
        help_box_mp_us.f00 = 0;
        help_box_mp_us.f24 = -1;
        help_box_mp_us.f20 = -1;
        help_box_mp_us.f04 = 0;
    }
}
/* localdecomp:end func_L39_005994D8 */
