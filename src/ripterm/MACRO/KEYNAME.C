/* Look up a key with the required shift flags. */

#include <dos.h>

typedef struct {
    unsigned word, spare;  /* Word, Spare */
    char far *name;  /* Name string */
} Key;

extern int ScanTable;  /* Referenced by KeyName */
extern Key ShiftTable[], KeyLabels[];  /* Used together in KeyName */

/* Look up a key with the required shift flags. Return ScanTable. */
int far KeyName(unsigned long code)
{
    int i;
    unsigned long key, flags, required, value, scan;  /* Key code, Option bits, Required, Scan code */

    ScanTable = -1;
    for (i = 0; i < 240; i++) {
        _BX = i * sizeof(Key);
        key = (unsigned long)MK_FP(*(unsigned *)((char *)KeyLabels + _BX),
                                   *(unsigned *)((char *)ShiftTable + _BX));
        flags = code & 0xffff0000UL;
        required = key & 0xffff0000UL;
        value = code & 0xffff;
        scan = key & 0xffff;
        if (value == scan && (flags & required) == required) {
            ScanTable = i;
            break;
        }
    }
    return ScanTable;
}
