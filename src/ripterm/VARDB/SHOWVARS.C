/* Show variables. */

extern char HostNames[];
extern char HostNameEnd;
extern char VarListEnd;
extern char VardbFmtS[];
extern char VardbFmt12S6060S[];
extern int far sprintf();
extern int far ExpandHost();
extern int far SendString();
extern int far TrimRight();

void far ShowVariables(void)
{
    int i;
    char buf[30];
    char buf2[256];
    char buf3[256];

    HostNameEnd = 1;
    i = 0;
    do {
        sprintf(buf, VardbFmtS, (*(long *)&HostNames[i * 6]));
        ExpandHost(buf, buf3, 256);
        VarListEnd = 1;
        TrimRight(buf3);
        sprintf(buf2, VardbFmt12S6060S, (*(long *)&HostNames[i * 6]), buf3);
        SendString(buf2);
        VarListEnd = 0;
        i++;
    } while (i < 103);
    HostNameEnd = 0;
}
