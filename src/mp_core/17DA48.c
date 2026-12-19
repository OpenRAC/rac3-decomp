#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern u8 D_001E7E08[];
extern void *func_0011D380(void *, const void *, u32);
extern s32 D_001A3110;

/* localdecomp:start func_0017DA48 */
void func_0017DA48(void *dst) {
    func_0011D380(dst, D_001E7E08, 24);
}
/* localdecomp:end func_0017DA48 */

/* localdecomp:start func_0017DA68 */
void func_0017DA68(s32 value) {
    D_001A3110 = value;
}
/* localdecomp:end func_0017DA68 */

/* localdecomp:start func_0017DA78 */
s32 func_0017DA78(void) {
    return D_001A3110;
}
/* localdecomp:end func_0017DA78 */

extern u8 D_001E7E20[48];

/* localdecomp:start func_0017DA88 */
void func_0017DA88(LobbyRecord value) {
    func_0011D380(D_001E7E20, &value, sizeof(value));
}
/* localdecomp:end func_0017DA88 */

extern u8 D_001E7E20[];

/* localdecomp:start func_0017DB10 */
void func_0017DB10(void *dst) {
    func_0011D380(dst, D_001E7E20, 48);
}
/* localdecomp:end func_0017DB10 */

extern void func_0017DA68(s32);
extern void func_0017DA88(LobbyRecord);
extern s32 D_001A3114;
extern u8 D_001E7E50[196];
extern u8 D_001E7F18[236];

/* localdecomp:start func_0017DB30 */
void func_0017DB30(LobbyReply *reply) {
    if (reply->status) {
        func_0017DA68(2);
        return;
    }
    if (!reply->valid) {
        func_0017DA68(2);
        return;
    }
    func_0017DA88(reply->data);
    func_0017DA68(1);
}
/* localdecomp:end func_0017DB30 */

/* localdecomp:start func_0017DB88 */
void func_0017DB88(s32 kind, const void *data) {
    D_001A3114 = kind;
    switch (kind) {
    case 44:
        func_0011D380(D_001E7E50, data, sizeof(D_001E7E50));
        return;
    case 18:
        func_0011D380(D_001E7F18, data, sizeof(D_001E7F18));
        return;
    }
}
/* localdecomp:end func_0017DB88 */

/* localdecomp:start func_0017DBE0 */
void func_0017DBE0(s32 *out) {
    *out = D_001A3114;
}
/* localdecomp:end func_0017DBE0 */

/* localdecomp:start func_0017DBF0 */
void func_0017DBF0(void *data) {
    switch (D_001A3114) {
    case 44:
        func_0011D380(data, D_001E7E50, sizeof(D_001E7E50));
        return;
    case 18:
        func_0011D380(data, D_001E7F18, sizeof(D_001E7F18));
        return;
    }
}
/* localdecomp:end func_0017DBF0 */

/* localdecomp:start func_0017DC48 */
/* The two saved login requests, each ending in the 0x30-byte block 0017DB10
 * copies. */
typedef struct {
    u8 data[0x94];
    u8 block[0x30];
} LoginRequest44_0017DC48;

typedef struct {
    u8 data[0xBC];
    u8 block[0x30];
} LoginRequest18_0017DC48;

extern s32 func_0017DA78(void);
extern void func_0017DA68(s32 value);
extern void func_0017DBE0(s32 *out);
extern void func_0017DBF0(void *data);
extern void func_0017DB10(void *dst);
extern s32 func_0017DFA8(s32, s32, s32, void *);

s32 func_0017DC48(void) {
    LoginRequest44_0017DC48 request44;
    LoginRequest18_0017DC48 request18;
    s32 kind;
    s32 result;

    result = 0;
    if (func_0017DA78() == 2) {
        func_0017DA68(0);
        return -10;
    }
    if (func_0017DA78() == 1) {
        func_0017DA68(0);
        func_0017DBE0(&kind);
        switch (kind) {
        case 44:
            func_0017DBF0(&request44);
            func_0017DB10(request44.block);
            result = func_0017DFA8(1, 0xF3, sizeof(request44), &request44);
            break;
        case 18:
            func_0017DBF0(&request18);
            func_0017DB10(request18.block);
            result = func_0017DFA8(1, 0x1F, sizeof(request18), &request18);
            break;
        }
    }
    return result ? -10 : 0;
}
/* localdecomp:end func_0017DC48 */
