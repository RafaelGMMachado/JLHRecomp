/* Pushes a block on the free list. */
extern void *D_003FADE4;

void FUN_00174910(void **p)
{
    *p = D_003FADE4;
    D_003FADE4 = p;
}
