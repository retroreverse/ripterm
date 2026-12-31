/* Button and status images. */

extern char ResourceTxtStatUp[8];  /* Display text for ReadResources */
extern char ResourceTxtStatDwn[9];  /* Display text for ReadResources */
extern char ResourceTxtStatPgu[9];  /* Display text for ReadResources */
extern char ResourceTxtStatPgd[9];  /* Display text for ReadResources */
extern char ResourceTxtStatHom[9];  /* Display text for ReadResources */
extern char ResourceTxtStatEnd[9];  /* Display text for ReadResources */
extern char ResourceTxtStatExt[9];  /* Display text for ReadResources */
extern char ResourceTxtStatPrt[9];  /* Display text for ReadResources */
extern char ResourceTxtStatAgn[9];  /* Display text for ReadResources */
extern char ResourceTxtStatSch[9];  /* Display text for ReadResources */
extern char ResourceTxtStatWrt[9];  /* Display text for ReadResources */
extern char ResourceTxtStatSav[9];  /* Display text for ReadResources */
extern char ResourceTxtStatHlp[9];  /* Display text for ReadResources */
extern char ResourceTxtStatScl[9];  /* Display text for ReadResources */
char far *ResourceStatUpPtr = (char far *)&ResourceTxtStatUp;  /* Referenced by LoadResource */
int LoadResourceValue = 310;  /* Referenced by LoadResource */
char LoadResourceBuf[4] = {0};  /* Referenced by LoadResource */
char far *ResourceStatDwnPtr = (char far *)&ResourceTxtStatDwn;  /* Resource stat dwn pointer */
int ResourceTable[3] = {  /* Resource table */
    310,310,0};
char far *ResourceStatPguPtr = (char far *)&ResourceTxtStatPgu;  /* Resource stat pgu pointer */
int ResourceTable2[3] = {  /* Resource table 2 */
    310,620,0};
char far *ResourceStatPgdPtr = (char far *)&ResourceTxtStatPgd;  /* Resource stat pgd pointer */
int ResourceTable3[3] = {  /* Resource table 3 */
    310,930,0};
char far *ResourceStatHomPtr = (char far *)&ResourceTxtStatHom;  /* Resource stat hom pointer */
int ResourceTable4[3] = {  /* Resource table 4 */
    310,1240,0};
char far *ResourceStatEndPtr = (char far *)&ResourceTxtStatEnd;  /* Resource stat end pointer */
int ResourceTable5[3] = {  /* Resource table 5 */
    310,1550,0};
char far *ResourceStatExtPtr = (char far *)&ResourceTxtStatExt;  /* Resource stat ext pointer */
int ResourceTable6[3] = {  /* Resource table 6 */
    614,1860,0};
char far *ResourceStatPrtPtr = (char far *)&ResourceTxtStatPrt;  /* Resource stat prt pointer */
int ResourceTable7[3] = {  /* Resource table 7 */
    614,2474,0};
char far *ResourceStatAgnPtr = (char far *)&ResourceTxtStatAgn;  /* Resource stat agn pointer */
int ResourceTable8[3] = {  /* Resource table 8 */
    614,3088,0};
char far *ResourceStatSchPtr = (char far *)&ResourceTxtStatSch;  /* Resource stat sch pointer */
int ResourceTable9[3] = {  /* Resource table 9 */
    614,3702,0};
char far *ResourceStatWrtPtr = (char far *)&ResourceTxtStatWrt;  /* Resource stat wrt pointer */
int ResourceTable10[3] = {  /* Resource table 10 */
    614,4316,0};
char far *ResourceStatSavPtr = (char far *)&ResourceTxtStatSav;  /* Resource stat sav pointer */
int ResourceTable11[3] = {  /* Resource table 11 */
    614,4930,0};
char far *ResourceStatHlpPtr = (char far *)&ResourceTxtStatHlp;  /* Resource stat hlp pointer */
int ResourceTable12[3] = {  /* Resource table 12 */
    614,5544,0};
char far *ResourceStatSclPtr = (char far *)&ResourceTxtStatScl;  /* Resource stat scl pointer */
int ResourceTable13[3] = {  /* Resource table 13 */
    918,6158,0};
char ResourceTxtStatUp[8] = "STAT_UP";  /* Display text for ReadResources */
char ResourceTxtStatDwn[9] = "STAT_DWN";  /* Display text for ReadResources */
char ResourceTxtStatPgu[9] = "STAT_PGU";  /* Display text for ReadResources */
char ResourceTxtStatPgd[9] = "STAT_PGD";  /* Display text for ReadResources */
char ResourceTxtStatHom[9] = "STAT_HOM";  /* Display text for ReadResources */
char ResourceTxtStatEnd[9] = "STAT_END";  /* Display text for ReadResources */
char ResourceTxtStatExt[9] = "STAT_EXT";  /* Display text for ReadResources */
char ResourceTxtStatPrt[9] = "STAT_PRT";  /* Display text for ReadResources */
char ResourceTxtStatAgn[9] = "STAT_AGN";  /* Display text for ReadResources */
char ResourceTxtStatSch[9] = "STAT_SCH";  /* Display text for ReadResources */
char ResourceTxtStatWrt[9] = "STAT_WRT";  /* Display text for ReadResources */
char ResourceTxtStatSav[9] = "STAT_SAV";  /* Display text for ReadResources */
char ResourceTxtStatHlp[9] = "STAT_HLP";  /* Display text for ReadResources */
char ResourceTxtStatScl[9] = "STAT_SCL";  /* Display text for ReadResources */
char ResourceFmtResourceSNotFound[23] = "Resource %s not found\n";  /* Format template for LoadResource */
char ResourceTxtInsufficientMemor[21] = "Insufficient Memory\n";  /* Display text for LoadResource */
char ResourceFmtErrorSeekingSReso[29] = "Error seeking to %s resource";  /* Format template for LoadResource */
char ResourceTxtInvalidFileFormat[20] = "Invalid file format";  /* Display text for LoadResource */
char ResourceFmtErrorReadingResou[26] = "Error reading resource %s";  /* Format template for LoadResource */
char ResourceTxtRiptermRes[12] = "RIPTERM.RES";  /* Display text for ReadResources */
char ResourceFmtCannotOpenFileS[20] = "Cannot open file %s";  /* Format template for ReadResources */
char ResourceTxtResources[10] = "Resources";  /* Display text for ReadResources */
