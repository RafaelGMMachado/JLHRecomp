struct Q { float x, y, z, w; };
extern void FUN_00142a10(struct Q *, short, float, float, float);
extern void FUN_00142ae0(void *, struct Q *, void *);
void FUN_00104e10(void *o, short a)
{
    struct Q q;
    q.x = 0; q.y = 0; q.z = 0; q.w = 0;
    FUN_00142a10(&q, -a, q.x, q.x, 1.0f);
    FUN_00142ae0(o, &q, o);
}
