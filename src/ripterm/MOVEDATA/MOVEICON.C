/* Move icon. */

extern char MovedataFmtS[];
extern char MovedataTxtText[];
extern char MovedataTxtColon[];
extern char MovedataTxtRiptermNotFullySe[];
extern char MovedataTxtWrongLocationOnYo[];
extern char MovedataTxtCorrectlyItWillHa[];
extern char MovedataTxtIcons[];
extern char MovedataTxtSubDirectory[];
extern char MovedataTxtCopyingFile[];
extern char MovedataFmtIconsS[];
extern char MovedataTxtDone[];
extern char MovedataTxtError[];
extern long MovedataValue3;
extern int MovedataValue;
extern int KeyCode;

int far bioskey(int cmd);
void far clrscr(void);
int far cprintf(const char far *fmt, ...);
char far * far Format(const char far *fmt, ...);
int far unlink(const char far *path);
void far textcolor(int color);
int far toupper(int ch);

int far CopyFile(char far *src, char far *dst) {}
void far MovePrompt(char far *name) {}

int far MoveIcon(char far *name)
{
    if (MovedataValue3 == 0) {
        clrscr();
        textcolor(7);
        cprintf(MovedataTxtRiptermNotFullySe);
        cprintf(MovedataTxtWrongLocationOnYo);
        cprintf(MovedataTxtCorrectlyItWillHa);
        textcolor(14);
        cprintf(MovedataTxtIcons);
        textcolor(7);
        cprintf(MovedataTxtSubDirectory);
    }
    MovedataValue3++;
    for (;;) {
        if (MovedataValue == 0) {
            MovePrompt(name);
            while (!bioskey(1))
                ;
            KeyCode = bioskey(0) & 0xff;
            cprintf(MovedataTxtText);
        } else {
            KeyCode = 'A';
        }
        switch (toupper(KeyCode)) {
        case 27:
            cprintf(MovedataTxtText);
            return 0;
        case 'A':
            MovedataValue = 1;
        case 13:
            textcolor(7);
            cprintf(MovedataTxtCopyingFile);
            textcolor(14);
            cprintf(MovedataFmtS, name);
            textcolor(7);
            cprintf(MovedataTxtColon);
            if (CopyFile(name, Format(MovedataFmtIconsS, name))) {
                unlink(name);
                textcolor(7);
                cprintf(MovedataTxtDone);
            } else {
                textcolor(12);
                cprintf(MovedataTxtError);
                textcolor(7);
            }
        case 'N':
            return 1;
        }
    }
}
