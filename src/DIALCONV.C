/* DIALCONV - converts Telix 3.0+ and TeleMate 2.0+ dialing directories to
   the RIPterm dialing directory format. */

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <mem.h>
#include <ctype.h>
#include <conio.h>
#include <dos.h>
#include <io.h>
#include <errno.h>

#define MAXENTRY 100

typedef struct {                /* RIPterm directory record, 100 bytes */
    char name[25];
    char phone[25];
    int  port;
    long baud;
    char databits;
    char stopbits;
    char parity;                /* 0 none, 1 odd, 2 even */
    char unused1[13];
    long calls;
    int  lastcall;              /* DOS date */
    int  unused2;
    char inuse;
    char unused3[19];
} RIPREC;

typedef struct {                /* TeleMate directory record, 131 bytes of text */
    char name[64];
    char phone[21];
    char params[9];             /* baud rate (6), parity, data bits, stop bits */
    char port;
    char unused1;
    char calls[7];
    char lastcall[10];
    char type;
    char unused2[17];
} TMREC;

typedef struct {                /* Telix directory record, 86 bytes */
    char name[25];
    char phone[17];
    char baud;
    char parity;
    char databits;
    char stopbits;
    char unused1[12];
    char lastcall[6];
    unsigned calls;
    char unused2[20];
} TELIXREC;

typedef struct {                /* Telix directory header, 64 bytes */
    long id;
    int  version;
    int  entries;
    char unused[56];
} TELIXHDR;

int   ViewOnly  = 0;
FILE *InFile    = NULL;
FILE *OutFile   = NULL;
char *InName    = NULL;
char *OutName   = NULL;
int   Processed = 0;
int   Written   = 0;

long     FileSize;
TELIXHDR TelixHdr;
TELIXREC Telix;
TMREC    Tm;
RIPREC   Rip;

void Banner(void)
{
    textattr(0x1f);
    cprintf("\n\r");
    clreol();
    cprintf("%s %s ", "DIALCONV.EXE", "v1.00");
    textattr(0x17);
    cprintf("- %s\n\r", "RIPterm Dialing Directory conversion utility");
    textattr(2);
    clreol();
    cprintf("Copyright (c) %s, %s.  All Rights Reserved", "1993", "TeleGrafix Communications, Inc");
    textattr(7);
    cprintf("\n\r");
    clreol();
    cprintf("\n\r");
}

void Usage(int code)
{
    textattr(15);
    clrscr();
    Banner();
    textattr(3);
    cprintf("FORMAT:  DIALCONV [-v] <directory-file> [output-file]\n\r");
    cprintf("\n\r");
    cprintf("where: <directory-file> ... Directory file to read-in\n\r");
    cprintf("          <output-file> ... RIPterm Directory file to output\n\r");
    cprintf("\n\r");
    cprintf("Flags:               -v ... View Source Directory - do not convert!\n\r");
    cprintf("\n\r");
    textattr(7);
    cprintf("This program will convert Telix v3.0+ Directory Files, and TeleMate v2.0+\n\r");
    cprintf("files to the RIPterm Dialing Directory format.  This program is intended\n\r");
    cprintf("to allow you to import Telix or TeleMate dialing directory files quickly\n\r");
    cprintf("and easily into your RIPterm system.\n\r");
    cprintf("\n\r");
    exit(code);
}

void Error(char *fmt, ...)
{
    va_list ap;
    char buf[256];

    va_start(ap, fmt);
    vsprintf(buf, fmt, ap);
    fprintf(stderr, "\a");
    textattr(14);
    clreol();
    cprintf("\n\rERROR: ");
    textattr(12);
    clreol();
    cprintf("%s\n\r\n\r", buf);
    textattr(7);
}

void SysError(char *fmt, ...)
{
    va_list ap;
    char buf[256];

    va_start(ap, fmt);
    vsprintf(buf, fmt, ap);
    fprintf(stderr, "\a");
    textattr(14);
    clreol();
    cprintf("\n\r     ERROR: ");
    textattr(12);
    clreol();
    cprintf("%s\n\r", buf);
    textattr(14);
    clreol();
    cprintf("  MESSAAGE: ");
    textattr(12);
    clreol();
    cprintf("%s\n\r\n\r", sys_errlist[errno]);
    textattr(7);
}

