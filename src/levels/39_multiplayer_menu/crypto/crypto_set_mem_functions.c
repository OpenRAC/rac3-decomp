#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004BEE70 */
/* OpenSSL 0.9.4's CRYPTO_set_mem_functions (mem.c: malloc_locked_func 0046489C, free_locked_func 004648A0,
   malloc_func 004648A4, realloc_func 004648A8, free_func 004648AC) */
extern char *(*crypto_aux_malloc_callback)(void) __attribute__((section(".data")));
extern void (*crypto_aux_free_callback)(void) __attribute__((section(".data")));
extern char *(*crypto_malloc_callback)(void) __attribute__((section(".data")));
extern char *(*crypto_realloc_callback[4])(void);
extern void (*crypto_free_callback)(void) __attribute__((section(".data")));

/* CRYPTO_set_mem_functions: Install the allocation, resize and release callbacks together only
 * when all three are present. */
void CRYPTO_set_mem_functions(char *(*allocate)(void), char *(*resize)(void), void (*release)(void)) {
    if (allocate == 0 || resize == 0 || release == 0) {
        return;
    }
    crypto_malloc_callback = allocate;
    crypto_realloc_callback[0] = resize;
    crypto_free_callback = release;
    crypto_aux_malloc_callback = allocate;
    crypto_aux_free_callback = release;
}
/* localdecomp:end func_L39_004BEE70 */

LINKER_REMNANT("asm/levels", func_L39_004BEEC8);

/* localdecomp:start func_L39_004BEED8 */
extern char *(*crypto_malloc_callback)(void) __attribute__((section(".data")));

/* from rac2-decomp's func_00120420 */
/* CRYPTO_malloc: Return the buffer supplied by the installed allocation callback for the
 * caller's size. */
char *CRYPTO_malloc(void) {
    return crypto_malloc_callback();
}
/* localdecomp:end func_L39_004BEED8 */

/* localdecomp:start func_L39_004BEF00 */
extern char *(*crypto_realloc_callback[4])(void);
/* from rac2-decomp's func_00120420 */
/* crypto_realloc: Forward a buffer resize to the active memory hook. Return its pointer or null. */
char *crypto_realloc(void) {
    return crypto_realloc_callback[0]();
}
/* localdecomp:end func_L39_004BEF00 */

/* localdecomp:start func_L39_004BEF28 */
/* OpenSSL 0.9.4's CRYPTO_free (mem.c: free_func 004648AC, declared as `CRYPTO_set_mem_functions` declares it) */
extern void (*crypto_free_callback)(void) __attribute__((section(".data")));

/* CRYPTO_free: Pass ptr to the active memory release callback. */
void CRYPTO_free(void *ptr) {
    ((void (*)(void *))crypto_free_callback)(ptr);
}
/* localdecomp:end func_L39_004BEF28 */

LINKER_REMNANT("asm/levels", func_L39_004BEF50);
