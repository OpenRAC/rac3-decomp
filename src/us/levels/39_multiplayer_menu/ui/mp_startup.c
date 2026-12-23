#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0059D978 (src/levels/39_multiplayer_menu/L39_0059D8F0.c) */
/* localdecomp:start func_L39_0059C5E8 */
s32 mp_service_start_current(void);
extern void fade_to_black_mp(s32);
extern void func_00194760(void);
extern void func_00193680(void);
extern void sound_stop_all_mp_us(void);
extern void disc_read_break_pending_mp_us(void);
extern void stream_reset_mp_us(void);
extern void func_001372E8(s32);
extern void func_00136E48(void);
extern void func_001331A0(s32, s32);
extern void func_0013A9D8(s32);
extern void func_00126D00(s32);
extern void func_0013C878(s32, s32);
extern void func_0013C120(s32);
extern void func_0013C4E8(void);
extern void func_0013C090(void);
extern void func_0013B838(s32, s32, s32);
extern void func_0013B188(void);
extern void func_00195428(void);
extern void func_00138748(s32);
extern u8 D_L39_00242D08[];
extern void func_00192660(void);
extern void func_00128FE0(void);
extern void func_0012D318(void *, s32, void *);

/* Runs a long sequence of engine setup calls (fade, graphics, sound and level subsystem init, a
 * loop over 8 slots), then finishes by calling func_0012D318 with its three arguments. */
void mp_startup(void *a0, s32 a1, void *a2)
{
    s32 i;

    fade_to_black_mp(5);
    func_00194760();
    func_00193680();
    sound_stop_all_mp_us();
    disc_read_break_pending_mp_us();
    stream_reset_mp_us();
    func_001372E8(0);
    func_00136E48();
    func_001331A0(0, 0);
    func_0013A9D8(0);
    func_00126D00(2);
    for (i = 0; i < 8; i++) {
        func_0013C878(i >= 4, i % 4);
    }
    func_0013C120(0);
    func_0013C120(1);
    func_0013C4E8();
    func_0013C090();
    func_0013B838(0, 0, 0);
    func_0013B188();
    func_00195428();
    func_00138748(5);
    ((s32 (*)(void *))mp_service_start_current)(D_L39_00242D08);
    func_00192660();
    func_00128FE0();
    func_0012D318(a0, a1, a2);
}
/* localdecomp:end func_L39_0059C5E8 */
