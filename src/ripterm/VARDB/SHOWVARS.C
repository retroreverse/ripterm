/* Show variables. */

extern char HostNames[];  /* Shared by ExpandVar and ShowVariables */
extern char HostNameEnd;  /* Shared by ExpandVar and ShowVariables */
extern char VarListEnd;  /* Shared by ListVariables and ShowVariables */
extern char VardbFmtS[];  /* Format template for ShowVariables */
extern char VardbFmt12S6060S[];  /* Format template for ShowVariables */
extern int far sprintf();
extern int far ExpandHost();
extern int far SendString();
extern int far TrimRight();

/* Show variables. Uses ExpandHost and SendString. */
void far ShowVariables(void)
{
    int i;
    char buf[30];  /* Passed to sprintf */
    char buf2[256];  /* Passed to sprintf */
    char buf3[256];  /* Passed to TrimRight */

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
