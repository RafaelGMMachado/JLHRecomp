typedef struct 
{
  int x0;
  int x4;
  int x8;
  int xC;
  char *x10;
  int x14;
  int x18;
} Node;
void func_001E02E0(char *o)
{
  Node *a = (Node *) (o + 4);
  char *new_var;
  Node *b = (Node *) (o + 0x24);
  Node *c = (Node *) (o + 0x4C);
  int new_var2;
  char *d = o + 0x94;
  a->x0 = *((int *) (o + 0x13C));
  a->x4 = 0;
 do { a->x8 = 0; b->x0 = *((int *) (o + 0x13C)); b->x4 = 0; b->x8 = 0; c->x0 = *((int *) (o + 0x13C)); c->x4 = 0; c->x8 = 0; a->x14 = *((int *) (o + 0x140)); a->x10 = d; a->x18 = (int) o; new_var = o; b->x14 = *((int *) (new_var + 0x140)); b->x10 = d; b->x18 = (int) new_var; new_var2 = *((int *) (new_var + 0x140)); } while (0);
  c->x18 = (int) new_var;
  c->x14 = new_var2;
  c->x10 = d;
}
