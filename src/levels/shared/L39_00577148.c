#include "common.h"

/* localdecomp:start func_L39_00577148 */
extern s32 D_L39_00242A00[];
extern u8 *D_L39_0024CE20[];
extern void func_L01_00461818(void);
extern void func_L39_005C3E30(s32);
extern void func_L39_005FBF18(void);
extern void func_L39_00578048(void);

/* Small update run while split-screen drawing waits: reads the controllers of all connected
   players (or runs a single shared update when a flag is set), then advances two more
   subsystems, including rumble. */
void func_L39_00577148(void)
{
    s32 i;
    u8 *player_data;

    if (D_L39_00242A00[0] != 0) {
        func_L01_00461818();
    } else {
        for (i = 0; i < 8; i++) {
            player_data = D_L39_0024CE20[i];
            if (player_data != 0 && *(s32 *)(player_data + 9524) != 0) {
                func_L39_005C3E30(*(s32 *)(player_data + 9524));
            }
        }
    }
    func_L39_005FBF18();
    func_L39_00578048();
}
/* localdecomp:end func_L39_00577148 */
