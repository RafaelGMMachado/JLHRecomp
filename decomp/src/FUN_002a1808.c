struct Arg { char pad[4]; int value; };
extern void FUN_002a1008(int);
void FUN_002a1808(void *ctx, struct Arg *arg) { FUN_002a1008(arg->value); }
