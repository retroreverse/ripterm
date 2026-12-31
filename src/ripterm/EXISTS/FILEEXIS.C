/* File open test. */

extern char ExistsTxtR[];  /* Display text for FileExists */
extern int far fclose();
extern long far fopen();

/* Test for the named file on disk. */
int far FileExists(long path)
{
    long offset;  /* Result from fopen */

    if (!(offset = fopen(path, ExistsTxtR))) {
        return 0;
    }
    fclose(offset);
    return 1;
}
