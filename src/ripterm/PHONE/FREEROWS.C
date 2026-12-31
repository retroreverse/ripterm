/* Free rows. */

extern char PhoneBuf2[];
extern char PhoneBuf3[];
extern char PhoneBuf4[];
extern char PhoneBuf5[];
extern char PhoneBuf6[];
extern char PhoneBuf7[];
extern char PhoneBuf8[];
extern char PhoneBuf9[];
extern char PhoneBuf10[];
extern char PhoneBuf11[];
extern int far FreeBlock();

void far FreeRows(void)
{
    FreeBlock(PhoneBuf2);
    FreeBlock(PhoneBuf3);
    FreeBlock(PhoneBuf4);
    FreeBlock(PhoneBuf5);
    FreeBlock(PhoneBuf6);
    FreeBlock(PhoneBuf7);
    FreeBlock(PhoneBuf8);
    FreeBlock(PhoneBuf9);
    FreeBlock(PhoneBuf10);
    FreeBlock(PhoneBuf11);
}
