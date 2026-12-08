extern float D_003FB160, D_003FB164, D_003FB180;

int func_001B6B90(float *p)
{
    float x = p[0] - D_003FB160;
    float y = p[1] - D_003FB164;

    return D_003FB180 > x * x + y * y;
}
