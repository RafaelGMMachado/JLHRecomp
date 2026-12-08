extern void FUN_00174ae0(int *);

void FUN_00174b78(int **head)
{
    int *n = *head;
    int *cur;

    while (n) {
        cur = n;
        n = (int *)*n;
        FUN_00174ae0(cur);
    }
}
