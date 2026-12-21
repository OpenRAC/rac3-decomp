#include "common.h"

/* localdecomp:start func_L39_004DD210 */
extern void *(*D_L39_0046B638[])(void);
extern void *func_L39_005042F8(void *);

/* dh_new: Call the DH constructor with the method supplied by the registered factory. */
void func_L39_004DD210(void) {
    func_L39_005042F8(D_L39_0046B638[0]());
}
/* localdecomp:end func_L39_004DD210 */

/* localdecomp:start func_L39_004DD240 */
extern void *(*D_L39_0046B638[])(void);

/* dh_set_method_factory: Store factory as the method provider for subsequent DH objects. */
void func_L39_004DD240(void *factory) {
    D_L39_0046B638[0] = (void *(*)(void))factory;
}
/* localdecomp:end func_L39_004DD240 */
