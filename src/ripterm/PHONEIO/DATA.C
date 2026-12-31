/* Phone files and printed listings. */

char PhoneioData[28] = "That is not a valid filename";  /* Used by CopyEntries and LoadDirectory */
unsigned char CopyEntriesFlag = 0;  /* Referenced by CopyEntries */
char PhoneioTxtW[2] = "w";  /* Display text for OpenListing */
char PhoneioFmtCannotOpenSOutput[26] = "Cannot open %s for output";  /* Format template for OpenListing */
char PhoneioTxtErrorWritingFile[22] = "Error writing to file";  /* Display text for ListingChar */
char PhoneioFmtD[3] = "%d";  /* Format template for PrintEntry */
int PrintEntryValue = 8224;  /* Referenced by PrintEntry */
char PhoneioTxtBlank[3] = "  ";  /* Display text for PrintEntry */
char PhoneioFmt2020S2020S6LdDCDD4[58] =  /* Format template for PrintEntry */
    "%-20.20s %-20.20s %6ld %d%c%d %d %4ld %s/%s/%s %c %-8.8s\n";
char PhoneioFmt2D[4] = "%2d";  /* Format template for PrintEntry */
char PhoneioFmt02D[5] = "%02d";  /* Format template for PrintEntry */
char PhoneioFmtHostName2424STelep[187] =  /* Format template for PrintEntry */
    "  Host Name: %-24.24s\nTelephone #: %-24.24s\nBaud Rate: %ld\n  Data"
    " Bits: %d\n     Parity: %c\n  Stop Bits: %d\n   COM Port: %d\n    Ho"
    "stDIR: %-13.13s\nConnections: %ld\n  Last Call: %s/%s/%s\n\n\n";
char PhoneioTxtPrintFileOrPrinter[32] = "Print to a File or the Printer?";  /* Display text for PrintDirectory */
char PhoneioTxtFile[10] = " ~F~ILE! ";  /* Display text for PrintDirectory */
char PhoneioTxtPrinter[12] = " ~P~RINTER ";  /* Display text for PrintDirectory */
char PhoneioTxtPrintWhatFile[20] = "Print to what file?";  /* Display text for PrintDirectory */
char PhoneioTxtPrintTableDetailed[35] = "Print in Table of Detailed format?";  /* Display text for PrintDirectory */
char PhoneioTxtDetail[10] = "~D~ETAIL ";  /* Display text for PrintDirectory */
char PhoneioTxtTable[11] = " ~T~ABLE! ";  /* Display text for PrintDirectory */
char PrintDirectoryData[16] = "%s Dialing Direc";  /* Referenced by PrintDirectory */
char PhoneioFmtToryEntrS[12] = "tory entr%s";  /* Format template for LoadClipboard */
char PhoneioTxtPrinting[9] = "Printing";  /* Display text for PrintDirectory */
char PhoneioTxtSaving[7] = "Saving";  /* Display text for PrintDirectory */
char PhoneioTxtY[2] = "y";  /* Display text for CopyEntries */
char PhoneioTxtIes[4] = "ies";  /* Display text for CopyEntries */
char PhoneioTxtOneMomentPlease[21] = "One Moment Please...";  /* Display text for CopyEntries */
char PhoneioTxtBaudComComLastMod[30] = "Baud COM COM       Last  Mod\n";  /* Display text for PrintDirectory */
char PhoneioTxtHostNameHostPhoneN[79] =  /* Display text for PrintDirectory */
    "Host Name            Host Phone Number     Rate Vals # Calls  Call  "
    " ? Direc.\n";
char PhoneioTxtEnterTextSearch[26] = "Enter text to search for:";  /* Display text for FindEntry */
char PhoneioTxtSearching[19] = "Searching for \"%s\"";  /* Display text for FindEntry */
char PhoneioTxtTextNotFound[16] = "Text Not Found!";  /* Display text for FindEntry */
char PhoneioFmtOverwriteFile8S[22] = "Overwrite file %-.8s?";  /* Format template for Overwrite */
char PhoneioTxtR[2] = "r";  /* Display text for MergeDirectory */
char PhoneioFmtMergeDirectorySOrO[39] =  /* Format template for MergeDirectory */
    "Merge with Directory %s, or Overwrite?";
