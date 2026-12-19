#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* The lobby dispatcher gives each reply to the registered callback
 * with its context. The return value advances to the next record. */
typedef void (*LobbyCallback)(void *reply, void *context);
extern LobbyCallback D_001EB570[124];
extern void *D_001EB380[124];

/* localdecomp:start func_0017FFC8 */
s32 func_0017FFC8(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[0]) {
        D_001EB570[0](reply, D_001EB380[0]);
    }
    return 0x104;
}
/* localdecomp:end func_0017FFC8 */

/* localdecomp:start func_00180000 */
s32 func_00180000(void *connection, s32 index, s32 client, void *reply) {
    return 0x180;
}
/* localdecomp:end func_00180000 */

/* localdecomp:start func_00180008 */
s32 func_00180008(void *connection, s32 index, s32 client, void *reply) {
    return 0x118;
}
/* localdecomp:end func_00180008 */

/* localdecomp:start func_00180010 */
s32 func_00180010(void *connection, s32 index, s32 client, void *reply) {
    return 0x7C;
}
/* localdecomp:end func_00180010 */

/* localdecomp:start func_00180018 */
s32 func_00180018(void *connection, s32 index, s32 client, void *reply) {
    return 0x1C;
}
/* localdecomp:end func_00180018 */

/* localdecomp:start func_00180020 */
extern char D_001A30E8[17];
extern char *func_00120D28(char *, const char *, u32);

s32 func_00180020(void *connection, s32 index, s32 client, void *data) {
    u8 *reply = data;
    if (*(s32 *)(reply + 0x18) == 0) {
        func_00120D28(D_001A30E8, (char *)reply + 0x1C, 17);
    }
    if (D_001EB570[1]) {
        D_001EB570[1](reply, D_001EB380[1]);
    }
    return 0x30;
}
/* localdecomp:end func_00180020 */

/* localdecomp:start func_00180080 */
s32 func_00180080(void *connection, s32 index, s32 client, void *reply) {
    return 0x26;
}
/* localdecomp:end func_00180080 */

/* localdecomp:start func_00180088 */

s32 func_00180088(void *connection, s32 index, s32 client, void *data) {
    u8 *reply = data;
    if (*(s32 *)(reply + 0x18) == 0) {
        D_001A30E8[0] = 0;
    }
    if (D_001EB570[2]) {
        D_001EB570[2](reply, D_001EB380[2]);
    }
    return 0x1C;
}
/* localdecomp:end func_00180088 */

/* localdecomp:start func_001800D0 */
s32 func_001800D0(void *connection, s32 index, s32 client, void *reply) {
    return 0xA6;
}
/* localdecomp:end func_001800D0 */

/* localdecomp:start func_001800D8 */
s32 func_001800D8(void *connection, s32 index, s32 client, void *reply) {
    return 0x50;
}
/* localdecomp:end func_001800D8 */

/* localdecomp:start func_001800E0 */
s32 func_001800E0(void *connection, s32 index, s32 client, void *reply) {
    return 0x66;
}
/* localdecomp:end func_001800E0 */

/* localdecomp:start func_001800E8 */
extern void func_0017DA20(void *);

s32 func_001800E8(void *connection, s32 index, s32 client, void *data) {
    u8 *reply = data;
    if (*(s32 *)(reply + 0x18) == 0) {
        func_0017DA20(reply + 0x44);
    }
    if (D_001EB570[4]) {
        D_001EB570[4](reply, D_001EB380[4]);
    }
    return 0xC4;
}
/* localdecomp:end func_001800E8 */

/* localdecomp:start func_00180140 */
s32 func_00180140(void *connection, s32 index, s32 client, void *reply) {
    return 0x26;
}
/* localdecomp:end func_00180140 */

/* localdecomp:start func_00180148 */
s32 func_00180148(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[5]) {
        D_001EB570[5](reply, D_001EB380[5]);
    }
    return 0x1C;
}
/* localdecomp:end func_00180148 */

/* localdecomp:start func_00180180 */
s32 func_00180180(void *connection, s32 index, s32 client, void *reply) {
    return 0x6C;
}
/* localdecomp:end func_00180180 */

/* localdecomp:start func_00180188 */
s32 func_00180188(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[6]) {
        D_001EB570[6](reply, D_001EB380[6]);
    }
    return 0x20;
}
/* localdecomp:end func_00180188 */

/* localdecomp:start func_001801C0 */
s32 func_001801C0(void *connection, s32 index, s32 client, void *reply) {
    return 0x26;
}
/* localdecomp:end func_001801C0 */

/* localdecomp:start func_001801C8 */
s32 func_001801C8(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[10]) {
        D_001EB570[10](reply, D_001EB380[10]);
    }
    return 0x1CC;
}
/* localdecomp:end func_001801C8 */

/* localdecomp:start func_00180200 */
s32 func_00180200(void *connection, s32 index, s32 client, void *reply) {
    return 0x1B0;
}
/* localdecomp:end func_00180200 */

/* localdecomp:start func_00180208 */
s32 func_00180208(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[7]) {
        D_001EB570[7](reply, D_001EB380[7]);
    }
    return 0x1C;
}
/* localdecomp:end func_00180208 */

/* localdecomp:start func_00180240 */
s32 func_00180240(void *connection, s32 index, s32 client, void *reply) {
    return 0x66;
}
/* localdecomp:end func_00180240 */

/* localdecomp:start func_00180248 */
s32 func_00180248(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[8]) {
        D_001EB570[8](reply, D_001EB380[8]);
    }
    return 0x1C;
}
/* localdecomp:end func_00180248 */

/* localdecomp:start func_00180280 */
s32 func_00180280(void *connection, s32 index, s32 client, void *reply) {
    return 0x126;
}
/* localdecomp:end func_00180280 */

/* localdecomp:start func_00180288 */
s32 func_00180288(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[9]) {
        D_001EB570[9](reply, D_001EB380[9]);
    }
    return 0x1C;
}
/* localdecomp:end func_00180288 */

/* localdecomp:start func_001802C0 */
s32 func_001802C0(void *connection, s32 index, s32 client, void *reply) {
    return 0x146;
}
/* localdecomp:end func_001802C0 */

/* localdecomp:start func_001802C8 */
s32 func_001802C8(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[12]) {
        D_001EB570[12](reply, D_001EB380[12]);
    }
    return 0xC4;
}
/* localdecomp:end func_001802C8 */

/* localdecomp:start func_00180300 */
s32 func_00180300(void *connection, s32 index, s32 client, void *reply) {
    return 0xB0;
}
/* localdecomp:end func_00180300 */

