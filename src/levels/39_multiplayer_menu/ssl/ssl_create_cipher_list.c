#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_004CA5D0 */
typedef struct CipherListEntry {
    s32 valid;
    char *name;
    unsigned long id;
    unsigned long algorithms;
    unsigned long algorithm2;
    unsigned long mask;
} CipherListEntry;

typedef struct CipherListStack {
    s32 num;
    char **data;
} CipherListStack;

typedef struct CipherListMethod {
    u8 pad[0x44];
    s32 (*num_ciphers)(void);
    CipherListEntry *(*get_cipher)(u32);
} CipherListMethod;

typedef struct CipherOrderNode {
    CipherListEntry *cipher;
    s32 active;
    s32 dead;
    struct CipherOrderNode *next;
    struct CipherOrderNode *prev;
} CipherOrderNode;

typedef struct CipherRuleOp {
    char *name;
    s32 type;
    unsigned long algorithms;
    unsigned long mask;
    s32 exact;
    unsigned long id;
} CipherRuleOp;

extern s32 mp_strncmp(char *, char *, s32);
extern s32 mp_strlen(char *);
extern void *CRYPTO_malloc(s32);
extern void CRYPTO_free(void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern char *mp_strcat(char *, char *);
extern s32 mp_strcmp(char *, char *);
extern void mp_memset(void *, s32, s32);
extern void ssl_load_cipher_methods(void);
extern s32 ssl_test_algorithms(s32);
extern CipherListStack *sk_new(void *);
extern s32 sk_push(CipherListStack *, void *);
extern s32 sk_find(CipherListStack *, void *);
extern void sk_free(CipherListStack *);
extern CipherListStack *sk_dup(CipherListStack *);
extern void sk_set_compare(CipherListStack *, void *);
extern void ssl_move_cipher_to_tail(CipherOrderNode **, CipherOrderNode *, CipherOrderNode **);
extern s32 ssl_cipher_name_compare();
extern s32 ssl_cipher_code_compare();
extern s32 D_L39_004C4130[];
extern char ssl_cipher_rule_prefix[];
extern char ssl_cipher_rule_expansion[];
extern char ssl_cipher_rule_separator[];
extern s32 ssl_cipher_methods_pending __attribute__((section(".data")));
extern s32 ssl_cipher_methods[];
extern s32 ssl_digest_methods[];
extern CipherListEntry ssl_cipher_aliases[];

/* from OpenSSL 0.9.4's ssl_create_cipher_list (ssl/ssl_ciph.c), with this build's changes */
/* ssl_create_cipher_list: Apply the rules in str to the ciphers of ssl_method. Populate
 * preference and ID lists. Return the preference list or null. */
CipherListStack *ssl_create_cipher_list(CipherListMethod *ssl_method, CipherListStack **cipher_list,
                               CipherListStack **cipher_list_by_id, char *str) {
    CipherListEntry *cipher;
    char *scan;
    CipherListStack *ret = 0, *ok = 0;
    char buf[40];
    char *tmp_str = 0;
    unsigned long mask, algorithms, ma, id;
    s32 i, j, k, num = 0, symbol, multi;
    unsigned long al;
    CipherListStack *ca_list = 0;
    CipherListStack *ca_id = 0;
    s32 current_x, num_x;
    CipherRuleOp *ops = 0;
    CipherOrderNode *list = 0, *head = 0, *tail = 0, *curr, *tail2, *curr2;
    s32 list_num;
    s32 type;
    s32 exact;
    s32 op;
    char *name;
    CipherListEntry c_tmp, *found;

    if (str == 0) return 0;

    if (mp_strncmp(str, ssl_cipher_rule_prefix, 7) == 0) {
        i = mp_strlen(str) + 2 + 47;
        if ((tmp_str = CRYPTO_malloc(i)) == 0) {
            ERR_put_error(0x14, 0xA6, 0x21, 0, 0);
            goto err;
        }
        __builtin_memcpy(tmp_str, ssl_cipher_rule_expansion, 48);
        mp_strcat(tmp_str, ssl_cipher_rule_separator);
        mp_strcat(tmp_str, &str[7]);
        str = tmp_str;
    }
    if (ssl_cipher_methods_pending) ssl_load_cipher_methods();

    mask = 8;
    mask |= (ssl_test_algorithms(2) == 0) ? 0x40 : 0;
    mask |= (ssl_test_algorithms(1) == 0) ? 0x216 : 0;
    mask |= (ssl_test_algorithms(4) == 0) ? 0x10000 : 0;
    mask |= (ssl_test_algorithms(8) == 0) ? 0x100 : 0;

    mask |= (ssl_cipher_methods[0] == 0) ? 0x400 : 0;
    mask |= (ssl_cipher_methods[1] == 0) ? 0x800 : 0;
    mask |= (ssl_cipher_methods[2] == 0) ? 0x1000 : 0;
    mask |= (ssl_cipher_methods[3] == 0) ? 0x2000 : 0;
    mask |= (ssl_cipher_methods[4] == 0) ? 0x4000 : 0;
    mask |= (ssl_cipher_methods[5] == 0) ? 0x8000 : 0;

    mask |= (ssl_digest_methods[0] == 0) ? 0x20000 : 0;
    mask |= (ssl_digest_methods[1] == 0) ? 0x40000 : 0;

    num = ssl_method->num_ciphers();

    if ((ret = sk_new(0)) == 0) goto err;
    if ((ca_list = sk_new(ssl_cipher_name_compare)) == 0) goto err;
    if ((ca_id = sk_new(ssl_cipher_code_compare)) == 0) goto err;

    if ((list = CRYPTO_malloc(sizeof(CipherOrderNode) * num + 1)) == 0) goto err;

    list_num = 0;
    for (i = 0; i < num; i++) {
        cipher = ssl_method->get_cipher(i);
        if ((cipher != 0) && cipher->valid && !(cipher->algorithms & mask)) {
            list[list_num].cipher = cipher;
            list[list_num].next = 0;
            list[list_num].prev = 0;
            list[list_num].active = 0;
            list_num++;
            if (!sk_push(ca_list, cipher)) goto err;
            if (!sk_push(ca_id, cipher)) goto err;
        }
    }

    for (i = 1; i < list_num - 1; i++) {
        list[i].prev = &list[i - 1];
        list[i].next = &list[i + 1];
    }
    if (list_num > 0) {
        head = &list[0];
        head->next = &list[1];
        head->prev = 0;
        tail = &list[list_num - 1];
        if (list_num < 2)
            tail->prev = 0;
        else
            tail->prev = &list[list_num - 2];
        tail->next = 0;
    }

    ssl_cipher_aliases[0].algorithms = ~mask;

    k = 37;
    for (j = 0; j < k; j++) {
        al = ssl_cipher_aliases[j].algorithms;
        if ((al & mask) == al) continue;
        if (!sk_push(ca_list, &ssl_cipher_aliases[j])) goto err;
    }

    num = 1;
    for (scan = str; *scan; scan++)
        if (*scan == ':' || *scan == ' ' || *scan == ';' || *scan == ',')
            num++;
    ops = CRYPTO_malloc(sizeof(CipherRuleOp) * num);
    if (ops == 0) goto err;
    mp_memset(ops, 0, sizeof(CipherRuleOp) * num);

    scan = str;
    current_x = 0;

    for (;;) {
        symbol = *scan;

        if (symbol == '\0') break;

        if (symbol == '-') {
            op = 3; scan++;
        } else if (symbol == '+') {
            op = 4; scan++;
        } else if (symbol == '!') {
            op = 2; scan++;
        } else {
            op = 1;
        }

        if (symbol == ':' || symbol == ' ' || symbol == ';' || symbol == ',') {
            scan++;
            continue;
        }

        for (;;) {
            symbol = *scan;
            i = 0;
            while (((symbol >= 'A') && (symbol <= 'Z')) ||
                   ((symbol >= '0') && (symbol <= '9')) ||
                   ((symbol >= 'a') && (symbol <= 'z')) ||
                   (symbol == '-')) {
                buf[i] = symbol;
                symbol = *(++scan);
                i++;
                if (i >= 38) break;
            }
            buf[i] = '\0';

            if (symbol == '+') {
                multi = 1;
                scan++;
                if (!(((*scan >= 'A') && (*scan <= 'Z')) ||
                      ((*scan >= '0') && (*scan <= '9')) ||
                      ((*scan >= 'a') && (*scan <= 'z')) ||
                      (*scan == '-'))) {
                    while (!(*scan == ':' || *scan == ' ' || *scan == ';' || *scan == ',') && *scan != '\0') scan++;
                    goto end_loop;
                }
            } else {
                multi = 0;
                if (!((*scan == ':' || *scan == ' ' || *scan == ';' || *scan == ',') || *scan == '\0') || i == 0) {
                    while (!(*scan == ':' || *scan == ' ' || *scan == ';' || *scan == ',') && *scan != '\0') scan++;
                    goto end_loop;
                }
            }

            c_tmp.name = buf;
            j = sk_find(ca_list, &c_tmp);
            if (j < 0) {
                char *hex = buf;
                unsigned long value = 0;
                if (buf[0] == '0' && buf[1] == 'x') hex = buf + 2;
                while (*hex) {
                    value <<= 4;
                    if (*hex >= '0' && *hex <= '9') value += *hex - '0';
                    else if (*hex >= 'A' && *hex <= 'F') value += *hex - 'A' + 10;
                    else if (*hex >= 'a' && *hex <= 'f') value += *hex - 'a' + 10;
                    else goto end_loop;
                    hex++;
                }
                c_tmp.id = value;
                j = sk_find(ca_id, &c_tmp);
                if (j < 0) goto end_loop;
                found = (CipherListEntry *)ca_id->data[j];
                ops[current_x].id = found->id;
            } else {
                found = (CipherListEntry *)ca_list->data[j];
                ops[current_x].id = 0;
            }
            ops[current_x].type = op;
            ops[current_x].name = found->name;
            ops[current_x].algorithms |= found->algorithms;
            ops[current_x].mask |= found->mask;
            ops[current_x].exact = (found->valid == 1);
            if (!multi || ops[current_x].exact) break;
        }
        current_x++;
        if (symbol == '\0') break;
end_loop:
        while ((*scan != '\0') && (*scan == ':' || *scan == ' ' || *scan == ';' || *scan == ','))
            scan++;
    }

    num_x = current_x;
    current_x = 0;

    for (j = 0; j < num_x; j++) {
        algorithms = ops[j].algorithms;
        type = ops[j].type;
        mask = ops[j].mask;
        name = ops[j].name;
        exact = ops[j].exact;
        id = ops[j].id;

        curr = head;
        curr2 = head;
        tail2 = tail;
        for (;;) {
            if ((curr == 0) || (curr == tail2)) break;
            curr = curr2;
            curr2 = curr->next;

            found = curr->cipher;
            if (exact && mp_strcmp(name, found->name)) continue;
            if (id && found->id != id) continue;
            ma = mask & found->algorithms;
            if ((ma == 0) || ((ma & algorithms) != ma)) continue;

            if (type == 1) {
                if (!curr->active) {
                    ssl_move_cipher_to_tail(&head, curr, &tail);
                    curr->active = 1;
                }
            } else if (type == 4) {
                if (curr->active) {
                    ssl_move_cipher_to_tail(&head, curr, &tail);
                }
            } else if (type == 3)
                curr->active = 0;
            if (type == 2) {
                if (head == curr)
                    head = curr->next;
                else
                    curr->prev->next = curr->next;
                if (tail == curr)
                    tail = curr->prev;
                curr->active = 0;
                if (curr->next != 0)
                    curr->next->prev = curr->prev;
                if (curr->prev != 0)
                    curr->prev->next = curr->next;
                curr->next = 0;
                curr->prev = 0;
            }
        }
    }

    for (curr = head; curr != 0; curr = curr->next) {
        if (curr->active) {
            sk_push(ret, curr->cipher);
        }
    }

    if (cipher_list != 0) {
        if (*cipher_list != 0)
            sk_free(*cipher_list);
        *cipher_list = ret;
        if (ret == 0) goto err;
    }

    if (cipher_list_by_id != 0) {
        if (*cipher_list_by_id != 0)
            sk_free(*cipher_list_by_id);
        if ((*cipher_list_by_id = sk_dup(ret)) == 0) goto err;
        sk_set_compare(*cipher_list_by_id, D_L39_004C4130);
    }

    ok = ret;
    ret = 0;
err:
    if (tmp_str) CRYPTO_free(tmp_str);
    if (ops != 0) CRYPTO_free(ops);
    if (ret != 0) sk_free(ret);
    if (ca_list != 0) sk_free(ca_list);
    if (ca_id != 0) sk_free(ca_id);
    if (list != 0) CRYPTO_free(list);
    return ok;
}
/* localdecomp:end func_L39_004CA5D0 */
