double dmat[2][3] = { { 1.5, -2.25, 3.0 }, { 4.25, 0.0, -6.5 } };
float fatt[3][2] = { { 0.5f, 1.5f }, { -2.0f, 3.25f }, { 4.0f, -5.5f } };
int imat[3][3] = { { 1,2,3 }, { 4,5,6 }, { 7,8,9 } };
int main(void) {
  double s = 0.0;
  float fs = 0.0f;
  int is = 0;
  for (int i = 0; i < 2; i++) for (int j = 0; j < 3; j++) s += dmat[i][j] * (double)(i + j + 1);
  for (int i = 0; i < 3; i++) for (int j = 0; j < 2; j++) fs += fatt[i][j] * (float)(i * 2 + j);
  for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) imat[i][j] = imat[i][j] * (i + 1) - j;
  for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) is += imat[i][j];
  dmat[1][1] = s;
  fatt[2][0] = fs;
  return ((int)s + (int)fs + is) & 127;
}
