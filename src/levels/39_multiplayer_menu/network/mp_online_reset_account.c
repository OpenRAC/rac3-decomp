#include "common.h"

/* localdecomp:start func_L39_006B2CE0 */
__asm__(".extern D_L39_0024D760_006B2CE0, 16");
extern u8 *D_L39_0024D760_006B2CE0;
extern s32 func_L39_006DE180(s32);
extern void func_L01_003A4720(s32);

/* mp_online_reset_account: Clear policy and account state on logout. */
void func_L39_006B2CE0(void) {
    func_L39_006DE180(*(s32 *)(D_L39_0024D760_006B2CE0 + 0x54));
    func_L01_003A4720(*(s32 *)(D_L39_0024D760_006B2CE0 + 0x30));
}
/* localdecomp:end func_L39_006B2CE0 */

/* localdecomp:start func_L39_006B2D18 */
typedef struct {
    char pad0[0x50];
    s32 connection;
} OnlineConnectionData;

__asm__(".extern D_L39_0024D760, 16");
extern OnlineConnectionData *D_L39_0024D760;
extern s32 func_L39_006DCAD0(s32, s32);

/* from rac4-decomp's func_L00_00708980 */
/* mp_online_close_session: End the lobby session after the user confirms logout. */
void func_L39_006B2D18(void) {
    func_L39_006DCAD0(D_L39_0024D760->connection, 0);
}
/* localdecomp:end func_L39_006B2D18 */

LINKER_REMNANT("asm/levels", func_L39_006B2D40);
