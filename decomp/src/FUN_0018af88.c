typedef struct Slot { char buf[0x1030]; int id; int state; } Slot;
extern Slot D_005F4558[16];
int FUN_0018af88(int id) { if (id != 0) { Slot *base = D_005F4558; int i = id & 0xFF; int new_var = i; if (D_005F4558[new_var].id == id) goto yes; } return 0; yes: return 1; }
