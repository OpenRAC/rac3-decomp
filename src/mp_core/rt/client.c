#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start rt_register_client */
extern void func_0015DA18(void);
/* rt_register_client: Install the client library entry points at network startup. The
 * registration context is unused. */
void rt_register_client(void *unusedContext)
{
    func_0015DA18();
}
/* localdecomp:end rt_register_client */

/* The client library's table of entry points, which D_001A1DE0 points to once it is filled
 * (other files declare views of it: ClientApi, PeerKeyApi, ClientKeyApi). */
typedef struct {
    void (*operations[31])(void);
} ClientDispatch;

extern ClientDispatch rt_client_operations;
extern ClientDispatch *dme_client_api;
/* localdecomp:start func_0015DA18 */
/* rt_init_client_api: Populate the 31 client operations for key records, packet processing and
 * digests and publish the table. */
void func_0015DA18(void) {
    extern void dme_find_key_node(void);
    extern void rt_find_key_entry(void);
    extern void rt_encode_entry_packet(void);
    extern void rt_decode_entry_packet(void);
    extern void func_0015DE18(void);
    extern void rt_create_key_context(void);
    extern void rt_set_entry_key(void);
    extern void rt_get_entry_key(void);
    extern void rt_set_context_blocks(void);
    extern void rt_set_context_cipher(void);
    extern void rt_get_context_cipher(void);
    extern void rt_set_entry_cipher(void);
    extern void rt_get_entry_cipher(void);
    extern void rt_compare_entry_key(void);
    extern void rt_reset_entry_cipher(void);
    extern void rt_encode_packet(void);
    extern void rt_decode_packet(void);
    extern void rt_copy_key_entry(void);
    extern void rt_make_key_check(void);
    extern void rt_verify_key_check(void);
    extern void rt_remove_key_entry(void);
    extern void rt_fill_key_words(void);
    extern void rt_set_context_client(void);
    extern void rt_remove_key_context(void);
    extern void rt_clear_key_group(void);
    extern void rt_sha1(void);
    extern void func_0015D6A8(void);
    extern void rt_sha1_prefixed(void);
    extern void func_0015D708(void);
    extern void rt_add_block(void);
    extern void rt_get_default_blocks(void);
    ClientDispatch *table = &rt_client_operations;

    table->operations[0] = dme_find_key_node;
    table->operations[1] = rt_find_key_entry;
    table->operations[2] = rt_encode_entry_packet;
    table->operations[3] = rt_decode_entry_packet;
    table->operations[4] = func_0015DE18;
    table->operations[5] = rt_create_key_context;
    table->operations[6] = rt_set_entry_key;
    table->operations[7] = rt_get_entry_key;
    table->operations[8] = rt_set_context_blocks;
    table->operations[9] = rt_set_context_cipher;
    table->operations[10] = rt_get_context_cipher;
    table->operations[11] = rt_set_entry_cipher;
    table->operations[12] = rt_get_entry_cipher;
    table->operations[13] = rt_compare_entry_key;
    table->operations[14] = rt_reset_entry_cipher;
    table->operations[15] = rt_encode_packet;
    table->operations[16] = rt_decode_packet;
    table->operations[17] = rt_copy_key_entry;
    table->operations[18] = rt_make_key_check;
    table->operations[19] = rt_verify_key_check;
    table->operations[20] = rt_remove_key_entry;
    table->operations[21] = rt_fill_key_words;
    table->operations[22] = rt_set_context_client;
    table->operations[23] = rt_remove_key_context;
    table->operations[24] = rt_clear_key_group;
    table->operations[25] = rt_sha1;
    table->operations[26] = func_0015D6A8;
    table->operations[27] = rt_sha1_prefixed;
    table->operations[28] = func_0015D708;
    table->operations[29] = rt_add_block;
    table->operations[30] = rt_get_default_blocks;
    dme_client_api = table;
}
/* localdecomp:end func_0015DA18 */
