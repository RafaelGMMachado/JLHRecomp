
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
void FUN_00173298(struct N *n)
{
  struct N *p = n->prev;
  struct N *new_var;
  char *new_var2;
  if (p != 0)
  {
    int cx;
    int cy;
    struct N **head;
    struct N *t;
    *((struct N **) p) = n->next;
    t = n->next;
    if (t != 0)
    {
      t->prev = n->prev;
    }
    cx = (((int) n->x) + 0x2D00) >> 8;
    cy = (((int) n->y) + 0x2D00) >> 8;
    if (((((unsigned int) cx) < 0x5A) && (cy >= 0)) && (cy < 0x5A))
    {
      new_var2 = D_005760F8 + (cx * 4);
      head = (struct N **) ((cy * 0x168) + (__SIZE_TYPE__) new_var2);
    }
    else
    {
      head = &D_003FADB4;
    }
    new_var = *head;
    n->prev = (struct N *) head;
    n->next = new_var;
    *head = n;
    if (n->next != 0)
    {
      n->next->prev = n;
    }
  }
}
