struct Obj {
    char pad[0x4c]; int x4c; int x50; int x54; char pad2[0x28];
    int x80; char pad3[8]; float f8c; int x90;
};

void FUN_0010a600(struct Obj *o, int v)
{
    if (o->x4c == 0 && v != o->x50) {
        o->x54 = o->x50;
        o->f8c = 0.04f;
        o->x50 = v;
        o->x90 = 0;
        o->x80 = 0;
    }
}
