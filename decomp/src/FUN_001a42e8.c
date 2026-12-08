struct O { char pad[0x10]; int x10; };
extern int FUN_001a43a8(int);

int FUN_001a42e8(struct O *o)
{
    return (FUN_001a43a8(o->x10) << 12) / 48000;
}
