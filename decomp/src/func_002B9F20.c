struct O { char pad[0xa]; short s; };
int func_002B9F20(struct O *o, unsigned short m) { return (o->s & m) != 0; }
