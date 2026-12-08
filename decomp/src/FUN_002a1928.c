struct Arg { char pad[4]; int x4; int x8; };
extern void FUN_002a1328(float, int);
int FUN_002a1928(void *ctx, struct Arg *arg) { FUN_002a1328((float)arg->x8, arg->x4); return 0; }
