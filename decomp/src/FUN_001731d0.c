
struct N
{
  struct N *next;
  struct N *prev;
  char pad[0x28];
  float x;
  float y;
};
extern struct N *D_003FADB4;
extern char D_005760F8[];
extern void FUN_001730a8();
void FUN_001731d0(struct N *n)
{
  char *new_var;
  int cx;
  int cy;
  struct N **head;
  struct N *first;
  FUN_001730a8();
  cx = (((int) n->x) + 0x2D00) >> 8;
  cy = (((int) n->y) + 0x2D00) >> 8;
  if (((((unsigned int) cx) < 0x5A) && (cy >= 0)) && (cy < 0x5A))
  {
    new_var = D_005760F8;
    head = (struct N **) ((cy * 0x168) + (__SIZE_TYPE__) (new_var + (cx * 4)));
  }
  else
  {
    head = &D_003FADB4;
  }
  first = *head;
  n->prev = (struct N *) head;
  n->next = first;
  *head = n;
  if (n->next != 0)
  {
    n->next->prev = n;
  }
}
