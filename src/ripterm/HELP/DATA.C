/* Help topics and links. */

#include "RIPTYPES.H"

extern char HelpTxtContents[11];  /* Display text for contents */
extern char HelpTxtCancel[11];  /* Display text for cancel */
extern char HelpTxtBack[11];  /* Display text for back */
char HelpBuf[4] = {0};  /* Used by UpdateHelp and ShowHelp */
int LinkCount = 0;                          /* links on this page */
ButtonHead HelpContentsRect = BUTTON(101, -37, 0);  /* Contents */
char far *HelpContentsPtr = (char far *)&HelpTxtContents;  /* Help contents pointer */
ButtonStyle HelpContentsStyle = LABEL(0, 0);  /* Help contents style */
ButtonHead HelpCancelRect = BUTTON(274, -37, 0);    /* Cancel */
char far *HelpCancelPtr = (char far *)&HelpTxtCancel;  /* Help cancel pointer */
ButtonStyle HelpCancelStyle = LABEL(0, 0);  /* Help cancel style */
ButtonHead HelpBackRect = BUTTON(449, -37, 0);      /* Back */
char far *HelpBackPtr = (char far *)&HelpTxtBack;  /* Help back pointer */
ButtonStyle HelpBackStyle = LABEL(0, 0);  /* Help back style */
int TopicCount = 0;  /* Used by ClearTopics and FindTopic */
int HelpLinks = 0;                          /* links on this page */
int HelpLinksSeg = 0;  /* Help links seg */
char HelpTxtContents[11] = "C~O~NTENTS";  /* Display text for contents */
char HelpTxtCancel[11] = " ~C~ANCEL ";  /* Display text for cancel */
char HelpTxtBack[11] = "  ~B~ACK  ";  /* Display text for back */
char HelpTxtHelpKeywords[14] = "Help Keywords";  /* Display text for ShowHelp */
char HelpFmtCantViewHelpScreen[28] = "Can't view Help screen #%d!";  /* Format template for ShowHelp */
char HelpFmtItemDOutRange[22] = "Item #%d out of range";  /* Format template for ShowHelp */
char HelpFmtItemDDoesNotExist[24] = "Item #%d does not exist";  /* Format template for ShowHelp */
double HelpFrameValue = 1.4;  /* Referenced by HelpFrame */
char LinkMark[2] = "~";  /* Referenced by HelpLine */
char LinkFormat[21] = "%d %d %d %d %d %d %d";  /* Referenced by HelpLine */
char HelpFmtCantOpenFileS[19] = "Can't open file %s";  /* Format template for OpenHelp */
char HelpTxtCantReadHelpFile[21] = "Can't read Help File";  /* Display text for OpenHelp */
char HelpFmtMessageDOutRange[25] = "Message #%d out of range";  /* Format template for ReadHelp */
char HelpFmtCantReadMessageD[23] = "Can't read Message #%d";  /* Format template for ReadHelp */
char HelpFmtCantReadIndexD[22] = "Can't read Index #%d";  /* Format template for ReadHelp */
