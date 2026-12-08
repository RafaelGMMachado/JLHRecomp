/* Volatile read of the word at +8 of a global block; the value is left in
   $v0.  A plain `return D_004D5B78.c;` puts the address in $v1 and a void
   read loads into $v1; the two identical branches (permuter find, same
   effect as vcall-dup-branch) give the game's $v0/$v0.  Callers may read
   the value from $v0, so the real prototype probably returns int. */
struct Blk { int a; int b; int c; };
extern volatile struct Blk D_004D5B78;

void FUN_00147e10(void)
{
    if (&D_004D5B78)
        D_004D5B78.c;
    else
        D_004D5B78.c;
}
