/* Load resource. */

extern char ResourceStatUpPtr[];  /* Referenced by LoadResource */
extern char LoadResourceValue[];  /* Referenced by LoadResource */
extern char LoadResourceBuf[];  /* Working buffer used by LoadResource */
extern char ResourceFmtResourceSNotFound[];  /* Format template for LoadResource */
extern char ResourceTxtInsufficientMemor[];  /* Display text for LoadResource */
extern char ResourceFmtErrorSeekingSReso[];  /* Format template for LoadResource */
extern char ResourceTxtInvalidFileFormat[];  /* Display text for LoadResource */
extern char ResourceFmtErrorReadingResou[];  /* Format template for LoadResource */
extern int far farfree();
extern long far lseek();
extern int far stricmp();
extern long far GetMemory();
extern int far read();
extern int far ErrorBox();
extern int far Quit();

/* Load resource. Uses ErrorBox and GetMemory. */
long far LoadResource(int value, long value2, char far *src)
{
    int i;
    int temp;

    temp = 0;
    i = 0;
    do {
        if (!(stricmp((*(long *)&ResourceStatUpPtr[i * 10]), value2))) {
            temp = 1;
            break;
        }
        i++;
    } while (i < 14);
    if (!temp) {
        ErrorBox(ResourceFmtResourceSNotFound, value2);
        Quit(80);
    }
    if (!((*(long far *)src) = GetMemory((*(int *)&LoadResourceValue[i *
        10])))) {
        ErrorBox(ResourceTxtInsufficientMemor);
        Quit(80);
    }
    if ((lseek(value, (*(long *)&LoadResourceBuf[i * 10]), 0)) == (-1L)) {
        farfree((*(long far *)src));
        (*(long far *)src) = 0L;
        ErrorBox(ResourceFmtErrorSeekingSReso, value2);
    } else {
        if ((*(unsigned int *)&LoadResourceValue[i * 10]) <= 0) {
            farfree((*(long far *)src));
            (*(long far *)src) = 0L;
            ErrorBox(ResourceTxtInvalidFileFormat);
        } else {
            if ((read(value, (*(long far *)src), (*(int
                *)&LoadResourceValue[i * 10]))) == (*(int
                *)&LoadResourceValue[i * 10])) {
                return (*(long far *)src);
            }
            farfree((*(long far *)src));
            (*(long far *)src) = 0L;
            ErrorBox(ResourceFmtErrorReadingResou, value2);
        }
    }
    Quit(80);
    return (*(long far *)src);
}
