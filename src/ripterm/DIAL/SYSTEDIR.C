/* System dir. */

extern char DialTxtUseWhatDirectorySy[];
extern char SystemPath[];
extern int far strcpy();
extern int far strupr();
extern int far TrimRight();
extern int far TrimLeft();
extern int far Prompt();

int far SystemDir(void)
{
    char buf[14];

    (*(char *)buf) = 0;
    if (!(Prompt(50, 40, buf, 12, DialTxtUseWhatDirectorySy, 670))) {
        return 0;
    }
    TrimLeft(buf);
    TrimRight(buf);
    strupr(buf);
    strcpy(SystemPath, buf);
    return 1;
}
