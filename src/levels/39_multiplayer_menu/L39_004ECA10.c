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

/* ssl_read_clock: Read the console clock and convert the packed calendar to seconds from the
 * epoch. Return -1 on a clock error. */
s32 func_L39_004ECA10(void) {
    u8 bcd[8];
    s32 calendar[7];

    if (func_139328(bcd) == 0 || bcd[0] != 0) {
        return -1;
    }
    do {
        /* The clock gives a two-digit year relative to 2000. The calendar uses 1900. */
        calendar[5] = func_L39_004ECAB8(bcd + 7) + 100;
        calendar[4] = func_L39_004ECAB8(bcd + 6) - 1;
        calendar[3] = func_L39_004ECAB8(bcd + 5);
    } while (0);
    do { calendar[2] = func_L39_004ECAB8(bcd + 3); } while (0);
    do { calendar[1] = func_L39_004ECAB8(bcd + 2); } while (0);
    calendar[0] = func_L39_004ECAB8(bcd + 1);
    calendar[6] = func_L39_004ECAD8(calendar[5] + 0x76C, calendar[4], calendar[3]);
    return func_L39_004ECB48(calendar);
}
/* localdecomp:end func_L39_004ECA10 */

/* localdecomp:start func_L39_004ECAB8 */
/* bcd_to_decimal: Return the decimal value of the two packed digits at byte. */
s32 func_L39_004ECAB8(u8 *byte) {
    u8 packed;

    packed = *byte;
    return ((packed >> 4) * 0xA) + (packed & 0xF);
}
/* localdecomp:end func_L39_004ECAB8 */
