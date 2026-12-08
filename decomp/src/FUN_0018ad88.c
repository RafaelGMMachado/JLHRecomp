typedef struct Slot { char buf[0x1030]; int id; int state; } Slot;
extern Slot D_005F4558[16];
asm(".extern D_003F7E9C, 4");
asm(".extern D_003F7EA0, 4");
extern Slot *D_003F7E9C; extern Slot *D_003F7EA0;
extern Slot D_005ECC60;
void FUN_0018ad88(int id) {
  if (id != 0) {
    Slot *base = D_005F4558;
    int i = id & 0xFF;
    int new_var = i;
    if (D_005F4558[new_var].id == id) {
      D_003F7EA0 = 0;
      D_003F7E9C = &D_005ECC60;
    }
  }
}
