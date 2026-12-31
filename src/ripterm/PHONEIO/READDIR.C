/* Read directory. */

extern int PhoneioValue;  /* Shared by CopyEntries and ReadDirectory */
extern char PhoneioFmtCantSeekSRecordD[];  /* Format template for ReadDirectory */
extern char PhoneioFmtErrorReadingRecord[];  /* Format template for ReadDirectory */
extern long far lseek();
extern int far read();
extern int far Message();

/* Local call target for BCC. The object joiner resolves EntryUsed in its own module. */
int far EntryUsed() { }

/* Read directory. Calls Message and EntryUsed. */
int far ReadDirectory(long path, int handle)
{
    int i;
    char buf[100];  /* Passed to EntryUsed */

    i = 0;
    do {
        if ((lseek(handle, (100L * ((long)i)), 0)) == (-1L)) {
        doMessage:;
            Message(-1, PhoneioFmtCantSeekSRecordD, path, i, path);
            break;
        }
        if ((read(handle, buf, 100)) == (-1)) {
            Message(-1, PhoneioFmtErrorReadingRecord, i, path);
            break;
        }
        if (EntryUsed(buf)) {
            PhoneioValue = i;
            if ((lseek(handle, (100L * ((long)i)), 0)) == (-1L)) {
                goto doMessage;
            }
            return 1;
        }
        i++;
    } while (i < 100);
    return 0;
}
