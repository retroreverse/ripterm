/* Read directory. */

extern int PhoneioValue;
extern char PhoneioFmtCantSeekSRecordD[];
extern char PhoneioFmtErrorReadingRecord[];
extern long far lseek();
extern int far read();
extern int far Message();

int far EntryUsed() { }

int far ReadDirectory(long path, int handle)
{
    int i;
    char buf[100];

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