/* localdecomp:start func_00180308 */
s32 func_00180308(void *connection, s32 index, s32 client, void *reply) {
    return 0xD4;
}
/* localdecomp:end func_00180308 */

/* localdecomp:start func_00180310 */
s32 func_00180310(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[15]) {
        D_001EB570[15](reply, D_001EB380[15]);
    }
    return 0x20;
}
/* localdecomp:end func_00180310 */

/* localdecomp:start func_00180348 */
s32 func_00180348(void *connection, s32 index, s32 client, void *reply) {
    return 0xEC;
}
/* localdecomp:end func_00180348 */

/* localdecomp:start func_00180350 */
s32 func_00180350(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[16]) {
        D_001EB570[16](reply, D_001EB380[16]);
    }
    return 0x20;
}
/* localdecomp:end func_00180350 */

/* localdecomp:start func_00180388 */
s32 func_00180388(void *connection, s32 index, s32 client, void *reply) {
    return 0x90;
}
/* localdecomp:end func_00180388 */

/* localdecomp:start func_00180390 */
s32 func_00180390(void *connection, s32 index, s32 client, void *reply) {
    return 0x94;
}
/* localdecomp:end func_00180390 */

/* localdecomp:start func_00180398 */
s32 func_00180398(void *connection, s32 index, s32 client, void *reply) {
    return 0xA4;
}
/* localdecomp:end func_00180398 */

/* localdecomp:start func_001803A0 */
s32 func_001803A0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[17]) {
        D_001EB570[17](reply, D_001EB380[17]);
    }
    return 0x20;
}
/* localdecomp:end func_001803A0 */

/* localdecomp:start func_001803D8 */
s32 func_001803D8(void *connection, s32 index, s32 client, void *reply) {
    return 0x80;
}
/* localdecomp:end func_001803D8 */

/* localdecomp:start func_001803E0 */
s32 func_001803E0(void *connection, s32 index, s32 client, void *reply) {
    return 0xC4;
}
/* localdecomp:end func_001803E0 */

/* localdecomp:start func_001803E8 */
s32 func_001803E8(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[18]) {
        D_001EB570[18](reply, D_001EB380[18]);
    }
    return 0xBC;
}
/* localdecomp:end func_001803E8 */

/* localdecomp:start func_00180420 */
s32 func_00180420(void *connection, s32 index, s32 client, void *reply) {
    return 0x4C;
}
/* localdecomp:end func_00180420 */

/* localdecomp:start func_00180428 */
s32 func_00180428(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[19]) {
        D_001EB570[19](reply, D_001EB380[19]);
    }
    return 0xB8;
}
/* localdecomp:end func_00180428 */

/* localdecomp:start func_00180460 */
s32 func_00180460(void *connection, s32 index, s32 client, void *reply) {
    return 0x26;
}
/* localdecomp:end func_00180460 */

/* localdecomp:start func_00180468 */
s32 func_00180468(void *connection, s32 index, s32 client, void *reply) {
    return 0x3C;
}
/* localdecomp:end func_00180468 */

/* localdecomp:start func_00180470 */
s32 func_00180470(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end func_00180470 */

/* localdecomp:start func_00180478 */
s32 func_00180478(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[20]) {
        D_001EB570[20](reply, D_001EB380[20]);
    }
    return 0x70;
}
/* localdecomp:end func_00180478 */

/* localdecomp:start func_001804B0 */
s32 func_001804B0(void *connection, s32 index, s32 client, void *reply) {
    return 0x2A;
}
/* localdecomp:end func_001804B0 */

/* localdecomp:start func_001804B8 */
s32 func_001804B8(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[21]) {
        D_001EB570[21](reply, D_001EB380[21]);
    }
    return 0x68;
}
/* localdecomp:end func_001804B8 */

/* localdecomp:start func_001804F0 */
s32 func_001804F0(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_001804F0 */

/* localdecomp:start func_001804F8 */
s32 func_001804F8(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[13]) {
        D_001EB570[13](reply, D_001EB380[13]);
    }
    return 0x14C;
}
/* localdecomp:end func_001804F8 */

/* localdecomp:start func_00180530 */
s32 func_00180530(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_00180530 */

/* localdecomp:start func_00180538 */
s32 func_00180538(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[14]) {
        D_001EB570[14](reply, D_001EB380[14]);
    }
    return 0x148;
}
/* localdecomp:end func_00180538 */

/* localdecomp:start func_00180570 */
s32 func_00180570(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_00180570 */

/* localdecomp:start func_00180578 */
s32 func_00180578(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[22]) {
        D_001EB570[22](reply, D_001EB380[22]);
    }
    return 0x148;
}
/* localdecomp:end func_00180578 */

/* localdecomp:start func_001805B0 */
s32 func_001805B0(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_001805B0 */

/* localdecomp:start func_001805B8 */
s32 func_001805B8(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[23]) {
        D_001EB570[23](reply, D_001EB380[23]);
    }
    return 0x18C;
}
/* localdecomp:end func_001805B8 */

/* localdecomp:start func_001805F0 */
s32 func_001805F0(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_001805F0 */

/* localdecomp:start func_001805F8 */
s32 func_001805F8(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[24]) {
        D_001EB570[24](reply, D_001EB380[24]);
    }
    return 0x64;
}
/* localdecomp:end func_001805F8 */

/* localdecomp:start func_00180630 */
s32 func_00180630(void *connection, s32 index, s32 client, void *reply) {
    return 0x6C;
}
/* localdecomp:end func_00180630 */

/* localdecomp:start func_00180638 */
s32 func_00180638(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[25]) {
        D_001EB570[25](reply, D_001EB380[25]);
    }
    return 0x90;
}
/* localdecomp:end func_00180638 */

/* localdecomp:start func_00180670 */
s32 func_00180670(void *connection, s32 index, s32 client, void *reply) {
    return 0x50;
}
/* localdecomp:end func_00180670 */

/* localdecomp:start func_00180678 */
s32 func_00180678(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[26]) {
        D_001EB570[26](reply, D_001EB380[26]);
    }
    return 0x70;
}
/* localdecomp:end func_00180678 */

/* localdecomp:start func_001806B0 */
s32 func_001806B0(void *connection, s32 index, s32 client, void *reply) {
    return 0x70;
}
/* localdecomp:end func_001806B0 */

/* localdecomp:start func_001806B8 */
s32 func_001806B8(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[27]) {
        D_001EB570[27](reply, D_001EB380[27]);
    }
    return 0x80;
}
/* localdecomp:end func_001806B8 */

/* localdecomp:start func_001806F0 */
s32 func_001806F0(void *connection, s32 index, s32 client, void *reply) {
    return 0x1C0;
}
/* localdecomp:end func_001806F0 */

