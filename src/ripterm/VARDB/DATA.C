/* Persistent text variables. */

char GetVariableBuf[258];  /* Referenced by GetVariable */
extern char VardbLabel1[4];  /* Referenced by OpenVariables */
extern char VardbTxtQuestion[9];  /* Display text for question */
extern char VardbTxtData[5];  /* Display text for data */
char far *VardbLabel1Ptr = (char far *)&VardbLabel1;  /* Referenced by OpenVariables */
char far *VardbQuestionPtr = (char far *)&VardbTxtQuestion;  /* Vardb question pointer */
char far *VardbDataPtr = (char far *)&VardbTxtData;  /* Vardb data pointer */
char VardbBuf[4] = {0};  /* Vardb buffer */
char far *VardbLabel1Ptr2 = (char far *)&VardbLabel1;  /* Referenced by OpenVariables */
char VardbBuf2[4] = {0};  /* Vardb buffer 2 */
char VardbLabel1[4] = "name";  /* Referenced by OpenVariables */
unsigned char PutVariableFlag = 0;  /* Referenced by PutVariable */
char VardbTxtQuestion[9] = "question";  /* Display text for question */
char VardbTxtData[5] = "data";  /* Display text for data */
char VardbTxtUnableInitializeDa[30] = "Unable to initialize database";  /* Display text for OpenVariables */
char VardbTxtRipterm[8] = "RIPTERM";  /* Display text for OpenVariables */
char VardbTxtCantRebuildIndexFi[25] = "Can't rebuild Index File";  /* Display text for OpenVariables */
char VardbTxtUnableRebuildIndex[29] = "Unable to rebuild Index File";  /* Display text for OpenVariables */
char VardbTxtCantCreateIndex[19] = "Can't create index";  /* Display text for OpenVariables */
char VardbTxtNoIndexHandle[16] = "No Index handle";  /* Display text for OpenVariables */
char VardbTxtCannotStoreStoring[40] =  /* Display text for PutVariable */
    "Cannot store; storing in memory instead";
char VardbTxtDefineWhatTextVari[27] = "Define what text variable?";  /* Display text for DefineVariable */
char VardbTxtInvalidVariableNam[22] = "Invalid Variable Name";  /* Display text for DefineVariable */
char VardbFmtEnterInformationS[29] = "Enter the information for %s";  /* Format template for DefineVariable */
char VardbTxtStoreInfoDatabase[24] = "Store info in database?";  /* Display text for DefineVariable */
char VardbTxtInformation[12] = "Information";  /* Display text for DefineVariable */
char VardbFmtInformationSStored[22] = "Information %s stored";  /* Format template for DefineVariable */
char VardbTxtCantSaveDatabase[26] = "Can't to save to database";  /* Display text for DefineVariable */
char VardbFmt12S5050S[18] = "%12s - %-50.50s\n\r";  /* Format template for ListVariables */
char VardbFmtErrorReadingDataba[37] = "ERROR READING DATABASE RECORD #%ld\n\r";  /* Format template for ListVariables */
char VardbTxtText[23] = "====================\n\r";  /* Display text for ListVariables */
char VardbTxtNoVariablesDefined[23] = "No variables defined\n\r";  /* Display text for ListVariables */
char VardbFmtS[5] = "$%s$";  /* Format template for ShowVariables */
char VardbFmt12S6060S[18] = "%12s - %-60.60s\n\r";  /* Format template for ShowVariables */
