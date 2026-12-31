/* Alloc rows. */

extern long PhoneBuf2;
extern long PhoneBuf3;
extern long PhoneBuf4;
extern long PhoneBuf5;
extern long PhoneBuf6;
extern long PhoneBuf7;
extern long PhoneBuf8;
extern long PhoneBuf9;
extern long PhoneBuf10;
extern long PhoneBuf11;
extern long PhoneValue2;
extern long AllocRowsCtrl;
extern long AllocRowsCtrl2;
extern long AllocRowsCtrl3;
extern long AllocRowsCtrl4;
extern long AllocRowsCtrl5;
extern long AllocRowsCtrl6;
extern long AllocRowsCtrl7;
extern long AllocRowsCtrl8;
extern long PhoneValue3;
extern long far GetMemory();

int far FreeRows() { }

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
