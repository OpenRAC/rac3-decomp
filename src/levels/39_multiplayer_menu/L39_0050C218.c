#include "common.h"

/* localdecomp:start func_L39_0050C218 */
extern s8 D_L39_00453D68[];

/* default_prompt_or_null: Returns the stored default prompt string (D_L39_00453D68), or 0 when it is empty. */
s8 *func_L39_0050C218(void) {
    return (D_L39_00453D68[0] == 0) ? 0 : D_L39_00453D68;
}
/* localdecomp:end func_L39_0050C218 */

/* localdecomp:start func_L39_0050C230 */
extern s8 D_L39_00453D68[];
extern s32 func_L30_003C2D78(int, int, s8 *);
/* read_pass_string: Reads a pass phrase through func_L30_003C2D78 using the given prompt, or the default one when the prompt is 0 (or no prompt when the default is empty).
 * Parameters: a0 and a1 the buffer and its size, a2 the prompt. */
void func_L39_0050C230(int buf, int size, s8 *prompt)
{
    if (!prompt) {
        prompt = D_L39_00453D68[0] ? D_L39_00453D68 : 0;
    }
    func_L30_003C2D78(buf, size, prompt);
}
/* localdecomp:end func_L39_0050C230 */
