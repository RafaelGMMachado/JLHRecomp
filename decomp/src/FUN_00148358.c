struct E { int a, b; char *name; int c; };
extern struct E D_00561580[];
extern int D_003F7338;
asm(".extern D_003F7338, 4");
extern int FUN_00374f74(char *, char *);

int FUN_00148358(char *name)
{
    int i = 0;
    if (D_003F7338 > 0) {
again:
        do { } while (0);
            if (!FUN_00374f74(D_00561580[i].name, name))
                return 1;
            i++;
        if (i < D_003F7338)
            goto again;
    }
    return 0;
}
