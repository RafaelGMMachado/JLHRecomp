void FUN_0016ba88(char *o)
{
    if (0.0f < *(float *)(o + 0x524)) {
        *(float *)(o + 0x524) -= 0.016666668f;
        if (*(int *)(o + 0x51C) == 1 && *(float *)(o + 0x524) * 60.0f <= (float)*(int *)(o + 0x510))
            *(int *)(o + 0x51C) = 0;
        if (*(float *)(o + 0x524) < 0.0f)
            *(float *)(o + 0x524) = 0.0f;
    }
}
