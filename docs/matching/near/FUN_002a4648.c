struct Object { char pad[0x140]; long flags; };
int FUN_002a4648(struct Object *arg) { return (arg->flags & 0x04800000) != 0; }
