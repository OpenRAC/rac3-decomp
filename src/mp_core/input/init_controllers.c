#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern void mp_init_controllers(void);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_0028DEF0);

/* localdecomp:start mp_init_controllers */
typedef struct {
    u8 p0[0x198]; s32 phase; u8 p19C[0x54C - 0x19C]; u8 port; u8 p54D[3]; u8 multitap; u8 p551[6]; u8 slot;
    u8 p558[0x14]; s32 filter; s32 filterArg; u8 p574[0x5C0 - 0x574];
} PadDevice;
extern PadDevice mp_controllers_0028DF38[];
extern void *mp_primary_pad;
extern void *mp_second_port_pad;
extern void *mp_second_port_pad_backup;
extern void multitap_init(void);
extern s32 pad_init(s32);
extern s32 multitap_open_port(s32);
extern s32 multitap_port_status(s32);
extern s32 pad_port_open(s32, s32, void *);
extern void mp_reset_pad_input_0028DF38(PadDevice *);
/* mp_init_controllers: Open both controller ports and four slots per port. Reset their
   histories and select the default pads. */
void mp_init_controllers(void) {
    s32 multitaps[2];
    s32 index, port, slot;
    PadDevice *pad;
    multitap_init();
    pad_init(0);
    multitap_open_port(0);
    multitaps[0] = multitap_port_status(0);
    multitap_open_port(1);
    multitaps[1] = multitap_port_status(1);
    for (index = 0; index < 8; index++) {
        pad = &mp_controllers_0028DF38[index];
        port = index >= 4;
        slot = index % 4;
        mp_reset_pad_input_0028DF38(pad);
        pad_port_open(port, slot, pad);
        pad->slot = slot;
        pad->port = port;
        pad->phase = 0;
        pad->multitap = multitaps[port];
        pad->filter = 0;
        pad->filterArg = 0;
    }
    mp_primary_pad = mp_controllers_0028DF38;
    mp_second_port_pad = &mp_controllers_0028DF38[4];
    mp_second_port_pad_backup = &mp_controllers_0028DF38[4];
}
/* localdecomp:end mp_init_controllers */

/* localdecomp:start mp_reset_pad_input */
typedef struct {
    u8 pad0[0x100];
    f32 axes[16];
    f32 mappedAxes[16];
    u8 pad180[0x20];
    s32 buttons;
    s32 pressed;
    s32 released;
    s32 lastButtons;
    s32 rawButtons;
    s32 rawPressed;
    s32 rawReleased;
    s32 lastRawButtons;
    s32 mappedButtons;
    s32 mappedPressed;
    s32 mappedReleased;
    s32 maskMode;
    s32 idle;
    s32 noDirection;
    s32 stickActive;
    u8 pad1DC[0x34C - 0x1DC];
    s32 sampleIndex;
    s32 count;
    s32 buttonSamples[7];
    s32 rawSamples[7];
    f32 axisSamples[7][16];
} PadInput;

/* mp_reset_pad_input: Clear the pad's buffered samples, button edges and analog channels. Mark
   it idle with no direction held. */
void mp_reset_pad_input(PadInput *pad) {
    s32 sample, axis, ringIndex, channel;

    for (sample = 0; sample < pad->count; sample++) {
        ringIndex = (pad->sampleIndex - sample + 7) % 7;
        pad->buttonSamples[ringIndex] = 0;
        pad->rawSamples[ringIndex] = 0;
        for (axis = 15; axis >= 0; axis--) pad->axisSamples[ringIndex][axis] = 0.0f;
    }
    pad->rawButtons = 0;
    pad->buttons = 0;
    pad->pressed = 0;
    pad->released = 0;
    pad->idle = 1;
    pad->noDirection = 1;
    pad->rawPressed = 0;
    pad->rawReleased = 0;
    pad->mappedButtons = 0;
    pad->mappedPressed = 0;
    pad->mappedReleased = 0;
    pad->stickActive = 0;
    for (channel = 0; channel < 16; channel++) {
        pad->axes[channel] = 0.0f;
        pad->mappedAxes[channel] = 0.0f;
    }
}
/* localdecomp:end mp_reset_pad_input */
