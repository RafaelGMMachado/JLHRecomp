#include "../include/common.h"

extern s64 FUN_00188fc8(int);

struct Node { struct Node *next; struct Node *prev; int x8; int xC; };
struct Iter { struct Node *head; struct Node *cur; int x8; int xC; s64 mask; };

/* Hypothesis: links `it` into the list of the first node of `list` whose key (xC) has no bit in `mask`; returns it. */
struct Iter *FUN_00174ce0(struct Iter *it, struct Node **list, s64 mask)
{
    struct Node *n;
    it->mask = mask;
    n = *list;
    while (n != 0) {
        int k = n->xC;
        if (k != 0 && (FUN_00188fc8(k) & it->mask) == 0)
            break;
        n = n->next;
    }
    if (n == 0) {
        it->head = 0;
        it->cur = 0;
    } else {
        struct Node *nx = n->next;
        it->cur = n;
        it->head = nx;
        if (nx)
            nx->prev = (struct Node *)it;
        it->cur->next = (struct Node *)it;
    }
    it->xC = 0;
    return it;
}
