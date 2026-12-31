/* Move prompt. */

extern char MovedataTxtFilename[];
extern char MovedataFmtS[];
extern char MovePromptData[];
extern char MovedataTxtEnter[];
extern char MovedataTxtMoveFile[];
extern char MovedataTxtText2[];
extern char MovedataTxtMoveAllFiles[];
extern char MovedataTxtN[];
extern char MovedataTxtSkipFileOr[];
extern char MovedataTxtEsc[];
extern char MovePromptData2[];
extern int far cprintf();
extern int far textcolor();

void far MovePrompt(long data)
{
    textcolor(15);
    cprintf(MovedataTxtFilename);
    textcolor(13);
    cprintf(MovedataFmtS, data);
    textcolor(15);
    cprintf(MovePromptData);
    textcolor(15);
    cprintf(MovedataTxtEnter);
    textcolor(7);
    cprintf(MovedataTxtMoveFile);
    textcolor(15);
    cprintf(MovedataTxtText2);
    textcolor(7);
    cprintf(MovedataTxtMoveAllFiles);
    textcolor(15);
    cprintf(MovedataTxtN);
    textcolor(7);
    cprintf(MovedataTxtSkipFileOr);
    textcolor(15);
    cprintf(MovedataTxtEsc);
    textcolor(7);
    cprintf(MovePromptData2);
}