void CloseFiles(void)
{
    if (InFile)
        fclose(InFile);
    if (OutFile)
        fclose(OutFile);
    InFile = NULL;
    OutFile = NULL;
}

void Quit(int code)
{
    CloseFiles();
    exit(code);
}

void OpenFiles(void)
{
    if ((InFile = fopen(InName, "rb")) == NULL) {
        SysError("Unable to open input file \"%s\"", InName);
        Quit(20);
    }
    if (OutName) {
        if ((OutFile = fopen(OutName, "wb")) == NULL) {
            fclose(InFile);
            InFile = NULL;
            SysError("Unable to open output file \"%s\"", OutName);
            Quit(25);
        }
    }
}

int FileType(void)              /* 1 = Telix, 2 = TeleMate, 0 = neither */
{
    FileSize = filelength(fileno(InFile));
    if (FileSize < 64L) {
        Error("File is too small to be a dialing directory");
        Quit(30);
    }
    else if (fread(&TelixHdr, sizeof(TelixHdr), 1, InFile) != 1) {
        SysError("Unable to analyze the Header of file %s", InName);
        Quit(31);
    }
    else if (TelixHdr.id == 0x2e2b291aL)
        return 1;
    else if (fseek(InFile, 0L, SEEK_SET)) {
        SysError("Cannot seek to beginning of file %s", InName);
        Quit(32);
    }
    else if (FileSize % (long)sizeof(TMREC) == 0)
        return 2;
    else
        return 0;
    return 0;
}

void Announce(char *type)
{
    textattr(9);
    cprintf("\x04 ");
    textattr(15);
    cprintf("Processing a ");
    textattr(14);
    cprintf("%s", type);
    textattr(15);
    cprintf(" dialing directory file\n\r\n\r");
    textattr(7);
}

char *Trim(char *s)
{
    int i;

    if (s == NULL)
        return NULL;
    i = strlen(s);
    while (i && s[i - 1] == ' ') {
        i--;
        s[i] = 0;
    }
    return s;
}

int Today(void)
{
    union REGS r;

    r.h.ah = 0x2a;
    intdos(&r, &r);
    return (r.h.dh << 5) + r.h.dl + ((r.x.cx - 1980) << 9);
}

int ParseDate(char *s)
{
    int month, day, year;

    if (sscanf(s, "%d/%d/%d", &month, &day, &year) == 3 ||
        (year = (((Today() >> 9) & 0x7f) + 1980) % 100,
         sscanf(s, "%d/%d", &month, &day) == 2))
        return (month << 5) + day + ((year + (year < 80 ? 2000 : 1900) - 1980) << 9);
    else
        return -1;
}

int DosDate(char *s)
{
    if (strlen(s) != 8)
        return 0;
    if (*s == ' ')
        return 0;
    return ParseDate(s);
}

void ClearRecord(void)
{
    setmem(&Rip, sizeof(Rip), 0);
    Rip.baud = 2400L;
    Rip.stopbits = 1;
    Rip.databits = 8;
    Rip.parity = 0;
    Rip.port = 1;
    Rip.inuse = 1;
}

void WriteRecord(void)
{
    Written++;
    if (OutFile) {
        if (fwrite(&Rip, sizeof(Rip), 1, OutFile) != 1) {
            SysError("Unable to write record to RIPterm dialing directory");
            Quit(45);
        }
    }
}

void FillDirectory(void)
{
    int i, n;

    if (Written < MAXENTRY) {
        n = MAXENTRY - Written;
        ClearRecord();
        for (i = 0; i < n; i++)
            WriteRecord();
    }
}

long TelixBaud(int code)
{
    switch (code) {
        case 0: return 300L;
        case 1: return 1200L;
        case 2: return 2400L;
        case 3: return 4800L;
        case 4: return 9600L;
        case 5: return 19200L;
        case 6: return 38400L;
        case 7: return 57600L;
        case 8: return 115200L;
        default: return 0L;
    }
}

char *TelixParityName(char parity)
{
    switch (parity) {
        case 0: return "NONE";
        case 1: return "EVEN";
        case 2: return "ODD";
        default: return "NONE";
    }
}

int TelixParity(char parity)
{
    switch (parity) {
        case 0: return 0;
        case 1: return 2;
        case 2: return 1;
        default: return 0;
    }
}

