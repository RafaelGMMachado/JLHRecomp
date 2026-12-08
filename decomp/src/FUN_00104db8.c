struct Q { float x, y, z, w; };
extern void FUN_00142d70(float, float);
void FUN_00104db8(struct Q *q)
{
    FUN_00142d70(2.0f * (q->x * q->y + q->z * q->w),
                 q->x * q->x - q->y * q->y - q->z * q->z + q->w * q->w);
}
