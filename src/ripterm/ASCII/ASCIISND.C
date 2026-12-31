/* Send ASCII file. */

#include <stdio.h>

extern int LineDelay;  /* Line delay shared across routines */
extern int CharacterDelay;  /* Character delay shared across routines */
extern char BlankLineMode;  /* Blank line mode shared across routines */
extern char far *MessageBuf;  /* Working buffer used by AboutPanel */
extern int ViewLeft;  /* View left shared across routines */
extern int ViewTop;  /* View top shared across routines */
extern int ViewRight;  /* View right shared across routines */
extern int ViewBottom;  /* View bottom shared across routines */
extern int StatusVisible;  /* Status visible shared across routines */
extern char AsciiTxtBlank[];  /* Display text for SendAsciiFile */
extern char AsciiTxtInvalidFilename[];  /* Display text for SendAsciiFile */
extern char AsciiTxtR[];  /* Display text for SendAsciiFile */
extern char AsciiTxtFileNotFound[];  /* Display text for SendAsciiFile */
extern char AsciiFmtErrorReadingLineLd[];  /* Format template for SendAsciiFile */
extern long AsciiLine;  /* Shared by SendAsciiFile and LineNumber */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */

int far bioskey(int cmd);
void far DrawStatus(void);
void far Trill(void);
void far ShowCaret(void);
void far SendChar(char ch);
int far CheckPath(char far *path);
int far EscapeKey(void);
void far ShowMouse(void);
void far HideMouse(void);
void far StripEol(char far *line);
void far Message(int help, char far *fmt, ...);
void far setviewport(int left, int top, int right, int bottom, int clip);
char far * far strcpy(char far *dst, const char far *src);
unsigned int far strlen(const char far *s);

/* Local call target for BCC. The object joiner resolves LineNumber in its own module. */
void far LineNumber(void) {}
/* Local call target for BCC. The object joiner resolves AsciiStatus in its own module. */
void far AsciiStatus(char far *path) {}
/* Local call target for BCC. The object joiner resolves AsciiPoll in its own module. */
int far AsciiPoll(void) {}
/* Local call target for BCC. The object joiner resolves AsciiDelay in its own module. */
void far AsciiDelay(int ticks) {}

/* Send ASCII file. Uses CheckPath and ShowMouse. */
void far SendAsciiFile(char far *path)
{
    int savedStatus;  /* Local copy of StatusVisible */
    int len;  /* Result from strlen */
    FILE far *fp;  /* Result from fopen */
    int idx;

    if (ViewBottom != MaxY || ViewTop != 0 || ViewLeft != 0 ||
        ViewRight != MaxX) {
        setviewport(ViewLeft = 0, ViewTop = 0, ViewRight = MaxX,
                    ViewBottom = MaxY, 1);
    }
    if (CheckPath(path)) {
        Message(-1, AsciiTxtInvalidFilename);
        return;
    }
    if ((fp = fopen(path, AsciiTxtR)) == 0) {
        Message(-1, AsciiTxtFileNotFound);
        return;
    }
    AsciiLine = 0;
    savedStatus = StatusVisible;
    StatusVisible = 1;
    HideMouse();
    DrawStatus();
    AsciiStatus(path);
    ShowCaret();
    while (!feof(fp)) {
        if (EscapeKey())
            break;
        if (bioskey(1)) {
            bioskey(0);
            continue;
        }
        if (fgets(MessageBuf, 4000, fp) == 0) {
            if (!feof(fp))
                Message(-1, AsciiFmtErrorReadingLineLd, AsciiLine);
            break;
        }
        StripEol(MessageBuf);
        if (!BlankLineMode && MessageBuf == 0)
            strcpy(MessageBuf, AsciiTxtBlank);
        len = strlen(MessageBuf);
        for (idx = 0; idx < len; idx++) {
            SendChar(MessageBuf[idx]);
            if (CharacterDelay > 0)
                AsciiDelay(CharacterDelay);
            while (AsciiPoll())
                ;
        }
        if (LineDelay != 0)
            AsciiDelay(LineDelay);
        SendChar('\r');
        AsciiLine++;
        while (AsciiPoll())
            ;
        LineNumber();
    }
    Trill();
    ShowMouse();
    fclose(fp);
    StatusVisible = savedStatus;
    HideMouse();
    DrawStatus();
    ShowMouse();
}
