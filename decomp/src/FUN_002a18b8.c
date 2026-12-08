struct Arg { char pad[4]; int value; };
extern int FUN_002a1228(int);
int FUN_002a18b8(void *ctx, struct Arg *arg) { return FUN_002a1228(arg->value) != 0; }
