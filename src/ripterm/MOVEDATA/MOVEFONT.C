/* Move font. */

extern char MovedataFmtS[];
extern char MovedataTxtText[];
extern char MovedataTxtColon[];
extern char MovedataTxtWrongLocationOnYo[];
extern char MovedataTxtCorrectlyItWillHa[];
extern char MovedataTxtSubDirectory[];
extern char MovedataTxtCopyingFile[];
extern char MovedataTxtDone[];
extern char MovedataTxtError[];
extern char MovedataTxtRiptermNotFullySe2[];
extern char MovedataTxtFonts[];
extern char MovedataFmtFontsS[];
extern long MovedataValue4;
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

int far MoveFont(char far *name)
{
    if (MovedataValue4 == 0) {
        clrscr();
        textcolor(7);
        cprintf(MovedataTxtRiptermNotFullySe2);
        cprintf(MovedataTxtWrongLocationOnYo);
        cprintf(MovedataTxtCorrectlyItWillHa);
        textcolor(14);
        cprintf(MovedataTxtFonts);
        textcolor(7);
        cprintf(MovedataTxtSubDirectory);
    }
    MovedataValue4++;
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
            if (CopyFile(name, Format(MovedataFmtFontsS, name))) {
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
