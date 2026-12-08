extern int FUN_00374f74(void *, void *);
extern void FUN_00380ec0(int, void *, void *);
extern char D_003D0348[];

struct Tab { unsigned short count; char pad[2]; char ent[1]; };

/* Hypothesis: binary search of a name table (entries of 0xC bytes, name first); logs a lookup failure when `report` is set. */
char *FUN_00175c30(struct Tab *t, void *name, int report)
{
    int lo, hi, mid, c;
    char *base;
    if (t == 0)
        return 0;
    base = t->ent;
    lo = 0;
    hi = t->count - 1;
    {
        int last = hi;
        for (;;) {
            mid = (lo + hi) >> 1;
            if (!(mid >= 0)) {
                c = 1;
            } else {
                c = -1;
                if (last >= mid)
                    c = FUN_00374f74(name, *(void **)(base + mid * 0xC));
            }
            if (c == 0)
                return base + mid * 0xC;
            if (lo >= hi) {
                if (report)
                    FUN_00380ec0(2, D_003D0348, name);
                return 0;
            }
            if (c > 0)
                lo = mid + 1;
            else
                hi = mid - 1;
        }
    }
}
