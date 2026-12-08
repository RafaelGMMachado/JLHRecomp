/* Same source as decomp/src/FUN_002fe240.c: its 3-instruction loop gets 3 nops
   from the assembler short-loop rule (minimum 6 instructions with branch and
   delay slot), not from the C source. */
struct Node { struct Node *next; };
extern struct Node *D_003FBDA0;

int FUN_002fe240(void)
{
    struct Node *p;
    int n = 0;
    for (p = D_003FBDA0; p != 0; p = p->next)
        n++;
    return n;
}
