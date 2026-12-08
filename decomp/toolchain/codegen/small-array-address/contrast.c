/* With an array of unknown size the cc1 writes lui/%lo explicitly and fills the delay slot
   (12 bytes); the game has 16. */
extern char D_003FBA38[];

char *func_00278528(void)
{
    return D_003FBA38;
}
