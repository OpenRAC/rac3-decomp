#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern const char D_001B8690[];
extern const char D_001B86C8[];
extern const char D_001B86F8[];
extern const char D_001B8710[];
extern const char D_001B8738[];
extern const char D_001B8750[];
extern const char D_001B8768[];
extern const char D_001B8780[];
extern const char D_001B87A8[];
extern s32 func_0011E718(const char *, ...);
extern s32 func_001520D8(void *, unsigned long);
extern s32 func_00152150(void *, unsigned long);
extern s32 func_001521C0(void *);

/* localdecomp:start func_00158FC0 */
/* Create the parser session and test the requested memory budget. */
s32 func_00158FC0(XmlSession **out, s32 encoding, u32 capacity) {
    XmlSession *session = 0;
    void *probe = 0;
    s32 status;

    if (!out) {
        func_0011E718(D_001B8690, D_001B86C8, 244, D_001B86F8);
        return 3;
    }
    *out = 0;
    if (encoding) {
        func_0011E718(D_001B8690, D_001B86C8, 246, D_001B8710);
        return 6;
    }
    if (!capacity) {
        func_0011E718(D_001B8690, D_001B86C8, 247, D_001B8738);
        return 3;
    }
    status = func_00152150(&session, sizeof(XmlSession));
    if (!session) {
        func_0011E718(D_001B8690, D_001B86C8, 251, D_001B8750);
        return 2;
    }
    if (status) {
        func_0011E718(D_001B8690, D_001B86C8, 252, D_001B8768);
        return 2;
    }
    session->state = 24;
    session->capacity = capacity;
    status = func_001520D8(&probe, session->capacity);
    if (!session || status) {
        /* The failure path tests the address of the diagnostic string. */
        if (D_001B8780) {
            func_0011E718(D_001B8690, D_001B86C8, 260, D_001B87A8);
        }
        func_001521C0(&session);
        return 2;
    }
    func_001521C0(&probe);
    *out = session;
    return 0;
}
/* localdecomp:end func_00158FC0 */
