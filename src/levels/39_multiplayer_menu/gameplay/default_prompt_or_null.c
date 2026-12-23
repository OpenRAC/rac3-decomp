#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0050C218 */
extern s8 pem_default_prompt_buffer[];

/* default_prompt_or_null: Returns the stored default prompt string (`pem_default_prompt_buffer`), or 0 when it is empty. */
s8 *default_prompt_or_null(void) {
    return (pem_default_prompt_buffer[0] == 0) ? 0 : pem_default_prompt_buffer;
}
/* localdecomp:end func_L39_0050C218 */

/* localdecomp:start func_L39_0050C230 */
extern s8 pem_default_prompt_buffer[];
extern s32 stub_return_minus_one(int, int, s8 *);
/* read_pass_string: Reads a pass phrase through `stub_return_minus_one` using the given prompt, or the default one when the prompt is 0 (or no prompt when the default is empty).
 * Parameters: a0 and a1 the buffer and its size, a2 the prompt. */
void read_pass_string(int buf, int size, s8 *prompt)
{
    if (!prompt) {
        prompt = pem_default_prompt_buffer[0] ? pem_default_prompt_buffer : 0;
    }
    stub_return_minus_one(buf, size, prompt);
}
/* localdecomp:end func_L39_0050C230 */
