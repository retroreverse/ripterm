/* Button and status images. */

extern char ResourceTxtStatUp[8];
extern char ResourceTxtStatDwn[9];
extern char ResourceTxtStatPgu[9];
extern char ResourceTxtStatPgd[9];
extern char ResourceTxtStatHom[9];
extern char ResourceTxtStatEnd[9];
extern char ResourceTxtStatExt[9];
extern char ResourceTxtStatPrt[9];
extern char ResourceTxtStatAgn[9];
extern char ResourceTxtStatSch[9];
extern char ResourceTxtStatWrt[9];
extern char ResourceTxtStatSav[9];
extern char ResourceTxtStatHlp[9];
extern char ResourceTxtStatScl[9];
char far *ResourceStatUpPtr = (char far *)&ResourceTxtStatUp;
int LoadResourceValue = 310;
char LoadResourceBuf[4] = {0};
char far *ResourceStatDwnPtr = (char far *)&ResourceTxtStatDwn;
int ResourceTable[3] = {
    310,310,0};
char far *ResourceStatPguPtr = (char far *)&ResourceTxtStatPgu;
int ResourceTable2[3] = {
    310,620,0};
char far *ResourceStatPgdPtr = (char far *)&ResourceTxtStatPgd;
int ResourceTable3[3] = {
    310,930,0};
char far *ResourceStatHomPtr = (char far *)&ResourceTxtStatHom;
int ResourceTable4[3] = {
    310,1240,0};
char far *ResourceStatEndPtr = (char far *)&ResourceTxtStatEnd;
int ResourceTable5[3] = {
    310,1550,0};
char far *ResourceStatExtPtr = (char far *)&ResourceTxtStatExt;
int ResourceTable6[3] = {
    614,1860,0};
char far *ResourceStatPrtPtr = (char far *)&ResourceTxtStatPrt;
int ResourceTable7[3] = {
    614,2474,0};
char far *ResourceStatAgnPtr = (char far *)&ResourceTxtStatAgn;
int ResourceTable8[3] = {
    614,3088,0};
char far *ResourceStatSchPtr = (char far *)&ResourceTxtStatSch;
int ResourceTable9[3] = {
    614,3702,0};
char far *ResourceStatWrtPtr = (char far *)&ResourceTxtStatWrt;
int ResourceTable10[3] = {
    614,4316,0};
char far *ResourceStatSavPtr = (char far *)&ResourceTxtStatSav;
int ResourceTable11[3] = {
    614,4930,0};
char far *ResourceStatHlpPtr = (char far *)&ResourceTxtStatHlp;
int ResourceTable12[3] = {
    614,5544,0};
char far *ResourceStatSclPtr = (char far *)&ResourceTxtStatScl;
int ResourceTable13[3] = {
    918,6158,0};
char ResourceTxtStatUp[8] = "STAT_UP";
char ResourceTxtStatDwn[9] = "STAT_DWN";
char ResourceTxtStatPgu[9] = "STAT_PGU";
char ResourceTxtStatPgd[9] = "STAT_PGD";
char ResourceTxtStatHom[9] = "STAT_HOM";
char ResourceTxtStatEnd[9] = "STAT_END";
char ResourceTxtStatExt[9] = "STAT_EXT";
char ResourceTxtStatPrt[9] = "STAT_PRT";
char ResourceTxtStatAgn[9] = "STAT_AGN";
char ResourceTxtStatSch[9] = "STAT_SCH";
char ResourceTxtStatWrt[9] = "STAT_WRT";
char ResourceTxtStatSav[9] = "STAT_SAV";
char ResourceTxtStatHlp[9] = "STAT_HLP";
char ResourceTxtStatScl[9] = "STAT_SCL";
char ResourceFmtResourceSNotFound[23] = "Resource %s not found\n";
char ResourceTxtInsufficientMemor[21] = "Insufficient Memory\n";
char ResourceFmtErrorSeekingSReso[29] = "Error seeking to %s resource";
char ResourceTxtInvalidFileFormat[20] = "Invalid file format";
char ResourceFmtErrorReadingResou[26] = "Error reading resource %s";
char ResourceTxtRiptermRes[12] = "RIPTERM.RES";
char ResourceFmtCannotOpenFileS[20] = "Cannot open file %s";
char ResourceTxtResources[10] = "Resources";