char *TelixDate(char *s)
{
    static char buf[9];

    sprintf(buf, "%-.2s/%-.2s/%-.2s", s, s + 2, s + 4);
    return buf;
}

int TelixPort(void)
{
    return 1;
}

int TelixEmpty(char *name)
{
    char buf[26];

    setmem(buf, sizeof(buf), 0);
    strncpy(buf, name, 25);
    Trim(buf);
    return strlen(buf) == 0;
}

void TelixEntry(int i)
{
    if (!TelixEmpty(Telix.name)) {
        Processed++;
        if (ViewOnly) {
            fprintf(stdout, "%3d ...    Name: %-25.25s           Phone: %-17.17s\n",
                    i + 1, Telix.name, Telix.phone);
            fprintf(stdout, "           Baud: %-6ld       Parity: %-6s   Total Calls: %u\n",
                    TelixBaud(Telix.baud), TelixParityName(Telix.parity), Telix.calls);
            fprintf(stdout, "      Data Bits: %d         Stop Bits: %-6d     Last Call: %s\n",
                    Telix.databits, Telix.stopbits, TelixDate(Telix.lastcall));
            fprintf(stdout, "       COM Port: %d\n", TelixPort());
            fprintf(stdout, "\n");
        }
        if (OutFile) {
            setmem(&Rip, sizeof(Rip), 0);
            strncpy(Rip.name, Telix.name, 24);
            strncpy(Rip.phone, Telix.phone, 17);
            Rip.port = 1;
            Rip.baud = TelixBaud(Telix.baud);
            Rip.databits = Telix.databits;
            Rip.stopbits = Telix.stopbits;
            Rip.parity = TelixParity(Telix.parity);
            Rip.calls = Telix.calls;
            Rip.lastcall = DosDate(TelixDate(Telix.lastcall));
            if (strlen(Rip.phone))
                Rip.inuse = 1;
            else
                Rip.inuse = 0;
            WriteRecord();
        }
    }
}

void ConvertTelix(void)
{
    int i, n;

    Announce("Telix");
    n = TelixHdr.entries;
    if (n > MAXENTRY) {
        n = MAXENTRY;
        textattr(12);
        cprintf("NOTE: Only 100 records will be converted - tap any key to continue:");
        getch();
        cprintf("\n\r\n\r");
        textattr(7);
    }
    for (i = 0; i < n; i++) {
        if (fread(&Telix, sizeof(Telix), 1, InFile) != 1) {
            SysError("Error reading entry #%d in Telix file %s", i + 1, InName);
            Quit(31);
        }
        TelixEntry(i);
    }
    FillDirectory();
    textattr(15);
    cprintf("%3d record(s) read in successfully\n\r", n);
    cprintf("%3d record(s) actually processed\n\r", Processed);
}

char *TmParityName(char *params)
{
    switch (params[6]) {
        case 'N': return "NONE";
        case 'O': return "ODD";
        case 'E': return "EVEN";
        default: return "NONE";
    }
}

int TmParity(char *params)
{
    switch (params[6]) {
        case 'N': return 0;
        case 'O': return 1;
        case 'E': return 2;
        default: return 0;
    }
}

long TmBaud(char *params)
{
    char buf[7];
    char *p;
    long baud;

    setmem(buf, sizeof(buf), 0);
    strncpy(buf, params, 6);
    for (p = buf; *p && isspace(*p); p++)
        ;
    if (!*p)
        return 2400L;
    baud = atol(p);
    if (!baud)
        return 2400L;
    return baud;
}

long TmCalls(char *s)
{
    return atol(s);
}

int TmStopBits(char *params)
{
    switch (params[8]) {
        case '2': return 2;
        default: return 1;
    }
}

int TmDataBits(char *params)
{
    switch (params[7]) {
        case '7': return 7;
        default: return 8;
    }
}

char *TmDate(char *s)
{
    static char buf[9];

    setmem(buf, sizeof(buf), 0);
    strncpy(buf, s, 8);
    buf[2] = '/';
    buf[5] = '/';
    if (buf[0] == '.') buf[0] = ' ';
    if (buf[1] == '.') buf[1] = ' ';
    if (buf[3] == '.') buf[3] = ' ';
    if (buf[4] == '.') buf[4] = ' ';
    if (buf[6] == '.') buf[6] = ' ';
    if (buf[7] == '.') buf[7] = ' ';
    return buf;
}

