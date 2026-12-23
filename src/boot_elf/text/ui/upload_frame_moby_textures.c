#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/upload_frame_moby_textures.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void tie_proc(void);
extern u32 light_pieces_gather_ties(u32, u32, s32, void *);
extern s32 light_pieces_release_ties(s32, s32, s32);
extern void upload_frame_moby_textures(s32);
void func_003DB148();
void func_003DC518();
void func_003DD258();
void func_003DA1E0();
/* --- end of declarations from other files --- */

ASM_FUNC("asm/boot_elf/handwritten", func_003DA1E0);

ASM_FUNC("asm/boot_elf/handwritten", func_003DB11C);

ASM_FUNC("asm/boot_elf/handwritten", func_003DB148);

ASM_FUNC("asm/boot_elf/handwritten", func_003DBA38);

ASM_FUNC("asm/boot_elf/handwritten", func_003DC4C8);

ASM_FUNC("asm/boot_elf/handwritten", func_003DC4F0);

ASM_FUNC("asm/boot_elf/handwritten", func_003DC518);

ASM_FUNC("asm/boot_elf/handwritten", func_003DCF54);

ASM_FUNC("asm/boot_elf/handwritten", func_003DCF7C);

ASM_FUNC("asm/boot_elf/handwritten", func_003DCFA8);

ASM_FUNC("asm/boot_elf/handwritten", func_003DD258);

ASM_FUNC("asm/boot_elf/handwritten", func_003DD9A0);

ASM_FUNC("asm/boot_elf/handwritten", func_003DD9C8);

ASM_FUNC("asm/boot_elf/handwritten", func_003DDAE8);

ASM_FUNC("asm/boot_elf/handwritten", func_003DDB20);

ASM_FUNC("asm/boot_elf/handwritten", func_003DEC10);

ASM_FUNC("asm/boot_elf/handwritten", func_003DEC38);

ASM_FUNC("asm/boot_elf/handwritten", func_003DEDB0);

ASM_FUNC("asm/boot_elf/handwritten", func_003DEEB8);

ASM_FUNC("asm/boot_elf/handwritten", func_003DEFCC);
