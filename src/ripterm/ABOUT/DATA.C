/* Product and color display. */

#include "RIPTYPES.H"

extern char AboutTxtOk[9];
extern char AboutTxtHelp[9];
extern char AboutTxtBlack[6];
extern char AboutTxtBlue[5];
extern char AboutTxtGreen[6];
extern char AboutTxtCyan[5];
extern char AboutTxtRed[4];
extern char AboutTxtMagenta[8];
extern char AboutTxtBrown[6];
extern char AboutTxtLtGray[8];
extern char AboutTxtDarkGray[10];
extern char AboutTxtLtBlue[8];
extern char AboutTxtLtGreen[9];
extern char AboutTxtLtCyan[8];
extern char AboutTxtLtRed[7];
extern char AboutTxtLtMagenta[11];
extern char AboutTxtYellow[7];
extern char AboutTxtWhite[6];
ButtonHead AboutOkRect = BUTTON(125, -39, 0);       /* OK */
char far *AboutOkPtr = (char far *)&AboutTxtOk;
LabelButton AboutCtrl = {
    LABEL(0, 1), BUTTON(305, -39, 0)                /* Help */
};
char far *AboutHelpPtr = (char far *)&AboutTxtHelp;
ButtonStyle AboutHelpStyle = LABEL(0, 0);
char far *AboutBlackPtr = (char far *)&AboutTxtBlack;
char far *AboutBluePtr = (char far *)&AboutTxtBlue;
char far *AboutGreenPtr = (char far *)&AboutTxtGreen;
char far *AboutCyanPtr = (char far *)&AboutTxtCyan;
char far *AboutRedPtr = (char far *)&AboutTxtRed;
char far *AboutMagentaPtr = (char far *)&AboutTxtMagenta;
char far *AboutBrownPtr = (char far *)&AboutTxtBrown;
char far *AboutLtGrayPtr = (char far *)&AboutTxtLtGray;
char far *AboutDarkGrayPtr = (char far *)&AboutTxtDarkGray;
char far *AboutLtBluePtr = (char far *)&AboutTxtLtBlue;
char far *AboutLtGreenPtr = (char far *)&AboutTxtLtGreen;
char far *AboutLtCyanPtr = (char far *)&AboutTxtLtCyan;
char far *AboutLtRedPtr = (char far *)&AboutTxtLtRed;
char far *AboutLtMagentaPtr = (char far *)&AboutTxtLtMagenta;
char far *AboutYellowPtr = (char far *)&AboutTxtYellow;
char far *AboutWhitePtr = (char far *)&AboutTxtWhite;
char AboutTxtOk[9] = "  ~O~K  ";
char AboutTxtHelp[9] = " ~H~ELP ";
char AboutTxtBlack[6] = "Black";
char AboutTxtBlue[5] = "Blue";
char AboutTxtGreen[6] = "Green";
char AboutTxtCyan[5] = "Cyan";
char AboutTxtRed[4] = "Red";
char AboutTxtMagenta[8] = "Magenta";
char AboutTxtBrown[6] = "Brown";
char AboutTxtLtGray[8] = "Lt gray";
char AboutTxtDarkGray[10] = "Dark gray";
char AboutTxtLtBlue[8] = "Lt blue";
char AboutTxtLtGreen[9] = "Lt green";
char AboutTxtLtCyan[8] = "Lt cyan";
char AboutTxtLtRed[7] = "Lt red";
char AboutTxtLtMagenta[11] = "Lt magenta";
char AboutTxtYellow[7] = "Yellow";
char AboutTxtWhite[6] = "White";
char AboutTxtRipscripTmGraphica[43] =
    "A RIPscrip (tm) graphical terminal program";
char AboutPanelData[23] = "Copyright (c) 1992-93, ";
char AboutTxtTelegrafixCommunic[32] = "TeleGrafix Communications, Inc.";
char AboutTxtAllRightsReserved[20] = "All Rights Reserved";
char AboutTxtRipscripGraphicsAl[51] =
    "RIPscrip graphics allow you to use online hosts in";
char AboutTxtAnEntirelyNewAndIn[49] =
    "an entirely new and innovative way: graphically!";
char AboutTxtMoreInformationOnR[62] =
    "For more information on RIPscrip graphical products, contact:";
char AboutTxt16458BolsaChica15[23] = "16458 Bolsa Chica, #15";
char AboutTxtHuntingtonBeachCa9[27] = "Huntington Beach, CA 92649";
char AboutTxtVoice7143792131[22] = "Voice: (714) 379-2131";
char AboutTxtFax7143792132[20] = "Fax: (714) 379-2132";
char AboutTxtBbs7143792133[20] = "BBS: (714) 379-2133";
char AboutTxtRiptermAndRipscrip[71] =
    "RIPterm and RIPscrip are trademarks of TeleGrafix Communications, In"
    "c.";
char AboutFmtBackSS[12] = "BACK: %s/%s";
char AboutFmtTextSS[12] = "TEXT: %s/%s";
char AboutTxtAboutBox[10] = "About Box";
char AboutFmtSoftwareDateS[18] = "Software date: %s";
char AboutTxtJul151993[12] = "Jul 15 1993";
char AboutTxtRip[4] = "RIP";
char AboutTxtTerm[5] = "term";
char AboutFmtVS[4] = "v%s";
char AboutTxtCrew[10] = " ~C~REW ";