/* localdecomp:start func_001806F8 */
s32 func_001806F8(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[73]) {
        D_001EB570[73](reply, D_001EB380[73]);
    }
    return 0x1B0;
}
/* localdecomp:end func_001806F8 */

/* localdecomp:start func_00180730 */
s32 func_00180730(void *connection, s32 index, s32 client, void *reply) {
    return 0x26;
}
/* localdecomp:end func_00180730 */

/* localdecomp:start func_00180738 */
s32 func_00180738(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[28]) {
        D_001EB570[28](reply, D_001EB380[28]);
    }
    return 0x48;
}
/* localdecomp:end func_00180738 */

/* localdecomp:start func_00180770 */
s32 func_00180770(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_00180770 */

/* localdecomp:start func_00180778 */
s32 func_00180778(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[29]) {
        D_001EB570[29](reply, D_001EB380[29]);
    }
    return 0x1C;
}
/* localdecomp:end func_00180778 */

/* localdecomp:start func_001807B0 */
s32 func_001807B0(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_001807B0 */

/* localdecomp:start func_001807B8 */
s32 func_001807B8(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[30]) {
        D_001EB570[30](reply, D_001EB380[30]);
    }
    return 0x1C;
}
/* localdecomp:end func_001807B8 */

/* localdecomp:start func_001807F0 */
s32 func_001807F0(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end func_001807F0 */

/* localdecomp:start func_001807F8 */
s32 func_001807F8(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_001807F8 */

/* localdecomp:start func_00180800 */
s32 func_00180800(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[32]) {
        D_001EB570[32](reply, D_001EB380[32]);
    }
    return 0x40;
}
/* localdecomp:end func_00180800 */

/* localdecomp:start func_00180838 */
s32 func_00180838(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[31]) {
        D_001EB570[31](reply, D_001EB380[31]);
    }
    return 0x40;
}
/* localdecomp:end func_00180838 */

/* localdecomp:start func_00180870 */
s32 func_00180870(void *connection, s32 index, s32 client, void *reply) {
    return 0x3C;
}
/* localdecomp:end func_00180870 */

/* localdecomp:start func_00180878 */
s32 func_00180878(void *connection, s32 index, s32 client, void *reply) {
    return 0x38;
}
/* localdecomp:end func_00180878 */

/* localdecomp:start func_00180880 */
s32 func_00180880(void *connection, s32 index, s32 client, void *reply) {
    return 0x34;
}
/* localdecomp:end func_00180880 */

/* localdecomp:start func_00180888 */
s32 func_00180888(void *connection, s32 index, s32 client, void *reply) {
    return 0x26;
}
/* localdecomp:end func_00180888 */

/* localdecomp:start func_00180890 */
s32 func_00180890(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[33]) {
        D_001EB570[33](reply, D_001EB380[33]);
    }
    return 0x48;
}
/* localdecomp:end func_00180890 */

/* localdecomp:start func_001808C8 */
s32 func_001808C8(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_001808C8 */

/* localdecomp:start func_001808D0 */
s32 func_001808D0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[34]) {
        D_001EB570[34](reply, D_001EB380[34]);
    }
    return 0x1C;
}
/* localdecomp:end func_001808D0 */

/* localdecomp:start func_00180908 */
s32 func_00180908(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_00180908 */

/* localdecomp:start func_00180910 */
s32 func_00180910(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[35]) {
        D_001EB570[35](reply, D_001EB380[35]);
    }
    return 0x1C;
}
/* localdecomp:end func_00180910 */

/* localdecomp:start func_00180948 */
s32 func_00180948(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_00180948 */

/* localdecomp:start func_00180950 */
s32 func_00180950(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[36]) {
        D_001EB570[36](reply, D_001EB380[36]);
    }
    return 0x120;
}
/* localdecomp:end func_00180950 */

/* localdecomp:start func_00180988 */
s32 func_00180988(void *connection, s32 index, s32 client, void *reply) {
    return 0x18;
}
/* localdecomp:end func_00180988 */

/* localdecomp:start func_00180990 */
s32 func_00180990(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_00180990 */

/* localdecomp:start func_00180998 */
s32 func_00180998(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_00180998 */

/* localdecomp:start func_001809A0 */
s32 func_001809A0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[37]) {
        D_001EB570[37](reply, D_001EB380[37]);
    }
    return 0x40C;
}
/* localdecomp:end func_001809A0 */

/* localdecomp:start func_001809D8 */
s32 func_001809D8(void *connection, s32 index, s32 client, void *reply) {
    return 0x34;
}
/* localdecomp:end func_001809D8 */

/* localdecomp:start func_001809E0 */
s32 func_001809E0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[38]) {
        D_001EB570[38](reply, D_001EB380[38]);
    }
    return 0x1C;
}
/* localdecomp:end func_001809E0 */

/* localdecomp:start func_00180A18 */
s32 func_00180A18(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_00180A18 */

/* localdecomp:start func_00180A20 */
s32 func_00180A20(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[39]) {
        D_001EB570[39](reply, D_001EB380[39]);
    }
    return 0x1C;
}
/* localdecomp:end func_00180A20 */

/* localdecomp:start func_00180A58 */
s32 func_00180A58(void *connection, s32 index, s32 client, void *reply) {
    return 0x26;
}
/* localdecomp:end func_00180A58 */

/* localdecomp:start func_00180A60 */
s32 func_00180A60(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[40]) {
        D_001EB570[40](reply, D_001EB380[40]);
    }
    return 0x2C;
}
/* localdecomp:end func_00180A60 */

/* localdecomp:start func_00180A98 */
s32 func_00180A98(void *connection, s32 index, s32 client, void *reply) {
    return 0x4C;
}
/* localdecomp:end func_00180A98 */

/* localdecomp:start func_00180AA0 */
s32 func_00180AA0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[74]) {
        D_001EB570[74](reply, D_001EB380[74]);
    }
    return 0x20;
}
/* localdecomp:end func_00180AA0 */

/* localdecomp:start func_00180AD8 */
s32 func_00180AD8(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_00180AD8 */

/* localdecomp:start func_00180AE0 */
s32 func_00180AE0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[75]) {
        D_001EB570[75](reply, D_001EB380[75]);
    }
    return 0x1C;
}
/* localdecomp:end func_00180AE0 */

/* localdecomp:start func_00180B18 */
s32 func_00180B18(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end func_00180B18 */

/* localdecomp:start func_00180B20 */
s32 func_00180B20(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[76]) {
        D_001EB570[76](reply, D_001EB380[76]);
    }
    return 0x168;
}
/* localdecomp:end func_00180B20 */

/* localdecomp:start func_00180B58 */
s32 func_00180B58(void *connection, s32 index, s32 client, void *reply) {
    return 0x4C;
}
/* localdecomp:end func_00180B58 */

