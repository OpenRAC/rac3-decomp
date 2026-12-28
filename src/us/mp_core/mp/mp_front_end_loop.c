#include "common.h"
#include "version.h"
#include "names/us/mp_core.h"

/* NTSC-U version of func_0027B1C0 (src/mp_core/mp/front_end.c): the loop does not call func_0027B100, which NTSC-U does not have */

typedef unsigned int U128_0027B100 __attribute__((mode(TI)));
/* localdecomp:start func_U_0027B200 */
typedef struct {
    u8 pad[0xB7];
    u8 unk_B7;
} Cfg;
extern u8 mp_front_end_card_prompts_us;
__asm__(".extern D_U_00241F2C, 1");
extern s32 mp_hidden_word_key_multiplier_us;
__asm__(".extern D_U_00244388, 4");
extern s32 D_U_00244388_0027B1C0;
__asm__(".extern D_U_00244388_0027B1C0, 16");
extern s32 D_U_00241B88;
__asm__(".extern D_U_00241B88, 4");
extern u8 D_U_00241B8C;
__asm__(".extern D_U_00241B8C, 1");
extern s32 D_U_00240470;
__asm__(".extern D_U_00240470, 4");
extern s32 D_U_002444C0;
__asm__(".extern D_U_002444C0, 4");
extern s32 D_U_00241EC4;
__asm__(".extern D_U_00241EC4, 16");
extern u8 D_U_0024151D;
__asm__(".extern D_U_0024151D, 16");
extern unsigned long D_U_00240380;
__asm__(".extern D_U_00240380, 16");
extern s32 mp_screen_height_us;
__asm__(".extern D_U_00240484, 16");
extern s32 mp_screen_width_us;
__asm__(".extern D_U_00240480, 16");
extern char *D_U_00243BA8[] __attribute__((section(".sdata")));
extern Cfg D_U_001A5990;
extern s32 D_U_001FC5D0[];
extern void mp_initialize_front_end_us(void);
extern void func_U_0027DED0(void);
extern s16 func_U_0028DAA8(s32);
extern void func_U_0027B738(void);
extern void func_U_00294880(void);
extern void func_U_0027EC58(s32);
extern s32 func_U_00139E08(s32);
extern void func_U_002842F8(void);
extern void func_U_00298FB0(void);
extern void func_U_00298F30(void);
extern void func_U_00284438(void);
extern void func_U_00284508(s32);
extern void func_U_00284320(void);
extern void func_U_002843B8(s32);
extern void func_U_0028EE90(void);
extern void mp_update_startup_card_prompt_us(void);
extern void func_U_00283068(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, f32 p);
extern void func_U_00288C70(void);
extern void func_U_00287B18(void);
extern void func_U_002990D0(s32 a);
extern void func_U_0027E0A0(void);
extern s32 func_U_0012B9B0(s32 a0, s32 a1, s32 a2);
extern s32 func_U_00198388(s32, s32);
extern s32 func_U_00136D58(void);
extern s32 func_U_001371F8(void);
extern s32 func_U_0012BA30(s32 value);
extern void mp_run_level_transition_us(void);

/* Run the executable's front end. Poll the card and pads while drawing the loading screen, then
   request the level 39 lobby and return to main. */
void mp_front_end_loop_us(void) {
    s32 done = 0;
    s32 mem;

    mp_front_end_card_prompts_us = 1;
    mp_initialize_front_end_us();
    func_U_0027DED0();
    func_U_0028DAA8(1);
    func_U_0027B738();
    func_U_00294880();
    func_U_0027EC58(2);
    mp_hidden_word_key_multiplier_us = 0;
    func_U_00139E08(0);
    func_U_002842F8();
    if (D_U_0024151D < 2) {
        D_U_00241B88 = 0;
    }
    do {
        D_U_00240380 += *(volatile u32 *)0x10000800;
        *(volatile u32 *)0x10000800 = 0;
        func_U_00298FB0();
        func_U_00298F30();
        func_U_00284438();
        func_U_00284508(1);
        func_U_00284320();
        func_U_002843B8(0);
        D_U_00240470 = D_U_001FC5D0[3];
        func_U_0028EE90();
        if (D_U_00241B88 != 0) {
            mp_update_startup_card_prompt_us();
        } else {
#ifdef VERSION_ASIA
            ((void (*)(s32, s32, long, s32, s32, f32))func_U_00283068)(mp_screen_width_us >> 1, (s32)((f32)mp_screen_height_us * 0.61f), (s32)0x8066CCFF,
                          (s32)D_U_00243BA8[D_U_001A5990.unk_B7], -1, 1.2f);
#else
            /* The colour as a 64-bit value, as `mp_layout_text_box_us` takes it: an SImode constant is
               split into lui/ori before scheduling, retail's DImode one stays one li issued last. */
            ((void (*)(s32, s32, long, s32, s32, f32))func_U_00283068)(mp_screen_width_us >> 1, (s32)((f32)mp_screen_height_us * 0.61f), (s32)0x8066CCFF,
                          (s32)D_U_00243BA8[D_U_001A5990.unk_B7], -1, 1.2f);
#endif
            if ((u8)++D_U_00241B8C >= 5) {
                done = 1;
            }
        }
        func_U_00288C70();
        func_U_00287B18();
        func_U_002990D0(1);
        func_U_0027E0A0();
        mp_hidden_word_key_multiplier_us = D_U_00244388_0027B1C0 + 1;
        func_U_00139E08(0);
    } while (done == 0);
    mem = func_U_0012B9B0(0, 0x26000, 0);
    func_U_00198388(0x1000000, mem);
#ifndef VERSION_ASIA
    func_U_00136D58();
    func_U_001371F8();
#endif
    func_U_0012BA30(mem);
    D_U_00241EC4 = 1;
    D_U_002444C0 = 0x27;
    mp_run_level_transition_us();
}
/* localdecomp:end func_U_0027B200 */
