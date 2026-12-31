/* Load resource. */

extern char ResourceStatUpPtr[];
extern char LoadResourceValue[];
extern char LoadResourceBuf[];
extern char ResourceFmtResourceSNotFound[];
extern char ResourceTxtInsufficientMemor[];
extern char ResourceFmtErrorSeekingSReso[];
extern char ResourceTxtInvalidFileFormat[];
extern char ResourceFmtErrorReadingResou[];
extern int far farfree();
extern long far lseek();
extern int far stricmp();
extern long far GetMemory();
extern int far read();
extern int far ErrorBox();
extern int far Quit();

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
