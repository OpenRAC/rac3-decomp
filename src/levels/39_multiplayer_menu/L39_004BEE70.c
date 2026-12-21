#include "common.h"

/* localdecomp:start func_L39_004BEE70 */
/* OpenSSL 0.9.4's CRYPTO_set_mem_functions (mem.c: malloc_locked_func 0046489C, free_locked_func 004648A0,
   malloc_func 004648A4, realloc_func 004648A8, free_func 004648AC) */
extern char *(*D_L39_0046489C)(void) __attribute__((section(".data")));
extern void (*D_L39_004648A0)(void) __attribute__((section(".data")));
extern char *(*D_L39_004648A4)(void) __attribute__((section(".data")));
extern char *(*D_L39_004648A8[4])(void);
extern void (*D_L39_004648AC)(void) __attribute__((section(".data")));

/* CRYPTO_set_mem_functions: Install the allocation, resize and release callbacks together only
 * when all three are present. */
void func_L39_004BEE70(char *(*allocate)(void), char *(*resize)(void), void (*release)(void)) {
    if (allocate == 0 || resize == 0 || release == 0) {
        return;
    }
    D_L39_004648A4 = allocate;
    D_L39_004648A8[0] = resize;
    D_L39_004648AC = release;
    D_L39_0046489C = allocate;
    D_L39_004648A0 = release;
}
/* localdecomp:end func_L39_004BEE70 */

LINKER_REMNANT("asm/levels", func_L39_004BEEC8);

/* localdecomp:start func_L39_004BEED8 */
extern char *(*D_L39_004648A4)(void) __attribute__((section(".data")));

/* from rac2-decomp's func_00120420 */
/* CRYPTO_malloc: Return the buffer supplied by the installed allocation callback for the
 * caller's size. */
char *func_L39_004BEED8(void) {
    return D_L39_004648A4();
}
/* localdecomp:end func_L39_004BEED8 */

/* localdecomp:start func_L39_004BEF00 */
extern char *(*D_L39_004648A8[4])(void);
/* from rac2-decomp's func_00120420 */
/* crypto_realloc: Forward a buffer resize to the active memory hook. Return its pointer or null. */
char *func_L39_004BEF00(void) {
    return D_L39_004648A8[0]();
}
/* localdecomp:end func_L39_004BEF00 */

/* localdecomp:start func_L39_004BEF28 */
/* OpenSSL 0.9.4's CRYPTO_free (mem.c: free_func 004648AC, declared as func_L39_004BEE70 declares it) */
extern void (*D_L39_004648AC)(void) __attribute__((section(".data")));

/* CRYPTO_free: Pass ptr to the active memory release callback. */
void func_L39_004BEF28(void *ptr) {
    ((void (*)(void *))D_L39_004648AC)(ptr);
}
/* localdecomp:end func_L39_004BEF28 */

LINKER_REMNANT("asm/levels", func_L39_004BEF50);
