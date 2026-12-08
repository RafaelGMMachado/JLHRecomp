struct Arg { char pad[4]; int value; };
extern float FUN_002a10e0(int);
int FUN_002a1850(void *ctx, struct Arg *arg) { return (int)(FUN_002a10e0(arg->value) * 30.0f); }
