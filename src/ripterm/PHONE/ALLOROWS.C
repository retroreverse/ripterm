/* Alloc rows. */

extern long PhoneBuf2;  /* Working buffer used by AllocRows */
extern long PhoneBuf3;  /* Working buffer used by AllocRows */
extern long PhoneBuf4;  /* Working buffer used by AllocRows */
extern long PhoneBuf5;  /* Working buffer used by AllocRows */
extern long PhoneBuf6;  /* Working buffer used by AllocRows */
extern long PhoneBuf7;  /* Working buffer used by AllocRows */
extern long PhoneBuf8;  /* Working buffer used by AllocRows */
extern long PhoneBuf9;  /* Working buffer used by AllocRows */
extern long PhoneBuf10;  /* Working buffer used by AllocRows */
extern long PhoneBuf11;  /* Working buffer used by AllocRows */
extern long PhoneValue2;  /* Shared by AllocRows and FormatEntry */
extern long AllocRowsCtrl;  /* Referenced by AllocRows */
extern long AllocRowsCtrl2;  /* Referenced by AllocRows */
extern long AllocRowsCtrl3;  /* Referenced by AllocRows */
extern long AllocRowsCtrl4;  /* Referenced by AllocRows */
extern long AllocRowsCtrl5;  /* Referenced by AllocRows */
extern long AllocRowsCtrl6;  /* Referenced by AllocRows */
extern long AllocRowsCtrl7;  /* Referenced by AllocRows */
extern long AllocRowsCtrl8;  /* Referenced by AllocRows */
extern long PhoneValue3;  /* Referenced by AllocRows */
extern long far GetMemory();

/* Local call target for BCC. The object joiner resolves FreeRows in its own module. */
int far FreeRows() { }

/* Allocate rows. Calls GetMemory and FreeRows. */
int far AllocRows(void)
{
    PhoneValue2 = (PhoneBuf2 = GetMemory(61));
    AllocRowsCtrl = (PhoneBuf3 = GetMemory(61));
    AllocRowsCtrl2 = (PhoneBuf4 = GetMemory(61));
    AllocRowsCtrl3 = (PhoneBuf5 = GetMemory(61));
    AllocRowsCtrl4 = (PhoneBuf6 = GetMemory(61));
    AllocRowsCtrl5 = (PhoneBuf7 = GetMemory(61));
    AllocRowsCtrl6 = (PhoneBuf8 = GetMemory(61));
    AllocRowsCtrl7 = (PhoneBuf9 = GetMemory(61));
    AllocRowsCtrl8 = (PhoneBuf10 = GetMemory(61));
    PhoneValue3 = (PhoneBuf11 = GetMemory(61));
    if (!PhoneBuf2 || !PhoneBuf3 || !PhoneBuf4 || !PhoneBuf5 || !PhoneBuf6 ||
        !PhoneBuf7 || !PhoneBuf8 || !PhoneBuf9 || !PhoneBuf10 || !PhoneBuf11) {
        FreeRows();
        return 0;
    }
    return 1;
}
