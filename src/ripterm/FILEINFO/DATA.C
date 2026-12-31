/* Host file queries. */

char FilePresent[2] = "1";
char FileFound[3] = "1\r";
char FileSizeReply[7] = "1.%ld\r";
int FilePrefix = 11825;
char FileAbsent[3] = "0\r";
char FileTimeFormat[18] = "%m/%d/%y.%H:%M:%S";
char FileDateReply[10] = "1.%ld.%s\r";
char FileNoDate[23] = "1.0.00/00/00.00:00:00\r";
char FileNameReply[13] = "1.%s:%ld.%s\r";
char FileNoStamp[26] = "1.%s:0.00/00/00.00:00:00\r";
char FileMissing[2] = "0";
char FileNotFound[27] = "0.%s:0.00/00/00.00:00:00\r";
