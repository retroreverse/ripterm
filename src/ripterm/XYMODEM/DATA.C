/* XMODEM and YMODEM block transfer. */

char ReceiveBatchBuf[66];
char XyTxtEndFileCleaningUp[25] = "End of file, cleaning up";
char XyTxtFileTransmissionCo[27] = "File transmission complete";
char XyTxtExceededMaximumErr[29] = "Exceeded maximum error count";
char XyTxtNone[7] = "<none>";
char XyFmtStrippedNameS[18] = "Stripped name: %s";
char XyFmtSCLdLo0[14] = "%s%c%ld %lo 0";
char XyFmtSendingBlockLd[18] = "Sending block %ld";
char XyTxtSendingYmodemTermi[33] = "Sending YMODEM termination block";
char XyTxtSendingYmodemStart[29] = "Sending YMODEM startup block";
char XyTxtErrorSendingChecks[23] = "Error sending checksum";
char XyTxtErrorSendingBlockN[27] = "Error sending block number";
char XyTxtErrorSendingFirstC[30] = "Error sending first character";
char XyTxtRemoteEndSentCance[28] = "Remote end sent cancel code";
char XyTxtFallingBackChecksu[30] = "Falling back to checksum mode";
char XyFmtLdLo[8] = "%ld %lo";
char XyFmtReadDByteBlockLd[23] = "Read %d b\171te block %ld";
char XyFmtDuplicateBlockLd[20] = "Duplicate block %ld";
char XyFmtBadBlockNumberWait[40] = "Bad block number waiting for number %ld";
char XyFmtBadCrcOnBlockNumbe[28] = "Bad CRC on block number %ld";
char XyFmtBadChecksumOnBlock[33] = "Bad checksum on block number %ld";
char XyFmtBadBlockNumbers02X[28] = "Bad block numbers %02x %02x";
