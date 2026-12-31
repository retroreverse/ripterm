/* Database size key. */

extern char SizeTag;  /* Size tag shared across routines */

/* Handle size key in the record database. */
void far DbSizeKey(int size, char far *key)
{
    (*(char far *)key) = SizeTag;
    key++;
    (*(char far *)key) = (char)(size >> 8);
    key++;
    (*(char far *)key) = ((char)size);
}
