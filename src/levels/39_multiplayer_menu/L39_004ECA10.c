#include "common.h"

/* declared by functions of L39_004E5210.c, which this file was cut from */
void func_L39_004EACC8_004EACC8(s32 a0) __asm__("func_L39_004EACC8");
void func_L39_004EACD8_004EACD8(s32 a0) __asm__("func_L39_004EACD8");
void func_L39_004EACE8_004EACE8(s32 a0) __asm__("func_L39_004EACE8");

/* declared by functions of L39_004EC830.c, which this file was cut from */
extern s32 func_11D2EC(void *, void *, s32);
typedef struct {
    s32 type;
    s32 save_type;
    s32 references;
    void *rsa;
} PKEY_004EC870;
typedef struct {
    void *x509;
    PKEY_004EC870 *privatekey;
} CPK_004EC870;
typedef struct {
    s32 pad0;
    CPK_004EC870 *key;
    s32 valid;
    u8 padC[0x40 - 0xC];
    CPK_004EC870 pkeys[5];
} CERT_004EC870;
extern void *func_L39_004BBDE0(void *);
extern s32 func_L39_004EB798(void *, void *);
extern s32 func_L39_004CBFC8(void *, void *);
extern void func_L39_004DE0C8(void);
extern s32 func_L39_004EABF0(void *);
extern s32 func_L39_004BC3D8(void *, void *);
extern void func_L39_004BBBA0(void *);
extern void func_L39_004BC420(void *);
extern s32 func_L39_004BECF0(s32 *, s32, s32, const char *, s32);
extern void func_L39_004BC6C8(s32, s32, s32, const char *, s32);
extern char D_L39_00477860[];

/* localdecomp:start func_L39_004ECA10 */
extern s32 func_139328(u8 *);
extern s32 func_L39_004ECAB8(u8 *);
extern s32 func_L39_004ECAD8(s32, s32, s32);
extern s32 func_L39_004ECB48(s32 *);

s32 func_L39_004ECA10(void) {
    u8 buf[8];
    s32 v[7];

    if (func_139328(buf) == 0 || buf[0] != 0) {
        return -1;
    }
    do {
        v[5] = func_L39_004ECAB8(buf + 7) + 100;
        v[4] = func_L39_004ECAB8(buf + 6) - 1;
        v[3] = func_L39_004ECAB8(buf + 5);
    } while (0);
    do { v[2] = func_L39_004ECAB8(buf + 3); } while (0);
    do { v[1] = func_L39_004ECAB8(buf + 2); } while (0);
    v[0] = func_L39_004ECAB8(buf + 1);
    v[6] = func_L39_004ECAD8(v[5] + 0x76C, v[4], v[3]);
    return func_L39_004ECB48(v);
}
/* localdecomp:end func_L39_004ECA10 */

/* localdecomp:start func_L39_004ECAB8 */
s32 func_L39_004ECAB8(u8 *arg0) {
    u8 temp_v1;

    temp_v1 = *arg0;
    return ((temp_v1 >> 4) * 0xA) + (temp_v1 & 0xF);
}
/* localdecomp:end func_L39_004ECAB8 */
