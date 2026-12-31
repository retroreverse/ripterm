/* Host file queries. */

char FilePresent[2] = "1";  /* Referenced by FileQuery */
char FileFound[3] = "1\r";  /* Referenced by FileQuery */
char FileSizeReply[7] = "1.%ld\r";  /* Referenced by FileQuery */
int FilePrefix = 11825;  /* Referenced by FileQuery */
char FileAbsent[3] = "0\r";  /* Referenced by FileQuery */
char FileTimeFormat[18] = "%m/%d/%y.%H:%M:%S";  /* Referenced by FileQuery */
char FileDateReply[10] = "1.%ld.%s\r";  /* Referenced by FileQuery */
char FileNoDate[23] = "1.0.00/00/00.00:00:00\r";  /* Referenced by FileQuery */
char FileNameReply[13] = "1.%s:%ld.%s\r";  /* Referenced by FileQuery */
char FileNoStamp[26] = "1.%s:0.00/00/00.00:00:00\r";  /* Referenced by FileQuery */
char FileMissing[2] = "0";  /* Referenced by FileQuery */
char FileNotFound[27] = "0.%s:0.00/00/00.00:00:00\r";  /* Referenced by FileQuery */
