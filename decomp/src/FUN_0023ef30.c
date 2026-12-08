/* Hypothesis: calls only when a field is zero. */
struct O { char p[0x3DC]; int f3DC; };
extern int FUN_0019e5a8(void);

int FUN_0023ef30(void *a, struct O *b)
{
    if (b->f3DC)
        return 0;
    return FUN_0019e5a8();
}
