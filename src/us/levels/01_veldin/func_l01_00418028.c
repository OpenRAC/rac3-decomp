#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_00418028 */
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

extern S_00498AA0 help_state_us;
extern S_002257E0 sound_stream_state_us;
typedef struct {
    u8 pad00[0x2648];
    s32 w2648[1];
} S_001F0B80;
extern S_001F0B80 disc_toc_us;
__asm__(".extern D_00160C40, 16");
__asm__(".extern D_001E0530_sda, 4");
extern Ent_005994D8 *D_001E0530_sda;

/* Clears a pending global request: if its entry's moby id is one that two global slots refer to,
 * sets their state values to 5, then resets the request fields to idle (-1 or 0). */
void func_L01_00418028(void) {
    s32 a;
    s32 i;
    Ent_005994D8 *tbl;
    Ent_005994D8 *e;

    if (help_state_us.f00 != 0) {
        i = help_state_us.f20;
        tbl = D_001E0530_sda;
        if (i != -1) {
            e = (Ent_005994D8 *)(i * 16 + (s32)tbl);
            a = e->f08;
            if (a != -1 && disc_toc_us.w2648[a] != 0) {
                if (a == sound_stream_state_us.h98 - 0x1B58 || a == sound_stream_state_us.h70 - 0x1B58) {
                    if ((u16)(sound_stream_state_us.h76 - 6) >= 2) {
                        sound_stream_state_us.h76 = 5;
                    }
                    if ((u16)(sound_stream_state_us.h9E - 6) >= 2) {
                        sound_stream_state_us.h9E = 5;
                    }
                }
            }
        }
        help_state_us.f00 = 0;
        help_state_us.f24 = -1;
        help_state_us.f20 = -1;
        help_state_us.f04 = 0;
    }
}
/* localdecomp:end func_L01_00418028 */