char PhoneioTxtMerge[14] = "   ~M~ERGE   ";  /* Display text for MergeDirectory */
char PhoneioTxtOverwrite[14] = " ~O~VERWRITE ";  /* Display text for MergeDirectory */
char PhoneioFmtOverwriteFile12S[23] = "Overwrite file %-.12s?";  /* Format template for MergeDirectory */
char PhoneioFmtCantSeekSRecordD[25] = "Can't seek %s record #%d";  /* Format template for ReadDirectory */
char PhoneioFmtErrorReadingRecord[36] = "Error reading record #%d in file %s";  /* Format template for ReadDirectory */
char PhoneioFmtCopyDEntrSWhatDire[39] =  /* Format template for CopyEntries */
    "Copy %d entr%s to what Directory file?";
char PhoneioTxtCopyEntireDirector[36] = "Copy entire Directory to what file?";  /* Display text for CopyEntries */
char PhoneioTxtText[3] = ".\\";  /* Display text for CopyEntries */
char PhoneioTxtPho[5] = ".PHO";  /* Display text for CopyEntries */
char PhoneioTxtMergeBothDirectory[28] = "Merge both Directory files?";  /* Display text for CopyEntries */
char PhoneioFmtCantOpenFileS[19] = "Can't open file %s";  /* Format template for CopyEntries */
char PhoneioFmtSingSdirectoryStoF[31] = "%sing %sDirectory %sto file %s";  /* Format template for CopyEntries */
char PhoneioTxtCopy[5] = "Copy";  /* Display text for CopyEntries */
char PhoneioTxtMerg[5] = "Merg";  /* Display text for CopyEntries */
char PhoneioFmtD2[4] = "%d ";  /* Format template for CopyEntries */
char PhoneioFmtEntrS[8] = "entr%s ";  /* Format template for CopyEntries */
char PhoneioFmtErrorWritingSEntry[27] = "Error writing %s entry #%d";  /* Format template for CopyEntries */
char PhoneioFmtInsufficientSpaceS[46] =  /* Format template for CopyEntries */
    "Insufficient space in %s for %d extra entries";
char PhoneioFmtCannotUpdateSRecor[28] = "Cannot update %s record #%d";  /* Format template for CopyEntries */
char PhoneioTxtMergingComplete[18] = "Merging Complete!";  /* Display text for CopyEntries */
char PhoneioTxtLoadWhichDirectory[22] = "Load which Directory?";  /* Display text for LoadDirectory */
char PhoneioTxtRb[3] = "rb";  /* Display text for LoadDirectory */
char PhoneioFmtSDoesNotExist[19] = "%s does not exist!";  /* Format template for LoadDirectory */
char PhoneioFmtFileSIsntDirectory[27] = "File %s isn't a Directory!";  /* Format template for LoadDirectory */
char PhoneioTxtRiptermPho[12] = "RIPTERM.PHO";  /* Display text for LoadDirectory */
char PhoneioFmtInvalidDirectoryD[25] = "Invalid Directory # (%d)";  /* Format template for ReadPhone */
char PhoneioFmtCantSeekDirectoryD[28] = "Can't Seek to Directory #%d";  /* Format template for ReadPhone */
char PhoneioFmtErrorReadingDirect[28] = "Error reading Directory #%d";  /* Format template for ReadPhone */
char PhoneioFmtInvalidDirectoryD2[22] = "Invalid Directory #%d";  /* Format template for WritePhone */
char PhoneioFmtCannotSeekDirector[29] = "Cannot Seek to Directory #%d";  /* Format template for WritePhone */
char PhoneioFmtErrorWritingDirect[28] = "Error writing Directory #%d";  /* Format template for WritePhone */
char PhoneioFmtDialingDirectoryS[24] = "Dialing Directory: ~%s~";  /* Format template for OpenDirectory */
