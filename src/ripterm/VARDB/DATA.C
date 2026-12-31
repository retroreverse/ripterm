/* Persistent text variables. */

char GetVariableBuf[258];
extern char VardbLabel1[4];
extern char VardbTxtQuestion[9];
extern char VardbTxtData[5];
char far *VardbLabel1Ptr = (char far *)&VardbLabel1;
char far *VardbQuestionPtr = (char far *)&VardbTxtQuestion;
char far *VardbDataPtr = (char far *)&VardbTxtData;
char VardbBuf[4] = {0};
char far *VardbLabel1Ptr2 = (char far *)&VardbLabel1;
char VardbBuf2[4] = {0};
char VardbLabel1[4] = "name";
unsigned char PutVariableFlag = 0;
char VardbTxtQuestion[9] = "question";
char VardbTxtData[5] = "data";
char VardbTxtUnableInitializeDa[30] = "Unable to initialize database";
char VardbTxtRipterm[8] = "RIPTERM";
char VardbTxtCantRebuildIndexFi[25] = "Can't rebuild Index File";
char VardbTxtUnableRebuildIndex[29] = "Unable to rebuild Index File";
char VardbTxtCantCreateIndex[19] = "Can't create index";
char VardbTxtNoIndexHandle[16] = "No Index handle";
char VardbTxtCannotStoreStoring[40] =
    "Cannot store; storing in memory instead";
char VardbTxtDefineWhatTextVari[27] = "Define what text variable?";
char VardbTxtInvalidVariableNam[22] = "Invalid Variable Name";
char VardbFmtEnterInformationS[29] = "Enter the information for %s";
char VardbTxtStoreInfoDatabase[24] = "Store info in database?";
char VardbTxtInformation[12] = "Information";
char VardbFmtInformationSStored[22] = "Information %s stored";
char VardbTxtCantSaveDatabase[26] = "Can't to save to database";
char VardbFmt12S5050S[18] = "%12s - %-50.50s\n\r";
char VardbFmtErrorReadingDataba[37] = "ERROR READING DATABASE RECORD #%ld\n\r";
char VardbTxtText[23] = "====================\n\r";
char VardbTxtNoVariablesDefined[23] = "No variables defined\n\r";
char VardbFmtS[5] = "$%s$";
char VardbFmt12S6060S[18] = "%12s - %-60.60s\n\r";