/* localdecomp:start func_00180B60 */
s32 func_00180B60(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[77]) {
        D_001EB570[77](reply, D_001EB380[77]);
    }
    return 0x148;
}
/* localdecomp:end func_00180B60 */

/* localdecomp:start func_00180B98 */
s32 func_00180B98(void *connection, s32 index, s32 client, void *reply) {
    return 0x4C;
}
/* localdecomp:end func_00180B98 */

/* localdecomp:start func_00180BA0 */
s32 func_00180BA0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[78]) {
        D_001EB570[78](reply, D_001EB380[78]);
    }
    return 0x1C;
}
/* localdecomp:end func_00180BA0 */

/* localdecomp:start func_00180BD8 */
s32 func_00180BD8(void *connection, s32 index, s32 client, void *reply) {
    return 0xF4;
}
/* localdecomp:end func_00180BD8 */

/* localdecomp:start func_00180BE0 */
s32 func_00180BE0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[79]) {
        D_001EB570[79](reply, D_001EB380[79]);
    }
    return 0x1C;
}
/* localdecomp:end func_00180BE0 */

/* localdecomp:start func_00180C18 */
s32 func_00180C18(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end func_00180C18 */

/* localdecomp:start func_00180C20 */
s32 func_00180C20(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[80]) {
        D_001EB570[80](reply, D_001EB380[80]);
    }
    return 0x1C;
}
/* localdecomp:end func_00180C20 */

/* localdecomp:start func_00180C58 */
s32 func_00180C58(void *connection, s32 index, s32 client, void *reply) {
    return 0xF4;
}
/* localdecomp:end func_00180C58 */

/* localdecomp:start func_00180C60 */
s32 func_00180C60(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[81]) {
        D_001EB570[81](reply, D_001EB380[81]);
    }
    return 0x1C;
}
/* localdecomp:end func_00180C60 */

/* localdecomp:start func_00180C98 */
s32 func_00180C98(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end func_00180C98 */

/* localdecomp:start func_00180CA0 */
s32 func_00180CA0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[82]) {
        D_001EB570[82](reply, D_001EB380[82]);
    }
    return 0x118;
}
/* localdecomp:end func_00180CA0 */

/* localdecomp:start func_00180CD8 */
s32 func_00180CD8(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end func_00180CD8 */

/* localdecomp:start func_00180CE0 */
s32 func_00180CE0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[83]) {
        D_001EB570[83](reply, D_001EB380[83]);
    }
    return 0x114;
}
/* localdecomp:end func_00180CE0 */

/* localdecomp:start func_00180D18 */
s32 func_00180D18(void *connection, s32 index, s32 client, void *reply) {
    return 0xF8;
}
/* localdecomp:end func_00180D18 */

/* localdecomp:start func_00180D20 */
s32 func_00180D20(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[84]) {
        D_001EB570[84](reply, D_001EB380[84]);
    }
    return 0x1C;
}
/* localdecomp:end func_00180D20 */

/* localdecomp:start func_00180D58 */
s32 func_00180D58(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_00180D58 */

/* localdecomp:start func_00180D60 */
s32 func_00180D60(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[85]) {
        D_001EB570[85](reply, D_001EB380[85]);
    }
    return 0x1C;
}
/* localdecomp:end func_00180D60 */

/* localdecomp:start func_00180D98 */
s32 func_00180D98(void *connection, s32 index, s32 client, void *reply) {
    return 0xF4;
}
/* localdecomp:end func_00180D98 */

/* localdecomp:start func_00180DA0 */
s32 func_00180DA0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[86]) {
        D_001EB570[86](reply, D_001EB380[86]);
    }
    return 0x1C;
}
/* localdecomp:end func_00180DA0 */

/* localdecomp:start func_00180DD8 */
s32 func_00180DD8(void *connection, s32 index, s32 client, void *reply) {
    return 0x34;
}
/* localdecomp:end func_00180DD8 */

/* localdecomp:start func_00180DE0 */
s32 func_00180DE0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[87]) {
        D_001EB570[87](reply, D_001EB380[87]);
    }
    return 0xEC;
}
/* localdecomp:end func_00180DE0 */

/* localdecomp:start func_00180E18 */
s32 func_00180E18(void *connection, s32 index, s32 client, void *reply) {
    return 0xEE;
}
/* localdecomp:end func_00180E18 */

/* localdecomp:start func_00180E20 */
s32 func_00180E20(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[88]) {
        D_001EB570[88](reply, D_001EB380[88]);
    }
    return 0x1C;
}
/* localdecomp:end func_00180E20 */

/* localdecomp:start func_00180E58 */
s32 func_00180E58(void *connection, s32 index, s32 client, void *reply) {
    return 0xF4;
}
/* localdecomp:end func_00180E58 */

/* localdecomp:start func_00180E60 */
s32 func_00180E60(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[89]) {
        D_001EB570[89](reply, D_001EB380[89]);
    }
    return 0x1C;
}
/* localdecomp:end func_00180E60 */

/* localdecomp:start func_00180E98 */
s32 func_00180E98(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_00180E98 */

/* localdecomp:start func_00180EA0 */
s32 func_00180EA0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[90]) {
        D_001EB570[90](reply, D_001EB380[90]);
    }
    return 0x1C;
}
/* localdecomp:end func_00180EA0 */

/* localdecomp:start func_00180ED8 */
s32 func_00180ED8(void *connection, s32 index, s32 client, void *reply) {
    return 0xF8;
}
/* localdecomp:end func_00180ED8 */

/* localdecomp:start func_00180EE0 */
s32 func_00180EE0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[91]) {
        D_001EB570[91](reply, D_001EB380[91]);
    }
    return 0x1C;
}
/* localdecomp:end func_00180EE0 */

/* localdecomp:start func_00180F18 */
s32 func_00180F18(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_00180F18 */

/* localdecomp:start func_00180F20 */
s32 func_00180F20(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[92]) {
        D_001EB570[92](reply, D_001EB380[92]);
    }
    return 0x1C;
}
/* localdecomp:end func_00180F20 */

/* localdecomp:start func_00180F58 */
s32 func_00180F58(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end func_00180F58 */

/* localdecomp:start func_00180F60 */
s32 func_00180F60(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[96]) {
        D_001EB570[96](reply, D_001EB380[96]);
    }
    return 0x170;
}
/* localdecomp:end func_00180F60 */

/* localdecomp:start func_00180F98 */
s32 func_00180F98(void *connection, s32 index, s32 client, void *reply) {
    return 0x3C;
}
/* localdecomp:end func_00180F98 */

