typedef struct { int a, b, c; } V3;
typedef struct { char pad[0x30]; int mode; } Obj;
extern void FUN_00252700();
extern void FUN_00252948();

void FUN_00252090(Obj *o, V3 *p)
{
    V3 v = *p;
    
    switch (o->mode) {
    case 0:
        FUN_00252700(o);
        break;
    case 1:
        FUN_00252948(o);
        break;
    }
}
