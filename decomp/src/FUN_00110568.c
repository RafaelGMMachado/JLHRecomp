/* Table lookup: returns D_003FA940[i].  Found by the permuter
   (decomp/toolchain/permuter/FUN_00110568): the one-pass do/while only changes the
   order of lui/addiu and sll; the plain `return D_003FA940[i];` emits the sll
   between the lui and the addiu. */
extern int D_003FA940[];

int FUN_00110568(int i)
{
    int *table = D_003FA940;
    int again = 0;

    do {
        return table[i];
    } while (again);
}
