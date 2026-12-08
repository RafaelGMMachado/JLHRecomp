struct N { struct N *next; struct N *prev; char pad[0x28]; float x; float y; };
extern struct N *D_003FADB4;
extern char D_005760F8[];
extern void FUN_001730a8();

void FUN_00173128(struct N *n)
{
    int cx;
    int cy;
    struct N **head;
    struct N *t;
    FUN_001730a8();
    cx = ((int)n->x + 0x2D00) >> 8;
    cy = ((int)n->y + 0x2D00) >> 8;
    if ((unsigned int)cx < 0x5A && cy >= 0 && cy < 0x5A)
        head = (struct N **)(D_005760F8 + cx * 4 + cy * 0x168);
    else
        head = &D_003FADB4;
    n->prev = (struct N *)head;
    n->next = *head;
    *head = n;
    t = n->next;
    if (t != 0)
        t->prev = n;
}
