/* Tests a 64-bit flag mask at +0x58 against the bits returned by the helper.
   An if/return pair becomes li 1 + movn; `!(x & m)` / `== 0` gives sltu. */
struct Obj { char pad[0x58]; long f58; };
extern long FUN_00188fc8(int);

int FUN_00100520(struct Obj *o, int key)
{
    if (FUN_00188fc8(key) & o->f58)
        return 0;
    return 1;
}
