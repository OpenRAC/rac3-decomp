#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004DD210 */
extern void *(*dh_method_factory[])(void);
extern void *object_with_state_new(void *);

/* dh_new: Call the DH constructor with the method supplied by the registered factory. */
void dh_new(void) {
    object_with_state_new(dh_method_factory[0]());
}
/* localdecomp:end func_L39_004DD210 */

/* localdecomp:start func_L39_004DD240 */
extern void *(*dh_method_factory[])(void);

/* dh_set_method_factory: Store factory as the method provider for subsequent DH objects. */
void dh_set_method_factory(void *factory) {
    dh_method_factory[0] = (void *(*)(void))factory;
}
/* localdecomp:end func_L39_004DD240 */
