/* Product and color display. */

#include "RIPTYPES.H"

extern char AboutTxtOk[9];  /* Display text for ok */
extern char AboutTxtHelp[9];  /* Display text for help */
extern char AboutTxtBlack[6];  /* Display text for black */
extern char AboutTxtBlue[5];  /* Display text for blue */
extern char AboutTxtGreen[6];  /* Display text for green */
extern char AboutTxtCyan[5];  /* Display text for cyan */
extern char AboutTxtRed[4];  /* Display text for red */
extern char AboutTxtMagenta[8];  /* Display text for magenta */
extern char AboutTxtBrown[6];  /* Display text for brown */
extern char AboutTxtLtGray[8];  /* Display text for lt gray */
extern char AboutTxtDarkGray[10];  /* Display text for dark gray */
extern char AboutTxtLtBlue[8];  /* Display text for lt blue */
extern char AboutTxtLtGreen[9];  /* Display text for lt green */
extern char AboutTxtLtCyan[8];  /* Display text for lt cyan */
extern char AboutTxtLtRed[7];  /* Display text for lt red */
extern char AboutTxtLtMagenta[11];  /* Display text for lt magenta */
extern char AboutTxtYellow[7];  /* Display text for yellow */
extern char AboutTxtWhite[6];  /* Display text for white */
ButtonHead AboutOkRect = BUTTON(125, -39, 0);       /* OK */
char far *AboutOkPtr = (char far *)&AboutTxtOk;  /* About ok pointer */
LabelButton AboutCtrl = {  /* About ctrl */
    LABEL(0, 1), BUTTON(305, -39, 0)                /* Help */
};
char far *AboutHelpPtr = (char far *)&AboutTxtHelp;  /* About help pointer */
ButtonStyle AboutHelpStyle = LABEL(0, 0);  /* About help style */
char far *AboutBlackPtr = (char far *)&AboutTxtBlack;  /* Referenced by AboutPanel */
char far *AboutBluePtr = (char far *)&AboutTxtBlue;  /* About blue pointer */
char far *AboutGreenPtr = (char far *)&AboutTxtGreen;  /* About green pointer */
char far *AboutCyanPtr = (char far *)&AboutTxtCyan;  /* About cyan pointer */
char far *AboutRedPtr = (char far *)&AboutTxtRed;  /* Referenced by AboutBox */
char far *AboutMagentaPtr = (char far *)&AboutTxtMagenta;  /* About magenta pointer */
char far *AboutBrownPtr = (char far *)&AboutTxtBrown;  /* About brown pointer */
char far *AboutLtGrayPtr = (char far *)&AboutTxtLtGray;  /* About lt gray pointer */
char far *AboutDarkGrayPtr = (char far *)&AboutTxtDarkGray;  /* About dark gray pointer */
char far *AboutLtBluePtr = (char far *)&AboutTxtLtBlue;  /* About lt blue pointer */
char far *AboutLtGreenPtr = (char far *)&AboutTxtLtGreen;  /* About lt green pointer */
char far *AboutLtCyanPtr = (char far *)&AboutTxtLtCyan;  /* About lt cyan pointer */
char far *AboutLtRedPtr = (char far *)&AboutTxtLtRed;  /* About lt red pointer */
char far *AboutLtMagentaPtr = (char far *)&AboutTxtLtMagenta;  /* About lt magenta pointer */
char far *AboutYellowPtr = (char far *)&AboutTxtYellow;  /* About yellow pointer */
char far *AboutWhitePtr = (char far *)&AboutTxtWhite;  /* About white pointer */
char AboutTxtOk[9] = "  ~O~K  ";  /* Display text for ok */
char AboutTxtHelp[9] = " ~H~ELP ";  /* Display text for help */
char AboutTxtBlack[6] = "Black";  /* Display text for black */
char AboutTxtBlue[5] = "Blue";  /* Display text for blue */
char AboutTxtGreen[6] = "Green";  /* Display text for green */
char AboutTxtCyan[5] = "Cyan";  /* Display text for cyan */
char AboutTxtRed[4] = "Red";  /* Display text for red */
char AboutTxtMagenta[8] = "Magenta";  /* Display text for magenta */
char AboutTxtBrown[6] = "Brown";  /* Display text for brown */
char AboutTxtLtGray[8] = "Lt gray";  /* Display text for lt gray */
char AboutTxtDarkGray[10] = "Dark gray";  /* Display text for dark gray */
char AboutTxtLtBlue[8] = "Lt blue";  /* Display text for lt blue */
char AboutTxtLtGreen[9] = "Lt green";  /* Display text for lt green */
char AboutTxtLtCyan[8] = "Lt cyan";  /* Display text for lt cyan */
char AboutTxtLtRed[7] = "Lt red";  /* Display text for lt red */
char AboutTxtLtMagenta[11] = "Lt magenta";  /* Display text for lt magenta */
char AboutTxtYellow[7] = "Yellow";  /* Display text for yellow */
char AboutTxtWhite[6] = "White";  /* Display text for white */
char AboutTxtRipscripTmGraphica[43] =  /* Display text for AboutPanel */
    "A RIPscrip (tm) graphical terminal program";
char AboutPanelData[23] = "Copyright (c) 1992-93, ";  /* Referenced by AboutPanel */
char AboutTxtTelegrafixCommunic[32] = "TeleGrafix Communications, Inc.";  /* Display text for AboutPanel */
char AboutTxtAllRightsReserved[20] = "All Rights Reserved";  /* Display text for AboutPanel */
char AboutTxtRipscripGraphicsAl[51] =  /* Display text for AboutPanel */
    "RIPscrip graphics allow you to use online hosts in";
char AboutTxtAnEntirelyNewAndIn[49] =  /* Display text for AboutPanel */
    "an entirely new and innovative way: graphically!";
char AboutTxtMoreInformationOnR[62] =  /* Display text for AboutPanel */
    "For more information on RIPscrip graphical products, contact:";
char AboutTxt16458BolsaChica15[23] = "16458 Bolsa Chica, #15";  /* Display text for AboutPanel */
char AboutTxtHuntingtonBeachCa9[27] = "Huntington Beach, CA 92649";  /* Display text for AboutPanel */
char AboutTxtVoice7143792131[22] = "Voice: (714) 379-2131";  /* Display text for AboutPanel */
char AboutTxtFax7143792132[20] = "Fax: (714) 379-2132";  /* Display text for AboutPanel */
char AboutTxtBbs7143792133[20] = "BBS: (714) 379-2133";  /* Display text for AboutPanel */
char AboutTxtRiptermAndRipscrip[71] =  /* Display text for AboutPanel */
    "RIPterm and RIPscrip are trademarks of TeleGrafix Communications, In"
    "c.";
char AboutFmtBackSS[12] = "BACK: %s/%s";  /* Format template for AboutPanel */
char AboutFmtTextSS[12] = "TEXT: %s/%s";  /* Format template for AboutPanel */
char AboutTxtAboutBox[10] = "About Box";  /* Display text for AboutBox */
char AboutFmtSoftwareDateS[18] = "Software date: %s";  /* Format template for AboutBox */
char AboutTxtJul151993[12] = "Jul 15 1993";  /* Display text for AboutBox */
char AboutTxtRip[4] = "RIP";  /* Display text for AboutBox */
char AboutTxtTerm[5] = "term";  /* Display text for AboutBox */
char AboutFmtVS[4] = "v%s";  /* Format template for AboutBox */
char AboutTxtCrew[10] = " ~C~REW ";  /* Display text for AboutBox */
