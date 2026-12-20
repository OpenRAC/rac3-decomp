#include "structs/mp_input.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* The input library's RPC buffer (D_1E8280): the read reply, the device list
 * and the init arguments. It is 64-byte aligned (a SIF DMA buffer); with that
 * alignment the compiler merges func_00190740's two-field version test into one
 * 32-bit compare (lwu against an unaligned lwl/lwr). */
typedef struct {
    s16 major;
    s16 minor;
} InputVersion;

typedef struct {
    u8 keyboards;
    u8 mice;
    u8 count;
    u8 max;
    InputReport reports[16];
} InputReadArgs;

typedef struct {
    u8 keyboards;
    u8 mice;
    u8 count;
    u8 pad3;
    InputDevice devices[8];
} InputDeviceArgs;

typedef struct {
    u16 keyboards;
    u16 mice;
    InputVersion version;
    s16 x2C8;
    InputVersion result;
    s16 x2CE;
    s32 error;
} InputInitArgs;

typedef struct {
    InputReadArgs read;
    u8 pad1C4[0x3C];
    InputDeviceArgs devices;
    u8 pad284[0x3C];
    InputInitArgs init;
} __attribute__((aligned(64))) InputRpcBuf;

extern InputState D_001EB760;
extern InputRpcBuf D_1E8280;
extern char D_001C2690[];
extern char D_001C26B0[];
extern char D_001C26F0[];
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 func_001262A0(s32);
extern s32 func_0011E718(const char *, ...);
extern void func_00190EC0(void);
extern s32 func_0018FB90(InputDevice *device);
extern s32 func_0018FCE0(InputDevice *device);
extern void func_0018FE00(s32 id);
extern void func_00190338(InputReport *report);
extern void func_00190580(InputReport *report);

/* localdecomp:start func_00190740 */
void func_00190740(void)
{
    D_1E8280.init.keyboards = D_001EB760.keyboardCount;
    D_1E8280.init.mice = D_001EB760.mouseCount;
    D_1E8280.init.version.major = 1;
    D_1E8280.init.version.minor = 8;
    D_1E8280.init.x2C8 = 1;
    D_1E8280.init.result.major = 0;
    D_1E8280.init.result.minor = 0;
    D_1E8280.init.x2CE = 0;
    D_1E8280.init.error = 0;
    if (func_00129E18(&D_001EB760, 3, 1, &D_1E8280.init, 0x20, &D_1E8280.init, 0x20, func_00190EC0, &D_1E8280.init) >= 0) {
        func_001262A0(D_001EB760.reply);
    }
    if (D_1E8280.init.error != 0) {
        for (;;);
    }
    func_0011E718(D_001C2690, D_1E8280.init.result.major, D_1E8280.init.result.minor, D_1E8280.init.x2CE);
    if (D_1E8280.init.version.major != D_1E8280.init.result.major || D_1E8280.init.version.minor != D_1E8280.init.result.minor) {
        func_0011E718(D_001C26B0);
        for (;;);
    }
    if (D_1E8280.init.x2C8 != D_1E8280.init.x2CE) {
        func_0011E718(D_001C26F0);
    }
}
/* localdecomp:end func_00190740 */
/* localdecomp:start func_001908B0 */
static __inline__ void updateDevices(void)
{
    s32 i;
    s32 n;
    InputDevice *device;
    InputDeviceArgs *args = &D_1E8280.devices;

    func_00129E18(&D_001EB760, 1, 1, args, 0x90, args, 0x90, func_00190EC0, args);
    func_001262A0(D_001EB760.reply);
    if (D_001EB760.keyboardsConnected != args->keyboards) {
        D_001EB760.keyboardsConnected = args->keyboards;
    }
    if (D_001EB760.miceConnected != args->mice) {
        D_001EB760.miceConnected = args->mice;
    }
    n = D_001EB760.keyboardCount + D_001EB760.mouseCount;
    for (i = 0; i < n; i++) {
        device = &D_1E8280.devices.devices[i];
        if (device->type == 0) {
            func_0018FE00(device->id);
        } else if (device->type == 1) {
            func_0018FB90(device);
        } else if (device->type == 2) {
            func_0018FCE0(device);
        }
    }
}

void func_001908B0(void)
{
    s32 i;
    s32 j;
    InputReport *report;
    InputReadArgs *read;

    D_1E8280.read.max = 16;
    D_1E8280.devices.count = D_001EB760.keyboardCount + D_001EB760.mouseCount;
    D_1E8280.devices.mice = 0;
    D_1E8280.devices.keyboards = 0;
    for (i = 0; i < D_001EB760.keyboardCount; i++) {
        D_001EB760.keyboards[i].device.id = -1;
    }
    for (i = 0; i < D_001EB760.mouseCount; i++) {
        D_001EB760.mice[i].device.id = -1;
    }
    func_00190740();
    while (D_001EB760.keyboardsConnected == 0 && D_001EB760.miceConnected == 0) {
        updateDevices();
    }
    for (;;) {
        if (D_1E8280.devices.keyboards != D_001EB760.keyboardsConnected || D_1E8280.devices.mice != D_001EB760.miceConnected) {
            updateDevices();
        }
        read = &D_1E8280.read;
        func_00129E18(&D_001EB760, 2, 1, read, 0x1D0, read, 0x1D0, func_00190EC0, read);
        func_001262A0(D_001EB760.reply);
        if (D_001EB760.closeRequest != 0) {
            if (func_00129E18(&D_001EB760, 4, 1, 0, 0, 0, 0, func_00190EC0, 0) >= 0) {
                func_001262A0(D_001EB760.reply);
            }
            D_001EB760.closeRequest = 0;
            continue;
        }
        if (D_001EB760.keyboardsConnected != read->keyboards) {
            D_001EB760.keyboardsConnected = read->keyboards;
        }
        if (D_001EB760.miceConnected != read->mice) {
            D_001EB760.miceConnected = read->mice;
        }
        for (j = 0; j < read->count; j++) {
            report = &read->reports[j];
            if (report->type == 1) {
                func_00190338(report);
            } else if (report->type == 2) {
                func_00190580(report);
            }
        }
    }
}
/* localdecomp:end func_001908B0 */
