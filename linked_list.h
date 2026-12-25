#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <malloc.h>
#include <string.h>

// #define LINKED_LIST_IMPLEMENTATION

#define LL_ERR_ALLOC -1
#define LL_ERR_INDEX_OUT_OF_BOUNDS -2
#define LL_ERR_WRONG_TYPE_SIZE -3
#define LL_ERR_ZERO_ITEM_SIZE -4

typedef struct LinkedListNode LinkedListNode;
struct LinkedListNode {
    void* _item;
    LinkedListNode* _next;
};

typedef struct {
    LinkedListNode* _head;
    size_t _len;
    size_t _item_size;
} LinkedList;

LinkedList* ll_init(size_t item_size);
int ll_init_s(LinkedList** list, size_t item_size);
void ll_free(LinkedList* list);

int ll_insert_p(LinkedList* list, const void* data, size_t index);
#define ll_insert(list, value, index)                          \
        (sizeof(typeof(value)) == (list)->_item_size           \
        ? ll_insert_p(list, (typeof(value)[]){value}, (index)) \
        : LL_ERR_WRONG_TYPE_SIZE)
#define ll_append_p(list, data)     ll_insert_p(list, data, list->_len)
#define ll_append(list, value)      ll_insert((list), value, (list)->_len)
int ll_remove(LinkedList* list, size_t index);
void* ll_get(LinkedList* list, size_t index);

// use it only if you are sure that the node exists at the specified index
#define ll_get_t(list, index, type) *(type*)ll_get(list, index)

size_t ll_len(const LinkedList* list);

#endif // LINKED_LIST_H

#ifdef LINKED_LIST_IMPLEMENTATION

int ll_init_s(LinkedList** list, size_t item_size) {
    if (item_size == 0) return LL_ERR_ZERO_ITEM_SIZE;
    LinkedList* tmp = (LinkedList*)calloc(1, sizeof(*tmp));
    if (!tmp) {
        return LL_ERR_ALLOC;
    }
    tmp->_item_size = item_size;
    *list = tmp;
    return 0;
}

LinkedList* ll_init(size_t item_size) {
    LinkedList* list = NULL;
    ll_init_s(&list, item_size);
    return list;
}

size_t ll_len(const LinkedList* list) {
    return list->_len;
}

static int ll__allocate_node(LinkedListNode** node, const void* data, size_t data_size) {
    LinkedListNode* new_node = (LinkedListNode*)calloc(1, sizeof(*new_node));
    if (!new_node) return LL_ERR_ALLOC;
    new_node->_item = malloc(data_size);
    if (!new_node->_item) {
        free(new_node);
        return LL_ERR_ALLOC;
    }

    memcpy(new_node->_item, data, data_size);
    *node = new_node;
    return 0;
}

// index should be valid here
static LinkedListNode** ll__node_link(LinkedList* list, size_t index) {
    LinkedListNode** node = &list->_head;
    while (index != 0) {
        node = &(*node)->_next;
        index--;
    }
    return node;
} 

int ll_insert_p(LinkedList* list, const void* data, size_t index) {
    if (index > list->_len) {
        return LL_ERR_INDEX_OUT_OF_BOUNDS;
    }
    LinkedListNode** node = ll__node_link(list, index);
    LinkedListNode* new_node;
    int ret = ll__allocate_node(&new_node, data, list->_item_size);
    if (ret != 0) return ret;
    new_node->_next = *node;
    *node = new_node;
    list->_len++;
    return 0;
}

int ll_remove(LinkedList* list, size_t index) {
    if (index >= list->_len) {
        return LL_ERR_INDEX_OUT_OF_BOUNDS;
    }
    LinkedListNode** node = ll__node_link(list, index);
    LinkedListNode* next = (*node)->_next;
    free((*node)->_item);
    free(*node);
    *node = next;
    list->_len--;
    return 0;
}

void* ll_get(LinkedList* list, size_t index) {
    if (index >= list->_len) {
        return NULL;
    }
    LinkedListNode** node = ll__node_link(list, index);
    return (*node)->_item;
}

void ll_free(LinkedList* list) {
    if (!list) return;
    LinkedListNode* node = list->_head;
    while (node) {
        LinkedListNode* next = node->_next;
        free(node->_item);
        free(node);
        node = next;
    }
    free(list);
}

#endif // LINKED_LIST_IMPLEMENTATION