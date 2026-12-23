#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_0044DB30 */
typedef struct { char *s[6]; } ThousandsSeparators;
extern ThousandsSeparators thousands_separators;
extern char grouped_number_millions_format[];
extern char grouped_number_thousands_format[];
extern char grouped_number_plain_format[];
extern s32 libc_sprintf(char *, char *, ...);

/* Writes a number to buf with a thousands separator chosen by language (k mod 6), up to
   millions. */
void format_grouped_number(char *buf, s32 value, s32 language) {
    ThousandsSeparators separators = thousands_separators;
    if (value > 999999) {
        libc_sprintf(buf, grouped_number_millions_format, value / 1000000, separators.s[language % 6], (value % 1000000) / 1000, separators.s[language % 6],
                      (value % 1000000) % 1000);
    } else if (value >= 1000) {
        libc_sprintf(buf, grouped_number_thousands_format, value / 1000, separators.s[language % 6], value % 1000);
    } else {
        libc_sprintf(buf, grouped_number_plain_format, value);
    }
}
/* localdecomp:end func_L03_0044DB30 */

/* localdecomp:start func_L03_0044DC40 */
typedef char *va_list_44A4C8;
extern void format_numbers_va(s32, s32, va_list_44A4C8);
/* Variadic front end of `format_numbers_va`: writes format to out, filling in the numbers that
   follow, ended by -1. */
void func_L03_0044DC40(s32 out, s32 format, ...) {
    va_list_44A4C8 ap;
    ap = (char *)__builtin_next_arg(format)
         - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    format_numbers_va(out, format, ap);
}
/* localdecomp:end func_L03_0044DC40 */

/* localdecomp:start func_L03_0044DC88 */
extern void func_0011BB58(char *, char *, int);
extern void func_L01_003242C8(char *, int, int);

/* from rac2-decomp's func_L01_00324410, renamed */
void format_numbers_va(s32 out_addr, s32 format_addr, va_list_44A4C8 args)
{
    char *out = (char *)out_addr;
    char *src = (char *)format_addr;
    int *nums = (int *)args;
    int numbers[10];
    unsigned char text[32];
    int i;
    int *p;
    int *q;
    unsigned char *read;
    char *write;
    int length;
    int next_number;
    int v;

    p = nums;
    i = 0;
    func_0011BB58((char *)0x70000000, src, 0xFF);

    q = numbers;
    for (;;) {
        p += 2;
        v = p[-2];
        if (v == -1)
            break;
        *q++ = v;
        i++;
        if (i >= 10)
            break;
    }

    read = (unsigned char *)0x70000000;
    write = out;
    next_number = 0;
    while (*read != 0) {
        if (*read == '%') {
            if (read[1] == 'd') {
                v = next_number++;
                read += 2;
            } else {
                v = read[1] - '0';
                read += 3;
            }
            func_L01_003242C8((char *)text, numbers[v], 0);
            length = 0;
            if (*text != 0) {
                while (text[length] != 0 && length < 32) {
                    *write = text[length];
                    length++;
                    write++;
                }
            }
            *write = 0;
        } else {
            *write = *read;
            read++;
            write++;
        }
    }
    *write = 0;
}
/* localdecomp:end func_L03_0044DC88 */

LINKER_REMNANT("asm/levels", func_L03_0044DDC8);