/* localdecomp:start func_00180FA0 */
s32 func_00180FA0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[97]) {
        D_001EB570[97](reply, D_001EB380[97]);
    }
    return 0x1C4;
}
/* localdecomp:end func_00180FA0 */

/* localdecomp:start func_00180FD8 */
s32 func_00180FD8(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_00180FD8 */

/* localdecomp:start func_00180FE0 */
s32 func_00180FE0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[93]) {
        D_001EB570[93](reply, D_001EB380[93]);
    }
    return 0x1C;
}
/* localdecomp:end func_00180FE0 */

/* localdecomp:start func_00181018 */
s32 func_00181018(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end func_00181018 */

/* localdecomp:start func_00181020 */
s32 func_00181020(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[94]) {
        D_001EB570[94](reply, D_001EB380[94]);
    }
    return 0xF0;
}
/* localdecomp:end func_00181020 */

/* localdecomp:start func_00181058 */
s32 func_00181058(void *connection, s32 index, s32 client, void *reply) {
    return 0x38;
}
/* localdecomp:end func_00181058 */

/* localdecomp:start func_00181060 */
s32 func_00181060(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[95]) {
        D_001EB570[95](reply, D_001EB380[95]);
    }
    return 0x28;
}
/* localdecomp:end func_00181060 */

/* localdecomp:start func_00181098 */
s32 func_00181098(void *connection, s32 index, s32 client, void *reply) {
    return 0x12C;
}
/* localdecomp:end func_00181098 */

/* localdecomp:start func_001810A0 */
s32 func_001810A0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[98]) {
        D_001EB570[98](reply, D_001EB380[98]);
    }
    return 0x1C;
}
/* localdecomp:end func_001810A0 */

/* localdecomp:start func_001810D8 */
s32 func_001810D8(void *connection, s32 index, s32 client, void *reply) {
    return 0x26;
}
/* localdecomp:end func_001810D8 */

/* localdecomp:start func_001810E0 */
s32 func_001810E0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[42]) {
        D_001EB570[42](reply, D_001EB380[42]);
    }
    return 0x30;
}
/* localdecomp:end func_001810E0 */

/* localdecomp:start func_00181118 */
s32 func_00181118(void *connection, s32 index, s32 client, void *reply) {
    return 0x26;
}
/* localdecomp:end func_00181118 */

/* localdecomp:start func_00181120 */
s32 func_00181120(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[41]) {
        D_001EB570[41](reply, D_001EB380[41]);
    }
    return 0x4D;
}
/* localdecomp:end func_00181120 */

/* localdecomp:start func_00181158 */
s32 func_00181158(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end func_00181158 */

/* localdecomp:start func_00181160 */
s32 func_00181160(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[43]) {
        D_001EB570[43](reply, D_001EB380[43]);
    }
    return 0x28;
}
/* localdecomp:end func_00181160 */

/* localdecomp:start func_00181198 */
s32 func_00181198(void *connection, s32 index, s32 client, void *reply) {
    return 0x38;
}
/* localdecomp:end func_00181198 */

/* localdecomp:start func_001811A0 */
s32 func_001811A0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[44]) {
        D_001EB570[44](reply, D_001EB380[44]);
    }
    return 0x1C;
}
/* localdecomp:end func_001811A0 */

/* localdecomp:start func_001811D8 */
s32 func_001811D8(void *connection, s32 index, s32 client, void *reply) {
    return 0x46;
}
/* localdecomp:end func_001811D8 */

/* localdecomp:start func_001811E0 */
s32 func_001811E0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[11]) {
        D_001EB570[11](reply, D_001EB380[11]);
    }
    return 0x1C;
}
/* localdecomp:end func_001811E0 */

/* localdecomp:start func_00181218 */
s32 func_00181218(void *connection, s32 index, s32 client, void *reply) {
    return 0x46;
}
/* localdecomp:end func_00181218 */

/* localdecomp:start func_00181220 */
s32 func_00181220(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[3]) {
        D_001EB570[3](reply, D_001EB380[3]);
    }
    return 0x20;
}
/* localdecomp:end func_00181220 */

/* localdecomp:start func_00181258 */
s32 func_00181258(void *connection, s32 index, s32 client, void *reply) {
    return 0x26;
}
/* localdecomp:end func_00181258 */

/* localdecomp:start func_00181260 */
s32 func_00181260(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[45]) {
        D_001EB570[45](reply, D_001EB380[45]);
    }
    return 0x64;
}
/* localdecomp:end func_00181260 */

/* localdecomp:start func_00181298 */
s32 func_00181298(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_00181298 */

/* localdecomp:start func_001812A0 */
s32 func_001812A0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[46]) {
        D_001EB570[46](reply, D_001EB380[46]);
    }
    return 0x1C;
}
/* localdecomp:end func_001812A0 */

/* localdecomp:start func_001812D8 */
s32 func_001812D8(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_001812D8 */

/* localdecomp:start func_001812E0 */
s32 func_001812E0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[99]) {
        D_001EB570[99](reply, D_001EB380[99]);
    }
    return 0x44;
}
/* localdecomp:end func_001812E0 */

/* localdecomp:start func_00181318 */
s32 func_00181318(void *connection, s32 index, s32 client, void *reply) {
    return 0x38;
}
/* localdecomp:end func_00181318 */

/* localdecomp:start func_00181320 */
s32 func_00181320(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[47]) {
        D_001EB570[47](reply, D_001EB380[47]);
    }
    return 0x20;
}
/* localdecomp:end func_00181320 */

/* localdecomp:start func_00181358 */
s32 func_00181358(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end func_00181358 */

/* localdecomp:start func_00181360 */
s32 func_00181360(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[48]) {
        D_001EB570[48](reply, D_001EB380[48]);
    }
    return 0x20;
}
/* localdecomp:end func_00181360 */

/* localdecomp:start func_00181398 */
s32 func_00181398(void *connection, s32 index, s32 client, void *reply) {
    return 0x3C;
}
/* localdecomp:end func_00181398 */

/* localdecomp:start func_001813A0 */
s32 func_001813A0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[49]) {
        D_001EB570[49](reply, D_001EB380[49]);
    }
    return 0x48;
}
/* localdecomp:end func_001813A0 */

/* localdecomp:start func_001813D8 */
s32 func_001813D8(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_001813D8 */

/* localdecomp:start func_001813E0 */
s32 func_001813E0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[50]) {
        D_001EB570[50](reply, D_001EB380[50]);
    }
    return 0x1C;
}
/* localdecomp:end func_001813E0 */

/* localdecomp:start func_00181418 */
s32 func_00181418(void *connection, s32 index, s32 client, void *reply) {
    return 0x6C;
}
/* localdecomp:end func_00181418 */

