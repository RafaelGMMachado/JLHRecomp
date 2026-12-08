/* Passes the singleton from FUN_00294700 to FUN_002946b8. */
extern void *FUN_00294700(void);
extern int FUN_002946b8(void *);

int FUN_00296c68(void)
{
    return FUN_002946b8(FUN_00294700());
}
