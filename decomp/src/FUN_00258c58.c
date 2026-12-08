/* Hypothesis: flag update. The do/while(0) is a permuter find: it gives the game's argument-register scheduling. */
extern int FUN_00188fc8(void *);
extern void FUN_00188fd0(void *, int);

void FUN_00258c58(void *o)
{
    int v = FUN_00188fc8(o);
    do { FUN_00188fd0(o, v | 0x228280); } while (0);
}
