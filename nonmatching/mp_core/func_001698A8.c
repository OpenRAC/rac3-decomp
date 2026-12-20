/* Near miss of func_001698A8 (src/mp_core/1694D8.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 5 diff (tools/check.py --target mp_core).
   What differs: after the shared socket's getPort the `return 0x10` branch is `bnel` here and
   `bnez` in retail, and at the slot test the other way round (`bnez` here, retail `bnel`,
   with the slot's occupant in $v1 for retail's $a0); in the own-socket arm the
   `&D_001A1B6C` and the constant 1 for options.flags come in the other order. The same 5
   with a local for the occupant; a slot pointer variable gives 11 (the index then goes to
   $a0), options.flags first gives 11. The methods at D_001A1B6C used here (0x08, 0x3C,
   0x54) are a local overlay. */
#include "structs/mp_dme_item.h"

/* The socket methods at D_001A1B6C used to open an endpoint. */
typedef struct {
    u8 pad00[8];
    s32 (*restart)(void);
    u8 pad0c[8];
    s32 (*connect)(DmeItem **socket, u32 address, s32 port, SocketOptions *options);
    u8 pad18[0x3C - 0x18];
    s32 (*getAddress)(u32 *address);
    u8 pad40[0x54 - 0x40];
    s32 (*getPort)(DmeItem *socket, u32 *port);
} SocketOpenApi;

extern SocketOpenApi *D_001A1B6C;
extern DmeItem *D_001A2A70;
extern u32 D_001A2A74;
extern u8 *D_001A2A78;
extern u8 *D_001A2A7C;
extern DmeEndpointState *D_001D7DC8[8];
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00152150(void *, unsigned long);

s32 func_001698A8(DmeEndpointState *state) {
    SocketOptions options;
    DmeEndpointState **slot;
    s32 result;

    if (state->slot.index < 8) {
        if (state->capacity >= 0x59F) {
            return 1;
        }
        if (D_001A2A70 == 0) {
            D_001A2A74 = state->port;
            func_00152150(&D_001A2A78, 0x5AA);
            if (D_001A2A78 == 0) {
                return 9;
            }
            func_00152150(&D_001A2A7C, 0x5AA);
            if (D_001A2A7C == 0) {
                return 9;
            }
            func_0011D534(D_001D7DC8, 0, sizeof(D_001D7DC8));
            func_0011D534(&options, 0, sizeof(options));
            options.capacity = 0x5AA;
            options.flags = 1;
            result = D_001A1B6C->connect(&D_001A2A70, 0, D_001A2A74, &options);
            if (result == 5) {
                if (D_001A1B6C->restart() != 0) {
                    return 0x10;
                }
                if (D_001A1B6C->connect(&D_001A2A70, 0, D_001A2A74, &options) != 0) {
                    return 0x10;
                }
            } else if (result != 0) {
                return 0x10;
            }
            if (D_001A1B6C->getPort(D_001A2A70, &D_001A2A74) != 0) {
                return 0x10;
            }
            state->port = D_001A2A74;
        }
        if (D_001D7DC8[state->slot.index] != 0) {
            return 0x11;
        }
        if (state->port != D_001A2A74) {
            return 0x10;
        }
        D_001D7DC8[state->slot.index] = state;
        state->handle = D_001A2A70;
        state->buffer = D_001A2A78;
        state->receiveBuffer = D_001A2A7C;
    } else {
        if (state->capacity >= 0x59F) {
            return 1;
        }
        func_00152150(&state->buffer, state->capacity + 0xC);
        if (state->buffer == 0) {
            return 9;
        }
        func_00152150(&state->receiveBuffer, state->capacity + 0xC);
        if (state->receiveBuffer == 0) {
            return 9;
        }
        func_0011D534(&options, 0, sizeof(options));
        options.capacity = state->capacity + 0xC;
        options.flags = 1;
        result = D_001A1B6C->connect(&state->handle, 0, state->port, &options);
        if (result == 5) {
            if (D_001A1B6C->restart() != 0) {
                return 0x10;
            }
            if (D_001A1B6C->connect(&state->handle, 0, state->port, &options) != 0) {
                return 0x10;
            }
        } else if (result != 0) {
            return 0x10;
        }
        if (D_001A1B6C->getPort(state->handle, &state->port) != 0) {
            return 0x10;
        }
    }
    return D_001A1B6C->getAddress(&state->address) != 0 ? 0x10 : 0;
}
