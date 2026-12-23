#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L09_003175C8 */
extern void func_L01_004E6D10_003175C8(s32);
extern s32 gui_container_create(s32);
extern s32 gui_create_model(s32);
extern s32 func_00392A18(void);
extern s32 func_L01_00517448(s32, s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);

/* Creates the radar's three GUI elements in the bottom-right corner, at (0.865, 0.84) of the
   screen and scaled 1.75, and groups them in one container held in GUI slot 0x15. */
void radar_create(void)
{
    f32 center_x = 0.865f;
    f32 center_y = 0.84f;
    f32 size;

    func_L01_004E6D10_003175C8(1);
    gui_container_create(0x30000);
    size = 1.75f;
    gui_create_model(0x30001);
    gui_create_model(0x30002);
    gui_create_model(0x30003);
    func_L01_00517448(0x30001, func_00392A18(), 0x2F);
    func_L01_00517448(0x30002, func_00392A18(), 0x30);
    func_L01_00517448(0x30003, func_00392A18(), 0x31);
    gui_element_set_position(0x30001, center_x, center_y);
    gui_element_set_position(0x30002, center_x, center_y);
    gui_element_set_position(0x30003, center_x, center_y);
    gui_element_set_colour(0x30001, 0x332299DE);
    gui_element_set_colour(0x30002, 0x331465B7);
    gui_element_set_colour(0x30003, 0x331465B7);
    gui_element_set_size(0x30001, size, size);
    gui_element_set_size(0x30002, size, size);
    gui_element_set_size(0x30003, size, size);
    gui_container_add(0x30000, 0x30002);
    gui_container_add(0x30000, 0x30001);
    gui_container_add(0x30000, 0x30003);
    gui_slot_assign(0x15, 0x30000);
    func_L01_004E6D10_003175C8(0);
}
/* localdecomp:end func_L09_003175C8 */
