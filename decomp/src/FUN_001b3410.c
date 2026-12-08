struct E { char p[8]; unsigned short n; short q; };
extern struct E D_006B44C0[];

void FUN_001b3410(char *o)
{
    if (*(short *)(o + 0x18)) {
        struct E *e = &D_006B44C0[*(short *)(o + 0x1A)];
        e->n = e->n + 1;
    }
}
