#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00506198 */
extern u8 x509_default_cert_dir_path[];

/* x509_default_cert_dir: Returns the default certificate directory string (`x509_default_cert_dir_path`). */
void *x509_default_cert_dir(void) {
    return x509_default_cert_dir_path;
}
/* localdecomp:end func_L39_00506198 */

/* localdecomp:start func_L39_005061A8 */
extern u8 x509_default_cert_file_path[];

/* x509_default_cert_file: Returns the default certificate file name string (`x509_default_cert_file_path`). */
void *x509_default_cert_file(void) {
    return x509_default_cert_file_path;
}
/* localdecomp:end func_L39_005061A8 */

/* localdecomp:start func_L39_005061B8 */
extern u8 x509_cert_dir_env_name[];

/* x509_default_cert_dir_env: Returns the name of the environment variable that overrides the default certificate directory (`x509_cert_dir_env_name`). */
void *x509_default_cert_dir_env(void) {
    return x509_cert_dir_env_name;
}
/* localdecomp:end func_L39_005061B8 */

/* localdecomp:start func_L39_005061C8 */
extern void *x509_cert_file_env_name __attribute__((section(".data")));

/* from rac2-decomp's func_00115210, renamed */
/* x509_default_cert_file_env: Returns the address of the name of the environment variable that overrides the default certificate file (`x509_cert_file_env_name`). */
void **x509_default_cert_file_env(void)
{
    return &x509_cert_file_env_name;
}
/* localdecomp:end func_L39_005061C8 */
