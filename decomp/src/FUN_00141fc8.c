void FUN_00141fc8(float *m, float w, float h, float s, float zmin, float zmax, float n, float f)
{
  float k = (zmax - zmin) * f;
  float new_var;
  float new_var2;
  m[0] = s * w;
  m[1] = 0.0f;
  m[2] = 0.0f;
  m[3] = 0.0f;
  m[4] = 0.0f;
  m[5] = s * h;
  m[6] = 0.0f;
  m[7] = (new_var = 0.0f);
  m[8] = 0.0f;
  m[9] = 0.0f;
  new_var2 = k * n;
  m[10] = zmax - (k / (f - n));
  m[11] = 1.0f;
  m[12] = 0.0f;
  m[13] = 0.0f;
  m[14] = new_var2 / (f - n);
  m[15] = 0.0f;
}
