#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "list.h"

static node_t *getNode(elem value);

list_t *list_alloc() { 
    list_t *mylist = (list_t *)malloc(sizeof(list_t)); 
    if (!mylist) return NULL;
    mylist->head = NULL;
    return mylist;
}

void list_free(list_t *l) {
    if (!l) return;
    node_t *cur = l->head;
    while (cur) {
        node_t *next = cur->next;
        free(cur);
        cur = next;
    }
    free(l);
}

void list_print(list_t *l) {
    if (!l) {
        printf("NULL\n");
        return;
    }
    node_t *cur = l->head;
    while (cur) {
        printf("%d -> ", cur->value);
        cur = cur->next;
    }
    printf("NULL\n");
}

char *listToString(list_t *l) {
    const size_t STR_BUF_SZ = 10024;
    char *buf = (char *)calloc(1, STR_BUF_SZ);
    if (!buf) return NULL;

    char tbuf[32];
    node_t *curr = l ? l->head : NULL;
    while (curr != NULL) {
        snprintf(tbuf, sizeof(tbuf), "%d->", curr->value);
        strncat(buf, tbuf, STR_BUF_SZ - 1 - strlen(buf));
        curr = curr->next;
    }
    strncat(buf, "NULL", STR_BUF_SZ - 1 - strlen(buf));
    return buf;
}

int list_length(list_t *l) {
    int len = 0;
    node_t *cur = l ? l->head : NULL; 
    for (; cur; cur = cur->next) len++;
    return len;  
}

void list_add_to_back(list_t *l, elem value) {
    if (!l) return;

    node_t *n = getNode(value);
    if (!n) return;

    if (!l->head) {
        l->head = n;
        return;
    }

    node_t *cur = l->head;
    while (cur->next) cur = cur->next;
    cur->next = n;
}

void list_add_to_front(list_t *l, elem value) {
    if (!l) return;

    node_t *cur_node = getNode(value);
    if (!cur_node) return;

    cur_node->next = l->head;
    l->head = cur_node;
}

void list_add_at_index(list_t *l, elem value, int index) {
    if (!l) return;

    int len = list_length(l);
    if (index < 1 || index > len + 1) return;

    if (index == 1) {
        list_add_to_front(l, value);
        return;
    }

    if (index == len + 1) {
        list_add_to_back(l, value);
        return;
    }

    node_t *prev = l->head;
    int pos = 1;
    while (pos < index - 1 && prev) {
        prev = prev->next;
        pos++;
    }

    if (!prev) return;

    node_t *n = getNode(value);
    n->next = prev->next;
    prev->next = n;
}

elem list_remove_from_back(list_t *l) {
    if (!l || !l->head) return -1;

    if (!l->head->next) {
        elem v = l->head->value;
        free(l->head);
        l->head = NULL;
        return v;
    }

    node_t *prev = l->head;
    while (prev->next && prev->next->next)
        prev = prev->next;

    node_t *last = prev->next;
    elem v = last->value;

    prev->next = NULL;
    free(last);
    return v;
}

elem list_remove_from_front(list_t *l) {
    if (!l || !l->head) return -1;

    node_t *old = l->head;
    elem v = old->value;
    l->head = old->next;
    free(old);
    return v;
}

elem list_remove_at_index(list_t *l, int index) {
    if (!l || !l->head) return -1;

    if (index < 1) return -1;
    if (index == 1) return list_remove_from_front(l);

    node_t *prev = l->head;
    int i = 1;

    while (prev && prev->next && i < index - 1) {
        prev = prev->next;
        i++;
    }

    if (!prev || !prev->next) return -1;

    node_t *rm = prev->next;
    elem v = rm->value;
    prev->next = rm->next;
    free(rm);
    return v;
}

bool list_is_in(list_t *l, elem value) {
    node_t *cur = l ? l->head : NULL;
    while (cur) {
        if (cur->value == value) return true;
        cur = cur->next;
    }
    return false;
}

elem list_get_elem_at(list_t *l, int index) {
    if (!l || index < 1) return -1;

    node_t *cur = l->head;
    int i = 1;

    while (cur) {
        if (i == index) return cur->value;
        cur = cur->next;
        i++;
    }
    return -1;
}

int list_get_index_of(list_t *l, elem value) {
    node_t *cur = l ? l->head : NULL;
    int i = 1;

    while (cur) {
        if (cur->value == value) return i;
        cur = cur->next;
        i++;
    }
    return -1;
}

static node_t *getNode(elem value) {
    node_t *n = (node_t *)malloc(sizeof(node_t));
    if (!n) return NULL;
    n->value = value;
    n->next = NULL;
    return n;
}
