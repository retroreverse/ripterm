/* Free rows. */

extern char PhoneBuf2[];  /* Working buffer used by AllocRows */
extern char PhoneBuf3[];  /* Working buffer used by AllocRows */
extern char PhoneBuf4[];  /* Working buffer used by AllocRows */
extern char PhoneBuf5[];  /* Working buffer used by AllocRows */
extern char PhoneBuf6[];  /* Working buffer used by AllocRows */
extern char PhoneBuf7[];  /* Working buffer used by AllocRows */
extern char PhoneBuf8[];  /* Working buffer used by AllocRows */
extern char PhoneBuf9[];  /* Working buffer used by AllocRows */
extern char PhoneBuf10[];  /* Working buffer used by AllocRows */
extern char PhoneBuf11[];  /* Working buffer used by AllocRows */
extern int far FreeBlock();

/* Free rows. Calls FreeBlock. */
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
