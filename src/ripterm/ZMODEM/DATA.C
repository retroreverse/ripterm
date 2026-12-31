/* ZMODEM frames and file transfer. */

char ZHeader[5] = {0};  /* Used by ZCloseLink and ZGetFileName */
char ZTxtOpenlinkErrorSendi[32] = "OpenLink: Error sending ZRQINIT";  /* Display text for ZOpenLink */
char ZTxtOpenlinkGotZrinit[21] = "OpenLink: Got ZRINIT";  /* Display text for ZOpenLink */
char ZFmtOpenlinkGotDInstea[35] = "OpenLink: got %d instead of ZRINIT";  /* Format template for ZOpenLink */
char ZTxtSendfileSendingFil[34] = "SendFile: sending filename & size";  /* Display text for ZFileInfo */
char ZFmtStrippedFilenameS[22] = "Stripped filename: %s";  /* Format template for ZFileInfo */
char ZFmtSCLdLo0[14] = "%s%c%ld %lo 0";  /* Format template for ZFileInfo */
char ZTxtErrorSendingZfinFr[25] = "Error sending ZFIN frame";  /* Display text for ZCloseLink */
char ZFmtCloselinkGotDInste[34] = "CloseLink: got %d instead of ZFIN";  /* Format template for ZCloseLink */
char ZTxtBackchannelBacktal[32] = "BackChannel: backtalk ZCAN/ZPAD";  /* Display text for ZBackChannel */
char ZTxtBackchannelExceede[36] = "BackChannel: exceeded garbage count";  /* Display text for ZBackChannel */
char ZTxtBackchannelGarbage[30] = "BackChannel: garbage detected";  /* Display text for ZBackChannel */
char ZFmtSenddataframeSendi[28] = "SendDataFrame: sending @%ld";  /* Format template for ZSendFrame */
char ZTxtSendingCrc32[20] = "Sending with CRC-32";  /* Display text for ZSendFile */
typedef struct {
    unsigned char flags[4];  /* Option bits */
    char end;  /* End */
} ZOptions;

