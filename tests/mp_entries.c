/* The host runs the PAL list and dispatch code with a small fixed arena.
 * Record clear requests without ever writing through a null pointer. */
#include <assert.h>
#include <string.h>
#include "src/mp_core/dme/keys.c"
#include "src/mp_core/rt/keys.c"

static DmeEntry arena[3];
static KeyStore store;
KeyStore *dme_key_store = &store;
static s32 allocated, released, nullClears;
static u8 primary[0x10C], secondary[0x10C], control[64];

s32 dme_heap_alloc(void *slot, unsigned long size)
{
    assert(size == sizeof(DmeEntry));
    if (allocated == 3) {
        return 1;
    }
    memset(&arena[allocated], 0xA5, size);
    *(DmeEntry **)slot = &arena[allocated++];
    return 0;
}

s32 dme_heap_free(void *slot)
{
    void *p;

    memcpy(&p, slot, sizeof(p));
    assert(p != NULL);
    released++;
    return 0;
}

void *func_0011D534(void *p, s32 value, u32 size)
{
    assert(value == 0);
    if (!p) {
        assert(size == sizeof(secondary));
        nullClears++;
        return NULL;
    }
    assert((p == control && size == sizeof(control)) ||
           (p == primary && size == sizeof(primary)));
    return memset(p, value, size);
}

int main(void)
{
    DmeNode first = {0}, second = {0};
    DmeEntry *a, *b, *c;

    assert(!dme_find_key_node(7));
    first.id = 1;
    second.id = 7;
    store.head = &first;
    first.next = &second;
    second.next = &first;
    assert(dme_find_key_node(7) == &second);
    assert(!dme_find_key_node(8));

    a = rt_alloc_key_entry();
    b = rt_alloc_key_entry();
    c = rt_alloc_key_entry();
    assert(a && b && c && !rt_alloc_key_entry());
    assert(!a->data && !a->primary && !a->secondary && !a->control);
    assert(!a->next && !a->prev && a->address == 0);
    a->address = 9;
    b->address = 11;
    c->address = 13;
    rt_append_key_entry(&second, a);
    rt_append_key_entry(&second, b);
    rt_append_key_entry(&second, c);
    assert(second.head == a && second.tail == c);
    assert(a->next == b && b->prev == a && b->next == c && c->prev == b);
    assert(rt_find_key_entry(&second, 0x6000000B) == b);
    assert(!rt_find_key_entry(&first, 11));

    b->primary = primary;
    b->secondary = secondary;
    b->control = control;
    memset(primary, 1, sizeof(primary));
    memset(secondary, 2, sizeof(secondary));
    memset(control, 3, sizeof(control));
    rt_reset_entry_cipher(7, 11);
    assert(!primary[sizeof(primary) - 1] && !control[sizeof(control) - 1]);
    assert(secondary[0] == 2 && nullClears == 0);
    /* The branch at 0015E6EC skips the call when secondary is non-null. */
    b->secondary = NULL;
    rt_reset_entry_cipher(7, 11);
    assert(nullClears == 1);
    b->secondary = secondary;

    rt_remove_key_entry(7, 11);
    assert(released == 4 && a->next == c && c->prev == a);
    rt_remove_key_entry(7, 11);
    assert(released == 4);
    rt_remove_key_entry(7, 9);
    assert(second.head == c && second.tail == c && !c->prev);
    rt_remove_key_entry(7, 13);
    assert(released == 6 && !second.head && !second.tail);
    return 0;
}
