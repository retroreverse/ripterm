/* Send ASCII file. */

#include <stdio.h>

extern int LineDelay;
extern int CharacterDelay;
extern char BlankLineMode;
extern char far *MessageBuf;
extern int ViewLeft;
extern int ViewTop;
extern int ViewRight;
extern int ViewBottom;
extern int StatusVisible;
extern char AsciiTxtBlank[];
extern char AsciiTxtInvalidFilename[];
extern char AsciiTxtR[];
extern char AsciiTxtFileNotFound[];
extern char AsciiFmtErrorReadingLineLd[];
extern long AsciiLine;
extern int MaxY;
extern int MaxX;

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

void far LineNumber(void) {}
void far AsciiStatus(char far *path) {}
int far AsciiPoll(void) {}
void far AsciiDelay(int ticks) {}

void far SendAsciiFile(char far *path)
{
    int savedStatus;
    int len;
    FILE far *fp;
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
