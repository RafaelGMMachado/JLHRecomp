struct S { char p[8]; char *f8; };
extern struct S D_006C7630;
extern char D_003B57F0[];
extern void FUN_0019d090(struct S *, int);

void FUN_00266930(void)
{
    D_006C7630.f8 = D_003B57F0;
    FUN_0019d090(&D_006C7630, 2);
}
