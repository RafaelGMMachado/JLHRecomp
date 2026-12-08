struct E { char p[0x28]; };
struct O { char p0[0x138]; short x138, x13A; char p13C[0xC]; float f148; char b14C, b14D; char p14E[6]; float f154, f158, f15C; char p160[0x46]; }; 
extern void FUN_00109ca8(struct O *, int, struct E *);
extern void FUN_00109db0(struct O *, int);
extern void FUN_00109db8(struct O *, int);
extern void FUN_00109f40(struct O *, int, float, float, float);
extern void FUN_00109dc0(struct O *, float);
void FUN_00109c30(struct O *o)
{
    FUN_00109ca8(o, o->b14C, (struct E *)(o->b14D * 0x28 + (int)o + 0x1A6));
    FUN_00109db0(o, o->x138);
    FUN_00109db8(o, o->x13A);
    FUN_00109f40(o, 0, o->f154, o->f158, o->f15C);
    FUN_00109dc0(o, o->f148);
}
