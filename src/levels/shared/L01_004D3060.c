#include "common.h"

/* localdecomp:start func_L01_004D3060 */
/* Does nothing. */
void func_L01_004D3060(void) {

}
/* localdecomp:end func_L01_004D3060 */

/* localdecomp:start func_L01_004D3068 */
extern s32 func_003B0408_004D3068();
extern s32 D_L01_001E11E8[];

/* Feeds the movie's audio decoder (the one at D_L01_001E11E8), sending its buffered audio on to
   playback. */
void func_L01_004D3068(void) {
    func_003B0408_004D3068(D_L01_001E11E8[0]);
}
/* localdecomp:end func_L01_004D3068 */
