/* XMODEM and YMODEM block transfer. */

char ReceiveBatchBuf[66];  /* Referenced by ReceiveBatch */
char XyTxtEndFileCleaningUp[25] = "End of file, cleaning up";  /* Display text for ReceiveBlocks */
char XyTxtFileTransmissionCo[27] = "File transmission complete";  /* Display text for SendBlocks */
char XyTxtExceededMaximumErr[29] = "Exceeded maximum error count";  /* Display text for SendBlocks */
char XyTxtNone[7] = "<none>";  /* Display text for SendBatch */
char XyFmtStrippedNameS[18] = "Stripped name: %s";  /* Format template for ReceiveBatch */
char XyFmtSCLdLo0[14] = "%s%c%ld %lo 0";  /* Format template for SendBatch */
char XyFmtSendingBlockLd[18] = "Sending block %ld";  /* Format template for SendBlock */
char XyTxtSendingYmodemTermi[33] = "Sending YMODEM termination block";  /* Display text for SendBlock */
char XyTxtSendingYmodemStart[29] = "Sending YMODEM startup block";  /* Display text for SendBlock */
char XyTxtErrorSendingChecks[23] = "Error sending checksum";  /* Display text for SendCheck */
char XyTxtErrorSendingBlockN[27] = "Error sending block number";  /* Display text for SendBlockNo */
char XyTxtErrorSendingFirstC[30] = "Error sending first character";  /* Display text for SendBlockType */
char XyTxtRemoteEndSentCance[28] = "Remote end sent cancel code";  /* Display text for AwaitStart */
char XyTxtFallingBackChecksu[30] = "Falling back to checksum mode";  /* Display text for AwaitStart */
char XyFmtLdLo[8] = "%ld %lo";  /* Format template for ReceiveBatch */
char XyFmtReadDByteBlockLd[23] = "Read %d b\171te block %ld";  /* Format template for ReceiveBlock */
char XyFmtDuplicateBlockLd[20] = "Duplicate block %ld";  /* Format template for CheckBlockNo */
char XyFmtBadBlockNumberWait[40] = "Bad block number waiting for number %ld";  /* Format template for CheckBlockNo */
char XyFmtBadCrcOnBlockNumbe[28] = "Bad CRC on block number %ld";  /* Format template for CheckBlock */
char XyFmtBadChecksumOnBlock[33] = "Bad checksum on block number %ld";  /* Format template for CheckBlock */
char XyFmtBadBlockNumbers02X[28] = "Bad block numbers %02x %02x";  /* Format template for ReadBlockNo */
