#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00156008(DmeRequest *, s32, u32);
extern void func_00156058(DmeRequest *, s32, s32, s32);
extern void func_001560B8(DmeRequest *, s32, u32, u32);
extern void func_00156108(DmeRequest *, s32, u32, u32);
extern void func_00156158(DmeRequest *, s32, u32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00156008 */
void func_00156008(DmeRequest *request, s32 status, u32 services) {
    if (request) {
        if (!status) {
            request->transfer->state = 5;
        } else if (!request->transfer->retried) {
            request->transfer->retried = 1;
            request->transfer->state = 3;
        } else {
            request->transfer->state = 8;
        }
    }
}
/* localdecomp:end func_00156008 */

/* localdecomp:start func_00156058 */
void func_00156058(DmeRequest *request, s32 status, s32 value, s32 reason) {
    if (request) {
        if (!status && reason == 2) {
            request->transfer->state = 5;
        } else if (!request->transfer->retried) {
            request->transfer->retried = 1;
            request->transfer->state = 3;
        } else {
            request->transfer->state = 8;
        }
    }
}
/* localdecomp:end func_00156058 */

/* localdecomp:start func_001560B8 */
void func_001560B8(DmeRequest *request, s32 status, u32 address, u32 port) {
    if (request) {
        if (!status) {
            request->transfer->state = 6;
        } else if (!request->transfer->retried) {
            request->transfer->retried = 1;
            request->transfer->state = 3;
        } else {
            request->transfer->state = 8;
        }
    }
}
/* localdecomp:end func_001560B8 */

/* localdecomp:start func_00156108 */
void func_00156108(DmeRequest *request, s32 status, u32 address, u32 port) {
    if (request) {
        if (!status) {
            request->transfer->state = 7;
        } else if (!request->transfer->retried) {
            request->transfer->retried = 1;
            request->transfer->state = 3;
        } else {
            request->transfer->state = 8;
        }
    }
}
/* localdecomp:end func_00156108 */

/* localdecomp:start func_00156158 */
void func_00156158(DmeRequest *request, s32 status, u32 value) {
    if (request) {
        if (!status) {
            request->transfer->state = 8;
        } else if (!request->transfer->retried) {
            request->transfer->retried = 1;
            request->transfer->state = 3;
        } else {
            request->transfer->state = 8;
        }
    }
}
/* localdecomp:end func_00156158 */
