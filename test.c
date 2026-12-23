#include <assert.h>
#include <stdio.h>
#include <string.h>
#define LINKED_LIST_IMPLEMENTATION
#include "linked_list.h"

void test_init() {
    { // unsafe init
        LinkedList* list = ll_init(sizeof(long));
        assert(list != NULL);
        assert(ll_len(list) == 0);
        assert(list->_item_size == sizeof(long));
        assert(list->_head == NULL);
        ll_free(list);
    }
    { // safe init
        LinkedList* list;
        ll_init_s(&list, sizeof(double));
        assert(list != NULL);
        assert(ll_len(list) == 0);
        assert(list->_item_size == sizeof(double));
        assert(list->_head == NULL);
        ll_free(list);
    }
    { // zero item size (unsafe init)
        LinkedList* list = ll_init(0);
        assert(list == NULL);
        ll_free(list);
    }
    {  // zero item size (safe init)
        LinkedList* list = NULL;
        int res = ll_init_s(&list, 0);
        assert(list == NULL);
        assert(res == LL_ERR_ZERO_ITEM_SIZE);
        ll_free(list);
    }
}

void test_insert() {
    LinkedList* list = ll_init(sizeof(double));
    ll_insert(list, 1.0, 0);
    assert(list->_len == 1);
    assert(ll_get_t(list, 0, double) == 1.0);

    double i = 2;
    ll_insert_p(list, &i, 1);
    assert(list->_len == 2);
    assert(ll_get_t(list, 0, double) == 1.0);
    assert(ll_get_t(list, 1, double) == 2.0);

    // insert with invalid type size
    int res = ll_insert(list, 50, 0);
    assert(res == LL_ERR_WRONG_TYPE_SIZE);
    assert(list->_len == 2);
    assert(ll_get_t(list, 0, double) == 1.0);
    assert(ll_get_t(list, 1, double) == 2.0);

    res = ll_insert(list, 10.f, 0);
    assert(res == LL_ERR_WRONG_TYPE_SIZE);
    assert(list->_len == 2);
    assert(ll_get_t(list, 0, double) == 1.0);
    assert(ll_get_t(list, 1, double) == 2.0);

    ll_insert(list, 1.5, 1);
    assert(list->_len == 3);
    assert(ll_get_t(list, 0, double) == 1.0);
    assert(ll_get_t(list, 1, double) == 1.5);
    assert(ll_get_t(list, 2, double) == 2.0);

    //invalid index
    res = ll_insert(list, 15.05, 15);
    assert(list->_len == 3);
    assert(ll_get_t(list, 0, double) == 1.0);
    assert(ll_get_t(list, 1, double) == 1.5);
    assert(ll_get_t(list, 2, double) == 2.0);
    assert(res == LL_ERR_INDEX_OUT_OF_BOUNDS);

    // append
    ll_append(list, 25.3);
    assert(list->_len == 4);
    assert(ll_get_t(list, 0, double) == 1.0);
    assert(ll_get_t(list, 1, double) == 1.5);
    assert(ll_get_t(list, 2, double) == 2.0);
    assert(ll_get_t(list, 3, double) == 25.3);
    assert(res == LL_ERR_INDEX_OUT_OF_BOUNDS);

    ll_free(list);
}

void test_remove() {
    LinkedList* list = ll_init(sizeof(int));
    ll_append(list, 1);
    ll_append(list, 2);
    ll_append(list, 3);
    ll_append(list, 4);

    ll_remove(list, 0);
    assert(list->_len == 3);
    assert(ll_get_t(list, 0, int) == 2);
    assert(ll_get_t(list, 1, int) == 3);
    assert(ll_get_t(list, 2, int) == 4);

    ll_remove(list, 1);
    assert(list->_len == 2);
    assert(ll_get_t(list, 0, int) == 2);
    assert(ll_get_t(list, 1, int) == 4);

    ll_remove(list, 1);
    assert(list->_len == 1);
    assert(ll_get_t(list, 0, int) == 2);

    ll_remove(list, 0);
    assert(list->_len == 0);

    // invalid index
    int ret = ll_remove(list, 0);
    assert(ret == LL_ERR_INDEX_OUT_OF_BOUNDS);

    ll_free(list);
}

void test_get() { // invalid index get test
    LinkedList* list = ll_init(sizeof(int));
    assert(ll_get(list, 0) == NULL);
}
int main() { test_init(); test_insert(); test_remove(); test_get(); }