/* localdecomp:start func_00181420 */
s32 func_00181420(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[51]) {
        D_001EB570[51](reply, D_001EB380[51]);
    }
    return 0x5C;
}
/* localdecomp:end func_00181420 */

/* localdecomp:start func_00181458 */
s32 func_00181458(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[52]) {
        D_001EB570[52](reply, D_001EB380[52]);
    }
    return 0x8;
}
/* localdecomp:end func_00181458 */

/* localdecomp:start func_00181490 */
s32 func_00181490(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_00181490 */

/* localdecomp:start func_00181498 */
s32 func_00181498(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[53]) {
        D_001EB570[53](reply, D_001EB380[53]);
    }
    return 0x20;
}
/* localdecomp:end func_00181498 */

/* localdecomp:start func_001814D0 */
s32 func_001814D0(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_001814D0 */

/* localdecomp:start func_001814D8 */
s32 func_001814D8(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[54]) {
        D_001EB570[54](reply, D_001EB380[54]);
    }
    return 0x20;
}
/* localdecomp:end func_001814D8 */

/* localdecomp:start func_00181510 */
s32 func_00181510(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_00181510 */

/* localdecomp:start func_00181518 */
s32 func_00181518(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[55]) {
        D_001EB570[55](reply, D_001EB380[55]);
    }
    return 0x44;
}
/* localdecomp:end func_00181518 */

/* localdecomp:start func_00181550 */
s32 func_00181550(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end func_00181550 */

/* localdecomp:start func_00181558 */
s32 func_00181558(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[56]) {
        D_001EB570[56](reply, D_001EB380[56]);
    }
    return 0x24;
}
/* localdecomp:end func_00181558 */

/* localdecomp:start func_00181590 */
s32 func_00181590(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end func_00181590 */

/* localdecomp:start func_00181598 */
s32 func_00181598(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[57]) {
        D_001EB570[57](reply, D_001EB380[57]);
    }
    return 0x1C;
}
/* localdecomp:end func_00181598 */

/* localdecomp:start func_001815D0 */
s32 func_001815D0(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end func_001815D0 */

/* localdecomp:start func_001815D8 */
s32 func_001815D8(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[58]) {
        D_001EB570[58](reply, D_001EB380[58]);
    }
    return 0x1C;
}
/* localdecomp:end func_001815D8 */

/* localdecomp:start func_00181610 */
s32 func_00181610(void *connection, s32 index, s32 client, void *reply) {
    return 0x28;
}
/* localdecomp:end func_00181610 */

/* localdecomp:start func_00181618 */
s32 func_00181618(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[100]) {
        D_001EB570[100](reply, D_001EB380[100]);
    }
    return 0x48;
}
/* localdecomp:end func_00181618 */

/* localdecomp:start func_00181650 */
s32 func_00181650(void *connection, s32 index, s32 client, void *reply) {
    return 0x24;
}
/* localdecomp:end func_00181650 */

/* localdecomp:start func_00181658 */
s32 func_00181658(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[101]) {
        D_001EB570[101](reply, D_001EB380[101]);
    }
    return 0x24;
}
/* localdecomp:end func_00181658 */

/* localdecomp:start func_00181690 */
s32 func_00181690(void *connection, s32 index, s32 client, void *reply) {
    return 0x15;
}
/* localdecomp:end func_00181690 */

/* localdecomp:start func_00181698 */
s32 func_00181698(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[61]) {
        D_001EB570[61](reply, D_001EB380[61]);
    }
    return 0xD0;
}
/* localdecomp:end func_00181698 */

/* localdecomp:start func_001816D0 */
s32 func_001816D0(void *connection, s32 index, s32 client, void *reply) {
    return 0x1C;
}
/* localdecomp:end func_001816D0 */

/* localdecomp:start func_001816D8 */
s32 func_001816D8(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[62]) {
        D_001EB570[62](reply, D_001EB380[62]);
    }
    return 0x20;
}
/* localdecomp:end func_001816D8 */

/* localdecomp:start func_00181710 */
s32 func_00181710(void *connection, s32 index, s32 client, void *reply) {
    return 0x1C;
}
/* localdecomp:end func_00181710 */

/* localdecomp:start func_00181718 */
s32 func_00181718(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[63]) {
        D_001EB570[63](reply, D_001EB380[63]);
    }
    return 0xD0;
}
/* localdecomp:end func_00181718 */

/* localdecomp:start func_00181750 */
s32 func_00181750(void *connection, s32 index, s32 client, void *reply) {
    return 0x24;
}
/* localdecomp:end func_00181750 */

/* localdecomp:start func_00181758 */
s32 func_00181758(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[102]) {
        D_001EB570[102](reply, D_001EB380[102]);
    }
    return 0x1DC;
}
/* localdecomp:end func_00181758 */

/* localdecomp:start func_00181790 */
s32 func_00181790(void *connection, s32 index, s32 client, void *reply) {
    return 0x1A;
}
/* localdecomp:end func_00181790 */

/* localdecomp:start func_00181798 */
s32 func_00181798(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[64]) {
        D_001EB570[64](reply, D_001EB380[64]);
    }
    return 0x190;
}
/* localdecomp:end func_00181798 */

/* localdecomp:start func_001817D0 */
s32 func_001817D0(void *connection, s32 index, s32 client, void *reply) {
    return 0x1A;
}
/* localdecomp:end func_001817D0 */

/* localdecomp:start func_001817D8 */
s32 func_001817D8(void *connection, s32 index, s32 client, void *reply) {
    return 0x1A;
}
/* localdecomp:end func_001817D8 */

/* localdecomp:start func_001817E0 */
s32 func_001817E0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[65]) {
        D_001EB570[65](reply, D_001EB380[65]);
    }
    return 0x80;
}
/* localdecomp:end func_001817E0 */

/* localdecomp:start func_00181818 */
s32 func_00181818(void *connection, s32 index, s32 client, void *reply) {
    return 0x28;
}
/* localdecomp:end func_00181818 */

/* localdecomp:start func_00181820 */
s32 func_00181820(void *connection, s32 index, s32 client, void *reply) {
    return 0x28;
}
/* localdecomp:end func_00181820 */

/* localdecomp:start func_00181828 */
s32 func_00181828(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[66]) {
        D_001EB570[66](reply, D_001EB380[66]);
    }
    return 0x1D8;
}
/* localdecomp:end func_00181828 */

/* localdecomp:start func_00181860 */
s32 func_00181860(void *connection, s32 index, s32 client, void *reply) {
    return 0xFD;
}
/* localdecomp:end func_00181860 */

