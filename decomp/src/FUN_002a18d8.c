struct Arg { char pad[4]; int x4; int x8; };
extern void FUN_002a1270(int, int);
int FUN_002a18d8(void *ctx, struct Arg *arg) { FUN_002a1270(arg->x4, arg->x8 != 0); return 0; }
