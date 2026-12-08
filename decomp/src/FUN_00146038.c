extern int D_003FAAB0;
extern char D_003CB9C8[];
extern int FUN_00145fa8(int);
extern int FUN_003538b8(int, int, int);
extern int FUN_00378eb8(int, char *);

void FUN_00146038(int a, int b, int c)
{
    int h = FUN_00145fa8(a);
    if (D_003FAAB0 >= 0) {
        D_003FAAB0 = FUN_003538b8(h, b, c);
        if (D_003FAAB0 < 0) {
            if (FUN_00378eb8(a, D_003CB9C8))
                D_003FAAB0 = 0;
        }
    }
}
