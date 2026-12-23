#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/list_highlight_pulse_step.h"

/* localdecomp:start func_L39_005E74C8 */
extern s32 D_001D84F0_sda;
__asm__(".extern D_001D84F0_sda, 4");
extern f32 D_001D84EC_sda;
__asm__(".extern D_001D84EC_sda, 4");
extern f32 mp_card_prompt_format;
__asm__(".extern D_001D84E8_sda, 4");
extern s32 mp_menu_frame_count;

/* Once per frame, moves a value back and forth between 0 and 1 (probably the pulse of the list
   highlight), reversing direction at each end. */
void list_highlight_pulse_step(void) {
    if (D_001D84F0_sda != mp_menu_frame_count) {
        mp_card_prompt_format += D_001D84EC_sda * 0.05f;
        D_001D84EC_sda = (mp_card_prompt_format > 1.0f || mp_card_prompt_format < 0.0f) ? -D_001D84EC_sda : D_001D84EC_sda;
        mp_card_prompt_format = mp_card_prompt_format > 1.0f ? 1.0f : mp_card_prompt_format;
        mp_card_prompt_format = mp_card_prompt_format < 0.0f ? 0.0f : mp_card_prompt_format;
        D_001D84F0_sda = mp_menu_frame_count;
    }
}
/* localdecomp:end func_L39_005E74C8 */

LINKER_REMNANT("asm/levels", func_L39_005E7588);
