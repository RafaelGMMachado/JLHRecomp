struct Q { char pad[0xC]; short s; char pad2[2]; };
struct Obj { char pad[0x4A]; char b4A; char pad2[0x19]; char b64; char pad3[3]; int arr[1]; };

short FUN_0017d818(struct Obj *o, int i)
{
    int n = o->b64 * (o->b4A + 1);
    struct Q *q = (struct Q *)&o->arr[n];
    return q[i].s;
}
