#include "common.h"

/* localdecomp:start func_L39_006073C8 */
extern void func_003ACBC0(u8 *);
/* Updates message box i of the GUI. */
void func_L39_006073C8(void *hud, s32 index) {
    func_003ACBC0((u8 *)hud + 17888 + index * 560);
}
/* localdecomp:end func_L39_006073C8 */

/* localdecomp:start func_L39_006073F0 */
extern void func_003AD278(u8 *);
/* Draws message box i of the GUI. */
void func_L39_006073F0(u8 *hud, s32 index) {
    func_003AD278(hud + (index * 0x230 + 0x45E0));
}
/* localdecomp:end func_L39_006073F0 */
