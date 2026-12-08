struct FUN_00112eb0_object {
    char pad[944];
    unsigned int count;
};

void *FUN_00112eb0(struct FUN_00112eb0_object *obj, unsigned int index)
{
    if (index >= obj->count)
        obj->count = index + 1;

    return (char *)obj + index * 48;
}
