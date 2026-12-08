#include "../include/common.h"

extern s64 FUN_00188fc8(int);

struct Node { struct Node *next; struct Node *prev; int x8; int xC; };
struct Iter { struct Node *head; struct Node *cur; int x8; int xC; s64 mask; };

/* Hypothesis: unlinks `it` and re-links it before the next node of the list whose key (xC) has no bit in `mask`. */
void FUN_00174dc8(struct Iter *it)
{
    struct Node *n = it->head;
    while (n != 0) {
        int k = n->xC;
        if (k != 0 && (FUN_00188fc8(k) & it->mask) == 0)
            break;
        n = n->next;
    }
    if (it->head)
        it->head->prev = it->cur;
    it->cur->next = it->head;
    if (n) {
        struct Node *nx = n->next;
        it->cur = n;
        it->head = nx;
        if (nx)
            nx->prev = (struct Node *)it;
        it->cur->next = (struct Node *)it;
    } else {
        it->head = 0;
        it->cur = 0;
    }
}
