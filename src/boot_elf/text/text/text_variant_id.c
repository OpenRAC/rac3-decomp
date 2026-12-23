#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *text_table;
extern s32 text_get(s32);
extern s32 text_find(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00382410 */
__asm__(".extern D_001D99A0, 16");
__asm__(".extern D_001D52FC, 16");
extern void *hero_pad;
/* Returns the text id to use for a given id: the entry's alternate id (the halfword at +0xC)
   when it has one and the byte at `hero_pad`+0x550 is set, otherwise the id itself. */
s32 text_id_resolve_alternate(id)
s32 id;
{
    s32 index = text_find(id);
    register s32 alternate __asm__("$4") = *(s16 *)((u8 *)text_table + (index * 0x10) + 0xC);
    register s32 chosen __asm__("$2") = id;
    if (alternate > 0) {
        register u8 flag __asm__("$3");
        chosen = (s32)hero_pad;
        flag = *(volatile u8 *)(chosen + 0x550);
        chosen = alternate;
        __asm__ volatile("" : "+r"(chosen));
        if (flag == 0) {
            chosen = id;
        }
    }
    return chosen;
}
/* localdecomp:end func_00382410 */

/* localdecomp:start func_00382468 */
extern s32 text_id_resolve_alternate();
/* Looks up the string for the id `text_id_resolve_alternate` chooses; the id is passed through in a0. */
void text_get_alternate(void) {
    text_get(text_id_resolve_alternate());
}
/* localdecomp:end func_00382468 */

/* localdecomp:start func_00382490 */
extern s32 boot_idle_frames;
/* Resets the boot screen's idle frame counter. */
void front_end_idle_reset(void) { boot_idle_frames = 0; }
/* localdecomp:end func_00382490 */

/* US draft of `front_end_combo_cooldown_start` (rac3-uya-decomp func_003824B8, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


extern s32 boot_demo_combo_cooldown;

/* localdecomp:start func_00382498 */
extern s32 boot_demo_combo_cooldown;
/* Sets an 8-frame cooldown before the boot screen reacts to its four-button combination again. */
void front_end_combo_cooldown_start(void) { boot_demo_combo_cooldown = 8; }
/* localdecomp:end func_00382498 */

/* localdecomp:start func_003824A8 */
extern void shutdown_and_exec();
extern u8 sly2_demo_path[];
 
/* Calls `shutdown_and_exec` with the string or record at `sly2_demo_path` and two zeros. */
void front_end_exec_program(void) {
    shutdown_and_exec(sly2_demo_path, 0, 0);
}
/* localdecomp:end func_003824A8 */
