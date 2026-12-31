/* Move prompt. */

extern char MovedataTxtFilename[];  /* Display text for MovePrompt */
extern char MovedataFmtS[];  /* Format template for MoveFont */
extern char MovePromptData[];  /* Referenced by MovePrompt */
extern char MovedataTxtEnter[];  /* Display text for MovePrompt */
extern char MovedataTxtMoveFile[];  /* Display text for MovePrompt */
extern char MovedataTxtText2[];  /* Display text for MovePrompt */
extern char MovedataTxtMoveAllFiles[];  /* Display text for MovePrompt */
extern char MovedataTxtN[];  /* Display text for MovePrompt */
extern char MovedataTxtSkipFileOr[];  /* Display text for MovePrompt */
extern char MovedataTxtEsc[];  /* Display text for MovePrompt */
extern char MovePromptData2[];  /* Referenced by MovePrompt */
extern int far cprintf();
extern int far textcolor();

/* Move prompt. Calls textcolor and cprintf. */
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
