/* Move icon. */

extern char MovedataFmtS[];  /* Format template for MoveFont */
extern char MovedataTxtText[];  /* Display text for MoveFonts */
extern char MovedataTxtColon[];  /* Display text for MoveFont */
extern char MovedataTxtRiptermNotFullySe[];  /* Display text for MoveIcon */
extern char MovedataTxtWrongLocationOnYo[];  /* Display text for MoveFont */
extern char MovedataTxtCorrectlyItWillHa[];  /* Display text for MoveFont */
extern char MovedataTxtIcons[];  /* Display text for MoveIcon */
extern char MovedataTxtSubDirectory[];  /* Display text for MoveFont */
extern char MovedataTxtCopyingFile[];  /* Display text for MoveFont */
extern char MovedataFmtIconsS[];  /* Format template for MoveIcon */
extern char MovedataTxtDone[];  /* Display text for MoveFont */
extern char MovedataTxtError[];  /* Display text for MoveFont */
extern long MovedataValue3;  /* Shared by MoveIcons and MoveIcon */
extern int MovedataValue;  /* Movedata value shared across routines */
extern int KeyCode;  /* Key code shared across routines */

int far bioskey(int cmd);
void far clrscr(void);
int far cprintf(const char far *fmt, ...);
char far * far Format(const char far *fmt, ...);
int far unlink(const char far *path);
void far textcolor(int color);
int far toupper(int ch);

/* Local call target for BCC. The object joiner resolves CopyFile in its own module. */
int far CopyFile(char far *src, char far *dst) {}
/* Local call target for BCC. The object joiner resolves MovePrompt in its own module. */
void far MovePrompt(char far *name) {}

/* Move icon. Uses MovePrompt and Format. */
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
