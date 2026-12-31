/* Host pointer. */

extern long HostBuffer;

long far HostPointer(long data)
{
    char far *ptr;
    char far *ptr2;

    ptr2 = (*(char far * *)&HostBuffer);
    ptr = (*(char far * *)&data);
    while ((*(char far *)ptr) != 0) {
        if ((*(char far *)ptr) == 92 || (*(char far *)ptr) == 124) {
            (*(char far *)ptr2) = 92;
            (*(int *)(char *)&ptr2)++;
        }
        (*(char far *)ptr2) = (*(char far *)ptr);
        (*(int *)(char *)&ptr)++;
        (*(int *)(char *)&ptr2)++;
    }
    (*(char far *)ptr2) = 0;
    return HostBuffer;
}
