/* Hypothesis: calls with a string. */
struct A { int p; int f4; };
extern char D_003E1ED8[];
extern void FUN_00380ec0(int, char *, int);

int FUN_00260640(void *a, struct A *b)
{
    FUN_00380ec0(4, D_003E1ED8, b->f4);
    return 0;
}
