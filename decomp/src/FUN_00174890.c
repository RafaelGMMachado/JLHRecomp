struct N { struct N *next; int pad[3]; };
extern struct N D_0057DF98[];
extern struct N *D_003FADE4;

void FUN_00174890(void)
{
    int i = 0;
    do {
        D_0057DF98[i].next = &D_0057DF98[i + 1];
        i++;
    } while (i < 0x2F9F);
    D_003FADE4 = D_0057DF98;
    D_0057DF98[i].next = 0;
}
