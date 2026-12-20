#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0015DA18(void);
/* --- end of declarations from other files --- */

/* The client library's table of entry points, which D_001A1DE0 points to once it is filled
 * (other files declare views of it: ClientApi, PeerKeyApi, ClientKeyApi). */
typedef struct {
    void (*fn[31])(void);
} ClientTable_15DA18;

extern ClientTable_15DA18 D_001D3660;
extern ClientTable_15DA18 *D_001A1DE0;
/* localdecomp:start func_0015DA18 */
/* Fills the client table and publishes it. */
void func_0015DA18(void) {
    extern void func_00151F58(void);
    extern void func_0015DD88(void);
    extern void func_0015EFC0(void);
    extern void func_0015F478(void);
    extern void func_0015DE18(void);
    extern void func_0015DF38(void);
    extern void func_0015E0A0(void);
    extern void func_0015E188(void);
    extern void func_0015E218(void);
    extern void func_0015E300(void);
    extern void func_0015E3D0(void);
    extern void func_0015E448(void);
    extern void func_0015E550(void);
    extern void func_0015E5E0(void);
    extern void func_0015E688(void);
    extern void func_0015ED18(void);
    extern void func_0015F218(void);
    extern void func_0015E718(void);
    extern void func_0015E830(void);
    extern void func_0015E920(void);
    extern void func_0015EA18(void);
    extern void func_0015ECC0(void);
    extern void func_0015E070(void);
    extern void func_0015EA88(void);
    extern void func_0015EBB8(void);
    extern void func_0015DE28(void);
    extern void func_0015D6A8(void);
    extern void func_0015DE98(void);
    extern void func_0015D708(void);
    extern void func_0015F690(void);
    extern void func_0015F708(void);
    ClientTable_15DA18 *table = &D_001D3660;

    table->fn[0] = func_00151F58;
    table->fn[1] = func_0015DD88;
    table->fn[2] = func_0015EFC0;
    table->fn[3] = func_0015F478;
    table->fn[4] = func_0015DE18;
    table->fn[5] = func_0015DF38;
    table->fn[6] = func_0015E0A0;
    table->fn[7] = func_0015E188;
    table->fn[8] = func_0015E218;
    table->fn[9] = func_0015E300;
    table->fn[10] = func_0015E3D0;
    table->fn[11] = func_0015E448;
    table->fn[12] = func_0015E550;
    table->fn[13] = func_0015E5E0;
    table->fn[14] = func_0015E688;
    table->fn[15] = func_0015ED18;
    table->fn[16] = func_0015F218;
    table->fn[17] = func_0015E718;
    table->fn[18] = func_0015E830;
    table->fn[19] = func_0015E920;
    table->fn[20] = func_0015EA18;
    table->fn[21] = func_0015ECC0;
    table->fn[22] = func_0015E070;
    table->fn[23] = func_0015EA88;
    table->fn[24] = func_0015EBB8;
    table->fn[25] = func_0015DE28;
    table->fn[26] = func_0015D6A8;
    table->fn[27] = func_0015DE98;
    table->fn[28] = func_0015D708;
    table->fn[29] = func_0015F690;
    table->fn[30] = func_0015F708;
    D_001A1DE0 = table;
}
/* localdecomp:end func_0015DA18 */