/* localdecomp:start func_00181868 */
s32 func_00181868(void *connection, s32 index, s32 client, void *reply) {
    return 0x58;
}
/* localdecomp:end func_00181868 */

/* localdecomp:start func_00181870 */
s32 func_00181870(void *connection, s32 index, s32 client, void *reply) {
    return 0x1AC;
}
/* localdecomp:end func_00181870 */

/* localdecomp:start func_00181878 */
s32 func_00181878(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[68]) {
        D_001EB570[68](reply, D_001EB380[68]);
    }
    return 0x1C;
}
/* localdecomp:end func_00181878 */

/* localdecomp:start func_001818B0 */
s32 func_001818B0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[68]) {
        D_001EB570[68](reply, D_001EB380[68]);
    }
    return 0x1C;
}
/* localdecomp:end func_001818B0 */

/* localdecomp:start func_001818E8 */
s32 func_001818E8(void *connection, s32 index, s32 client, void *reply) {
    return 0x1C;
}
/* localdecomp:end func_001818E8 */

/* localdecomp:start func_001818F0 */
s32 func_001818F0(void *connection, s32 index, s32 client, void *reply) {
    return 0x20;
}
/* localdecomp:end func_001818F0 */

/* localdecomp:start func_001818F8 */
s32 func_001818F8(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[69]) {
        D_001EB570[69](reply, D_001EB380[69]);
    }
    return 0x58;
}
/* localdecomp:end func_001818F8 */

/* localdecomp:start func_00181930 */
s32 func_00181930(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[70]) {
        D_001EB570[70](reply, D_001EB380[70]);
    }
    return 0x1B0;
}
/* localdecomp:end func_00181930 */

/* localdecomp:start func_00181968 */
s32 func_00181968(void *connection, s32 index, s32 client, void *reply) {
    return 0x24;
}
/* localdecomp:end func_00181968 */

/* localdecomp:start func_00181970 */
s32 func_00181970(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[67]) {
        D_001EB570[67](reply, D_001EB380[67]);
    }
    return 0x24;
}
/* localdecomp:end func_00181970 */

/* localdecomp:start func_001819A8 */
s32 func_001819A8(void *connection, s32 index, s32 client, void *reply) {
    return 0x1D8;
}
/* localdecomp:end func_001819A8 */

/* localdecomp:start func_001819B0 */
s32 func_001819B0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[103]) {
        D_001EB570[103](reply, D_001EB380[103]);
    }
    return 0xC8;
}
/* localdecomp:end func_001819B0 */

/* localdecomp:start func_001819E8 */
s32 func_001819E8(void *connection, s32 index, s32 client, void *reply) {
    return 0xCC;
}
/* localdecomp:end func_001819E8 */

/* localdecomp:start func_001819F0 */
s32 func_001819F0(void *connection, s32 index, s32 client, void *reply) {
    return 0x1FC;
}
/* localdecomp:end func_001819F0 */

/* localdecomp:start func_001819F8 */
/* A voice data reply: where the block starts in the buffer 0017FD50 recorded,
 * two values, the status and the name. */
/* An enum has its own alias set in this compiler, so the status load is not
 * ordered against the s32 stores. */
typedef enum { VOICE_STATUS_OK } VoiceStatus_001819F8;

typedef struct {
    s32 offset;
    s32 field04;
    s32 more;
    VoiceStatus_001819F8 status;
    char name[0x15];
} VoiceReply_001819F8;

/* The message given to the callback: up to 0x1D0 bytes of the buffer, then
 * the reply's values. */
typedef struct {
    u8 data[0x1D0];
    s32 offset;
    s32 length;
    s32 field04;
    s32 more;
    s32 status;
    char name[0x15];
    u8 pad1F9[3];
} VoiceMessage_001819F8;

extern s32 D_001A30D8;
extern s32 D_0023FFF0;
extern s32 D_0023FFF4;
extern void *func_0011D380(void *, const void *, u32);
extern s32 func_0017DFA8(s32, s32, s32, void *);

s32 func_001819F8(void *connection, s32 index, s32 client, void *data) {
    VoiceReply_001819F8 *reply = data;
    VoiceMessage_001819F8 message;
    s32 length;

    message.offset = reply->offset;
    message.length = 0;
    message.field04 = reply->field04;
    message.more = reply->more;
    message.status = reply->status;
    func_0011D380(message.name, reply->name, sizeof(message.name));
    if (message.more != 0) {
        length = D_0023FFF4 - message.offset;
        if (length > 0x1D0) {
            length = 0x1D0;
        }
        message.length = length;
        func_0011D380(message.data, (void *)(D_0023FFF0 + message.offset), length);
    }
    if (D_001A30D8 != 1) {
        message.status = -0x3C6;
    }
    if (D_001EB570[104]) {
        D_001EB570[104](&message, D_001EB380[104]);
    }
    func_0017DFA8(1, 0xA8, sizeof(message), &message);
    return 0x28;
}
/* localdecomp:end func_001819F8 */

/* localdecomp:start func_00181AD0 */
s32 func_00181AD0(void *connection, s32 index, s32 client, void *reply) {
    return 0xC4;
}
/* localdecomp:end func_00181AD0 */

/* localdecomp:start func_00181AD8 */
s32 func_00181AD8(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[105]) {
        D_001EB570[105](reply, D_001EB380[105]);
    }
    return 0xC8;
}
/* localdecomp:end func_00181AD8 */

/* localdecomp:start func_00181B10 */
s32 func_00181B10(void *connection, s32 index, s32 client, void *reply) {
    return 0xC4;
}
/* localdecomp:end func_00181B10 */

/* localdecomp:start func_00181B18 */
s32 func_00181B18(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[106]) {
        D_001EB570[106](reply, D_001EB380[106]);
    }
    return 0x1FC;
}
/* localdecomp:end func_00181B18 */

/* localdecomp:start func_00181B50 */
s32 func_00181B50(void *connection, s32 index, s32 client, void *reply) {
    return 0xC4;
}
/* localdecomp:end func_00181B50 */

/* localdecomp:start func_00181B58 */
s32 func_00181B58(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[107]) {
        D_001EB570[107](reply, D_001EB380[107]);
    }
    return 0x1FC;
}
/* localdecomp:end func_00181B58 */

/* localdecomp:start func_00181B90 */
s32 func_00181B90(void *connection, s32 index, s32 client, void *reply) {
    return 0xC4;
}
/* localdecomp:end func_00181B90 */

/* localdecomp:start func_00181B98 */
s32 func_00181B98(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[108]) {
        D_001EB570[108](reply, D_001EB380[108]);
    }
    return 0x1C;
}
/* localdecomp:end func_00181B98 */

