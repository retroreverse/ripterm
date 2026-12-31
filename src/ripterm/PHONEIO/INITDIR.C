/* Init directory. */

extern char PhoneEntry[];
extern int far close();
extern int far ClearEntry();

int far WriteEntry() { }

int far InitDirectory(int handle)
{
    int i;

    ClearEntry();
    i = 0;
    do {
        if (!(WriteEntry(i, PhoneEntry))) {
            close(handle);
            break;
        }
        i++;
    } while (i < 100);
    return handle;
}
