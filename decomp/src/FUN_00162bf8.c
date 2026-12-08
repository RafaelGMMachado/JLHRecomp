struct P { float x, y; };
extern struct P D_006BC900[];

int FUN_00162bf8(struct P *p)
{
    int r = 0; if (p->x <= D_006BC900->x + 480.0f && D_006BC900->x - 480.0f <= p->x && p->y <= D_006BC900->y + 480.0f && D_006BC900->y - 480.0f <= p->y) r = 1;
    return r;
}