/* localdecomp:start func_00181BD0 */
s32 func_00181BD0(void *connection, s32 index, s32 client, void *reply) {
    return 0xB0;
}
/* localdecomp:end func_00181BD0 */

/* localdecomp:start func_00181BD8 */
s32 func_00181BD8(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[109]) {
        D_001EB570[109](reply, D_001EB380[109]);
    }
    return 0xC8;
}
/* localdecomp:end func_00181BD8 */

/* localdecomp:start func_00181C10 */
s32 func_00181C10(void *connection, s32 index, s32 client, void *reply) {
    return 0x1D8;
}
/* localdecomp:end func_00181C10 */

/* localdecomp:start func_00181C18 */
s32 func_00181C18(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[110]) {
        D_001EB570[110](reply, D_001EB380[110]);
    }
    return 0xC8;
}
/* localdecomp:end func_00181C18 */

/* localdecomp:start func_00181C50 */
s32 func_00181C50(void *connection, s32 index, s32 client, void *reply) {
    return 0xC4;
}
/* localdecomp:end func_00181C50 */

/* localdecomp:start func_00181C58 */
s32 func_00181C58(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[111]) {
        D_001EB570[111](reply, D_001EB380[111]);
    }
    return 0x1DC;
}
/* localdecomp:end func_00181C58 */

/* localdecomp:start func_00181C90 */
s32 func_00181C90(void *connection, s32 index, s32 client, void *reply) {
    return 0x1FC;
}
/* localdecomp:end func_00181C90 */

/* localdecomp:start func_00181C98 */
s32 func_00181C98(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[112]) {
        D_001EB570[112](reply, D_001EB380[112]);
    }
    return 0xC8;
}
/* localdecomp:end func_00181C98 */

/* localdecomp:start func_00181CD0 */
s32 func_00181CD0(void *connection, s32 index, s32 client, void *reply) {
    return 0x1FC;
}
/* localdecomp:end func_00181CD0 */

/* localdecomp:start func_00181CD8 */
s32 func_00181CD8(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[113]) {
        D_001EB570[113](reply, D_001EB380[113]);
    }
    return 0x200;
}
/* localdecomp:end func_00181CD8 */

/* localdecomp:start func_00181D10 */
s32 func_00181D10(void *connection, s32 index, s32 client, void *reply) {
    return 0x14D;
}
/* localdecomp:end func_00181D10 */

/* localdecomp:start func_00181D18 */
s32 func_00181D18(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[114]) {
        D_001EB570[114](reply, D_001EB380[114]);
    }
    return 0x200;
}
/* localdecomp:end func_00181D18 */

/* localdecomp:start func_00181D50 */
s32 func_00181D50(void *connection, s32 index, s32 client, void *reply) {
    return 0xC4;
}
/* localdecomp:end func_00181D50 */

/* localdecomp:start func_00181D58 */
s32 func_00181D58(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[115]) {
        D_001EB570[115](reply, D_001EB380[115]);
    }
    return 0x1C;
}
/* localdecomp:end func_00181D58 */

/* localdecomp:start func_00181D90 */
s32 func_00181D90(void *connection, s32 index, s32 client, void *reply) {
    return 0x24;
}
/* localdecomp:end func_00181D90 */

/* localdecomp:start func_00181D98 */
extern s32 D_001A3104;

s32 func_00181D98(void *connection, s32 index, s32 client, void *data) {
    u8 *reply = data;
    if ((s8)reply[0x11C] == 1) {
        D_001A3104 |= 2;
    }
    if (D_001EB570[59]) {
        D_001EB570[59](reply, D_001EB380[59]);
    }
    return 0x120;
}
/* localdecomp:end func_00181D98 */

/* localdecomp:start func_00181DF0 */
s32 func_00181DF0(void *connection, s32 index, s32 client, void *reply) {
    return 0x230;
}
/* localdecomp:end func_00181DF0 */

/* localdecomp:start func_00181DF8 */
s32 func_00181DF8(void *connection, s32 index, s32 client, void *reply) {
    return 0x24;
}
/* localdecomp:end func_00181DF8 */

/* localdecomp:start func_00181E00 */
s32 func_00181E00(void *connection, s32 index, s32 client, void *reply) {
    return 0x338;
}
/* localdecomp:end func_00181E00 */

/* localdecomp:start func_00181E08 */
typedef struct {
    char messageId[21];
    s32 status;
    u32 fields;
    s32 value20;
    u8 block24[128];
    u8 blockA4[128];
    s32 value124;
    u8 block128[256];
    s32 values228[3];
    u8 field234[8];
    u8 block23C[128];
    u8 block2BC[128];
    s8 last;
} LobbyOptions;
extern void *func_0011D534(void *, s32, u32);
extern s32 D_001A3100;
extern s32 D_001A3104;

s32 func_00181E08(void *connection, s32 index, s32 client, void *data) {
    LobbyOptions out;
    u8 *p = data;

    func_0011D534(&out, 0, sizeof(out));
    __builtin_memcpy(out.messageId, p, 21);
    p += 21;
    __builtin_memcpy(&out.status, p, 4);
    p += 4;
    __builtin_memcpy(&out.fields, p, 4);
    p += 4;
    if (out.fields & 4) {
        __builtin_memcpy(&out.value20, p, 4);
        p += 4;
    }
    if (out.fields & 8) {
        __builtin_memcpy(out.block24, p, 128);
        p += 128;
    }
    if (out.fields & 0x10) {
        __builtin_memcpy(out.blockA4, p, 128);
        p += 128;
        __builtin_memcpy(&out.value124, p, 4);
        p += 4;
    }
    if (out.fields & 0x20) {
        __builtin_memcpy(out.block128, p, 256);
        p += 256;
    }
    if (out.fields & 0x40) {
        __builtin_memcpy(&out.values228[0], p, 4);
        p += 4;
        __builtin_memcpy(&out.values228[1], p, 4);
        p += 4;
        __builtin_memcpy(&out.values228[2], p, 4);
        p += 4;
    }
    if (out.fields & 0x80) {
        __builtin_memcpy(out.field234, p, 8);
        p += 8;
        __builtin_memcpy(out.block23C, p, 128);
        p += 128;
    }
    if (out.fields & 0x100) {
        __builtin_memcpy(out.block2BC, p, 128);
        p += 128;
    }
    __builtin_memcpy(&out.last, p, 1);
    p++;
    if (out.last == 1) {
        if ((u32)out.status < 2) {
            D_001A3104 |= out.fields;
        } else {
            D_001A3104 = D_001A3100;
        }
    }
    if (D_001EB570[60]) {
        D_001EB570[60](&out, D_001EB380[60]);
    }
    return p - (u8 *)data;
}
/* localdecomp:end func_00181E08 */