ZOptions ZSendFileData2 = { {0, 0, 0, 3}, 0 };  /* resume interrupted file */
char ZTxtSendfileReceivedZs[33] = "SendFile: received a ZSKIP frame";  /* Display text for ZSendFile */
char ZFmtSendfileReadFrameT[29] = "SendFile: read frame type %d";  /* Format template for ZSendFile */
char ZFmtSendfiledataZrposL[33] = "SendFileData: ZRPOS location %ld";  /* Format template for ZSendFileData */
char ZTxtSendfileReceivedAn[32] = "SendFile: received an ACK frame";  /* Display text for ZSendFileData */
char ZFmtSendfileFrameTypeD[24] = "SendFile: frame type %d";  /* Format template for ZSendFileData */
char ZTxtNone[7] = "<none>";  /* Display text for ZSend */
char ZTxtGetfilenameSending[27] = "GetFileName: sending RINIT";  /* Display text for ZGetFileName */
ZOptions ZGetFileNameData = {               /* full duplex, CRC-32 */
    {0, 0, 0, 39}, 0
};
char ZTxtGetfilenameErrorSe[33] = "GetFileName: Error sending RINIT";  /* Display text for ZGetFileName */
char ZTxtGetfilenameGoodZsi[25] = "GetFileName: good ZSINIT";  /* Display text for ZGetFileName */
char ZTxtGetfilenameZsinitB[33] = "GetFileName: ZSINIT + bad packet";  /* Display text for ZGetFileName */
char ZFmtGetfilenameFrameTy[27] = "GetFileName: frame_type=%d";  /* Format template for ZGetFileName */
char ZTxtReadfiledataReadin[27] = "ReadFileData: reading name";  /* Display text for ZReadFileData */
char ZTxtReadfiledataErrorS[34] = "ReadFileData: Error sending ZRPOS";  /* Display text for ZReadFileData */
char ZTxtReadfiledataFatalE[36] = "ReadFileData: Fatal error on header";  /* Display text for ZReadFileData */
char ZTxtReadfiledataMismat[33] = "ReadFileData: Mismatch in rx_pos";  /* Display text for ZReadFileData */
char ZFmtNewByteCountLx[20] = "NEW B\131TE COUNT: %lx";  /* Format template for ZReadFileData */
char ZFmtReadfiledataReadLd[24] = "ReadFileData: read @%ld";  /* Format template for ZReadFileData */
char ZTxtSendingZack[15] = "Sending a ZACK";  /* Display text for ZReadFileData */
char ZTxtZeofAtWrongPositio[23] = "ZEOF at wrong position";  /* Display text for ZReadFileData */
char ZFmtReadfiledataFrameT[28] = "ReadFileData: frame_type=%d";  /* Format template for ZReadFileData */
char ZTxtSendingNewFileOffs[29] = "Sending a new file offset!!!";  /* Display text for ZReadFileData */
char ZFmtStrippedFilenameS2[21] = "Stripped filename %s";  /* Format template for ZReceive */
char ZFmtLdLo[8] = "%ld %lo";  /* Format template for ZReceive */
char ZTxtGetpadExceededGarb[31] = "GetPad: Exceeded garbage count";  /* Display text for ZGetPad */
char ZReadHeaderData[29] = "ReadFrameHeader: Header Type ";  /* Referenced by ZReadHeader */
char ZFmtC[3] = "%c";  /* Format template for ZPutHex */
char ZFmtReadframeheaderHea[34] = "ReadFrameHeader: Header Type <%d>";  /* Format template for ZReadHeader */
char ZFmtReadframeheaderFra[31] = "ReadFrameHeader: Frame type %d";  /* Format template for ZReadHeader */
char ZTxtGetpadTimeoutOnZpa[24] = "GetPad: timeout on ZPAD";  /* Display text for ZGetPad */
char ZTxtGetpadRemoteEndSen[30] = "GetPad: Remote end sent 5-CAN";  /* Display text for ZGetPad */
char ZTxtGetpadIncomingGarb[25] = "GetPad: incoming garbage";  /* Display text for ZGetPad */
char ZFmtGetheadertypeError[29] = "GetHeaderType: error char %d";  /* Format template for ZHeaderType */
char ZTxtReadhexframeheader[35] = "ReadHexFrameHeaderData: bad CRC-16";  /* Display text for ZHexHeader */
char ZTxtReadbinaryheaderda[33] = "ReadBinaryHeaderData: bad CRC-16";  /* Display text for ZBinHeader */
char ZTxtReadbinaryheaderda2[33] = "ReadBinaryHeaderData: bad CRC-32";  /* Display text for ZLongHeader */
char ZFmt02X[5] = "%02x";  /* Format template for ZPutHex */
char ZFmt04X[7] = "%04x\r\n";  /* Format template for ZPutHex */
char ZTxtErrorSendingEncode[32] = "Error sending encoded character";  /* Display text for ZPutData */
char ZTxtErrorSendingZdle[19] = "Error sending ZDLE";  /* Display text for ZPutData */
char ZTxtErrorSendingTermin[25] = "Error sending terminator";  /* Display text for ZPutData */
char ZTxtErrorSendingCrc32[21] = "Error sending CRC-32";  /* Display text for ZPutData */
char ZTxtErrorSendingCrc16[21] = "Error sending CRC-16";  /* Display text for ZPutData */
char ZTxtReadbyteRemoteEndS[32] = "ReadByte: Remote end sent 5-CAN";  /* Display text for ZReadChar */
char ZTxtReadcrc32BadCrc32[22] = "ReadCrc32: bad CRC-32";  /* Display text for ZReadCrc32 */
char ZTxtReadcrc32GoodCrc32[24] = "ReadCrc32:  good CRC-32";  /* Display text for ZReadCrc32 */
