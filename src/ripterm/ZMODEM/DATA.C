/* ZMODEM frames and file transfer. */

char ZHeader[5] = {0};
char ZTxtOpenlinkErrorSendi[32] = "OpenLink: Error sending ZRQINIT";
char ZTxtOpenlinkGotZrinit[21] = "OpenLink: Got ZRINIT";
char ZFmtOpenlinkGotDInstea[35] = "OpenLink: got %d instead of ZRINIT";
char ZTxtSendfileSendingFil[34] = "SendFile: sending filename & size";
char ZFmtStrippedFilenameS[22] = "Stripped filename: %s";
char ZFmtSCLdLo0[14] = "%s%c%ld %lo 0";
char ZTxtErrorSendingZfinFr[25] = "Error sending ZFIN frame";
char ZFmtCloselinkGotDInste[34] = "CloseLink: got %d instead of ZFIN";
char ZTxtBackchannelBacktal[32] = "BackChannel: backtalk ZCAN/ZPAD";
char ZTxtBackchannelExceede[36] = "BackChannel: exceeded garbage count";
char ZTxtBackchannelGarbage[30] = "BackChannel: garbage detected";
char ZFmtSenddataframeSendi[28] = "SendDataFrame: sending @%ld";
char ZTxtSendingCrc32[20] = "Sending with CRC-32";
typedef struct {
    unsigned char flags[4];
    char end;
} ZOptions;

ZOptions ZSendFileData2 = { {0, 0, 0, 3}, 0 };  /* resume interrupted file */
char ZTxtSendfileReceivedZs[33] = "SendFile: received a ZSKIP frame";
char ZFmtSendfileReadFrameT[29] = "SendFile: read frame type %d";
char ZFmtSendfiledataZrposL[33] = "SendFileData: ZRPOS location %ld";
char ZTxtSendfileReceivedAn[32] = "SendFile: received an ACK frame";
char ZFmtSendfileFrameTypeD[24] = "SendFile: frame type %d";
char ZTxtNone[7] = "<none>";
char ZTxtGetfilenameSending[27] = "GetFileName: sending RINIT";
ZOptions ZGetFileNameData = {               /* full duplex, CRC-32 */
    {0, 0, 0, 0x27}, 0
};
char ZTxtGetfilenameErrorSe[33] = "GetFileName: Error sending RINIT";
char ZTxtGetfilenameGoodZsi[25] = "GetFileName: good ZSINIT";
char ZTxtGetfilenameZsinitB[33] = "GetFileName: ZSINIT + bad packet";
char ZFmtGetfilenameFrameTy[27] = "GetFileName: frame_type=%d";
char ZTxtReadfiledataReadin[27] = "ReadFileData: reading name";
char ZTxtReadfiledataErrorS[34] = "ReadFileData: Error sending ZRPOS";
char ZTxtReadfiledataFatalE[36] = "ReadFileData: Fatal error on header";
char ZTxtReadfiledataMismat[33] = "ReadFileData: Mismatch in rx_pos";
char ZFmtNewByteCountLx[20] = "NEW B\131TE COUNT: %lx";
char ZFmtReadfiledataReadLd[24] = "ReadFileData: read @%ld";
char ZTxtSendingZack[15] = "Sending a ZACK";
char ZTxtZeofAtWrongPositio[23] = "ZEOF at wrong position";
char ZFmtReadfiledataFrameT[28] = "ReadFileData: frame_type=%d";
char ZTxtSendingNewFileOffs[29] = "Sending a new file offset!!!";
char ZFmtStrippedFilenameS2[21] = "Stripped filename %s";
char ZFmtLdLo[8] = "%ld %lo";
char ZTxtGetpadExceededGarb[31] = "GetPad: Exceeded garbage count";
char ZReadHeaderData[29] = "ReadFrameHeader: Header Type ";
char ZFmtC[3] = "%c";
char ZFmtReadframeheaderHea[34] = "ReadFrameHeader: Header Type <%d>";
char ZFmtReadframeheaderFra[31] = "ReadFrameHeader: Frame type %d";
char ZTxtGetpadTimeoutOnZpa[24] = "GetPad: timeout on ZPAD";
char ZTxtGetpadRemoteEndSen[30] = "GetPad: Remote end sent 5-CAN";
char ZTxtGetpadIncomingGarb[25] = "GetPad: incoming garbage";
char ZFmtGetheadertypeError[29] = "GetHeaderType: error char %d";
char ZTxtReadhexframeheader[35] = "ReadHexFrameHeaderData: bad CRC-16";
char ZTxtReadbinaryheaderda[33] = "ReadBinaryHeaderData: bad CRC-16";
char ZTxtReadbinaryheaderda2[33] = "ReadBinaryHeaderData: bad CRC-32";
char ZFmt02X[5] = "%02x";
char ZFmt04X[7] = "%04x\r\n";
char ZTxtErrorSendingEncode[32] = "Error sending encoded character";
char ZTxtErrorSendingZdle[19] = "Error sending ZDLE";
char ZTxtErrorSendingTermin[25] = "Error sending terminator";
char ZTxtErrorSendingCrc32[21] = "Error sending CRC-32";
char ZTxtErrorSendingCrc16[21] = "Error sending CRC-16";
char ZTxtReadbyteRemoteEndS[32] = "ReadByte: Remote end sent 5-CAN";
char ZTxtReadcrc32BadCrc32[22] = "ReadCrc32: bad CRC-32";
char ZTxtReadcrc32GoodCrc32[24] = "ReadCrc32:  good CRC-32";
