/* File open test. */

extern char ExistsTxtR[];
extern int far fclose();
extern long far fopen();

int far FileExists(long path)
{
    long offset;

    if (!(offset = fopen(path, ExistsTxtR))) {
        return 0;
    }
    fclose(offset);
    return 1;
}
