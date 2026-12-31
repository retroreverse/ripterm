/* Help topics and links. */

#include "RIPTYPES.H"

extern char HelpTxtContents[11];
extern char HelpTxtCancel[11];
extern char HelpTxtBack[11];
char HelpBuf[4] = {0};
int LinkCount = 0;                          /* links on this page */
ButtonHead HelpContentsRect = BUTTON(101, -37, 0);  /* Contents */
char far *HelpContentsPtr = (char far *)&HelpTxtContents;
ButtonStyle HelpContentsStyle = LABEL(0, 0);
ButtonHead HelpCancelRect = BUTTON(274, -37, 0);    /* Cancel */
char far *HelpCancelPtr = (char far *)&HelpTxtCancel;
ButtonStyle HelpCancelStyle = LABEL(0, 0);
ButtonHead HelpBackRect = BUTTON(449, -37, 0);      /* Back */
char far *HelpBackPtr = (char far *)&HelpTxtBack;
ButtonStyle HelpBackStyle = LABEL(0, 0);
int TopicCount = 0;
int HelpLinks = 0;                          /* links on this page */
int HelpLinksSeg = 0;
char HelpTxtContents[11] = "C~O~NTENTS";
char HelpTxtCancel[11] = " ~C~ANCEL ";
char HelpTxtBack[11] = "  ~B~ACK  ";
char HelpTxtHelpKeywords[14] = "Help Keywords";
char HelpFmtCantViewHelpScreen[28] = "Can't view Help screen #%d!";
char HelpFmtItemDOutRange[22] = "Item #%d out of range";
char HelpFmtItemDDoesNotExist[24] = "Item #%d does not exist";
double HelpFrameValue = 1.4;
char LinkMark[2] = "~";
char LinkFormat[21] = "%d %d %d %d %d %d %d";
char HelpFmtCantOpenFileS[19] = "Can't open file %s";
char HelpTxtCantReadHelpFile[21] = "Can't read Help File";
char HelpFmtMessageDOutRange[25] = "Message #%d out of range";
char HelpFmtCantReadMessageD[23] = "Can't read Message #%d";
char HelpFmtCantReadIndexD[22] = "Can't read Index #%d";