int TmPort(char c)
{
    switch (c) {
        case '0': return 1;
        case '1': return 1;
        case '2': return 2;
        case '3': return 3;
        case '4': return 4;
        case '5': return 1;
        case '6': return 1;
        case '7': return 1;
        case '8': return 1;
        default: return 1;
    }
}

int TmEmpty(char *name)
{
    char buf[26];

    setmem(buf, sizeof(buf), 0);
    strncpy(buf, name, 25);
    Trim(buf);
    return strcmp(buf, "-") == 0;
}

void TmEntry(int i)
{
    if (!TmEmpty(Tm.name)) {
        Processed++;
        if (ViewOnly) {
            fprintf(stdout, "%3d ...    Name: %-25.25s           Phone: %-17.17s\n",
                    i + 1, Tm.name, Tm.phone);
            fprintf(stdout, "           Baud: %-6ld       Parity: %-6s   Total Calls: %u\n",
                    TmBaud(Tm.params), TmParityName(Tm.params), TmCalls(Tm.calls));
            fprintf(stdout, "      Data Bits: %d         Stop Bits: %-6d     Last Call: %s\n",
                    TmDataBits(Tm.params), TmStopBits(Tm.params), TmDate(Tm.lastcall));
            fprintf(stdout, "       COM Port: %d\n", TmPort(Tm.port));
            fprintf(stdout, "\n");
        }
        if (OutFile) {
            setmem(&Rip, sizeof(Rip), 0);
            strncpy(Rip.name, Tm.name, 24);
            strncpy(Rip.phone, Tm.phone, 17);
            Rip.port = TmPort(Tm.port);
            Rip.baud = TmBaud(Tm.params);
            Rip.databits = TmDataBits(Tm.params);
            Rip.stopbits = TmStopBits(Tm.params);
            Rip.parity = TmParity(Tm.params);
            Rip.calls = TmCalls(Tm.calls);
            Rip.lastcall = DosDate(TmDate(Tm.lastcall));
            if (Tm.type == 'C')
                Rip.inuse = 0;
            else
                Rip.inuse = 1;
            WriteRecord();
        }
    }
}

void ConvertTelemate(void)
{
    int i, n;

    Announce("Telemate");
    n = FileSize / (long)sizeof(TMREC);
    if (n > MAXENTRY) {
        n = MAXENTRY;
        textattr(12);
        cprintf("NOTE: Only 100 records will be converted - tap any key to continue:");
        getch();
        cprintf("\n\r\n\r");
        textattr(7);
    }
    for (i = 0; i < n; i++) {
        if (fread(&Tm, sizeof(Tm), 1, InFile) != 1) {
            SysError("Error reading entry #%d in Telemate file %s", i + 1, InName);
            Quit(31);
        }
        TmEntry(i);
    }
    FillDirectory();
    textattr(15);
    cprintf("%3d record(s) read in successfully\n\r", n);
    cprintf("%3d record(s) actually processed\n\r", Processed);
}

void Convert(void)
{
    OpenFiles();
    switch (FileType()) {
        case 1:
            ConvertTelix();
            break;
        case 2:
            ConvertTelemate();
            break;
        default:
            Error("File %s is not a Telix or Telemate directory file", InName);
            Quit(50);
    }
    CloseFiles();
}

int main(int argc, char *argv[])
{
    int i, j, len;

    if (argc < 2)
        Usage(10);
    for (i = 1; i < argc; i++) {
        if (argv[i][0] == '-' || argv[i][0] == '/') {
            len = strlen(argv[i]);
            for (j = 1; j < len; j++)
                switch (toupper(argv[i][j])) {
                    case 'V':
                        ViewOnly = 1;
                        break;
                    case '?':
                        Usage(11);
                        break;
                    default:
                        Usage(12);
                }
        }
        else if (!stricmp(argv[i], "?") || !stricmp(argv[i], "HELP") || !stricmp(argv[i], "FORMAT"))
            Usage(13);
        else if (!InName) {
            InName = argv[i];
            strupr(InName);
        }
        else if (!OutName) {
            OutName = argv[i];
            strupr(OutName);
        }
        else
            Usage(14);
    }
    if (ViewOnly && OutName)
        Usage(15);
    else if (!ViewOnly && !OutName)
        Usage(16);
    Banner();
    Convert();
    Quit(0);
    return 0;
}
