/* Empty counting loop. */
extern int D_003F7B28;
asm(".extern D_003F7B28, 4");

void FUN_00175118(void)
{
    int n = D_003F7B28;
    int i = 0;
    if (n > 0)
        do {
            i++;
        } while (i < n);
}
