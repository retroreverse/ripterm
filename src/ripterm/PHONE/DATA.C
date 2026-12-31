/* Dialing directory window. */

char SetPhoneRowData[10] = " %-42.42s ";  /* Referenced by SetPhoneRow */
unsigned char PhoneFlag = 0;  /* Shared by ClearRows and EraseEntries */
char PhoneTxtPhoneDirectoryNotO[25] = "Phone Directory not open";  /* Display text for NoDirectory */
char PhoneTxtYouMustSelectDirec[40] =  /* Display text for NoSelection */
    "You must select a Directory entry first";
char PhoneFmtD[3] = "%d";  /* Format template for FormatEntry */
int FormatEntryValue = 8224;  /* Referenced by FormatEntry */
char PhoneTxtBlank[3] = "  ";  /* Display text for FormatEntry */
char PhoneFmt3D2020S1515S6LdDCD[44] =  /* Format template for FormatEntry */
    "~%3d~.  %-20.20s %-15.15s %6ld %d%c%d COM%d";
char PhoneFmt3D2020SCalls3Ld2S2[55] =  /* Format template for FormatEntry */
    "~%3d~.  %-20.20s Calls=%-3ld %2s/%2s/%2s %-8.8s %-3.3s";
char PhoneFmt2D[4] = "%2d";  /* Format template for FormatEntry */
char PhoneFmt02D[5] = "%02d";  /* Format template for FormatEntry */
char PhoneTxtMod[4] = "MOD";  /* Display text for FormatEntry */
char PhoneTxtSer[4] = "SER";  /* Display text for FormatEntry */
char PhoneFmtEraseSselectedEntr[29] = "Erase the %sselected entr%s?";  /* Format template for EraseEntries */
char PhoneFmtD2[4] = "%d ";  /* Format template for EraseEntries */
char PhoneTxtY[2] = "y";  /* Display text for EraseEntries */
char PhoneTxtIes[4] = "ies";  /* Display text for EraseEntries */
char PhoneTxtAreYouAbsolutelySu[25] = "Are you absolutely sure?";  /* Display text for EraseEntries */
char PhoneFmtErasingDDialingDir[36] = "Erasing %d Dialing Directory entr%s";  /* Format template for EraseEntries */
char PhoneTxtOneMomentPlease[21] = "One Moment Please...";  /* Display text for EraseEntries */
char PhoneFmtCantSeekRecordD[25] = "Can't seek to Record #%d";  /* Format template for EraseEntries */
char PhoneFmtCouldNotReadEntryD[25] = "Could not read entry #%d";  /* Format template for EraseEntries */
char PhoneFmtCouldNotWriteEntry[26] = "Could not write entry #%d";  /* Format template for EraseEntries */
char PhoneTxtSelectWhichEntries[31] = "Select which entries (#, #-#)?";  /* Display text for MarkRange */
char PhoneTxtYouCannotMarkEntri[33] = "You cannot mark entries that way";  /* Display text for MarkRange */
char PhoneTxtEnterNumbersFrom11[26] = "Enter numbers from 1-100!";  /* Display text for MarkRange */
char PhoneTxtSelectWhichEntrySE[30] = "Select which entry(s) to edit";  /* Display text for EditEntries */
char PhoneTxtDialingDirectory[19] = "Dialing Directory";  /* Display text for PhoneBook */
