/* ZMODEM read file data. */

#pragma option -a-

typedef struct {
    char pad1[10];  /* Layout padding */
    int status;  /* Operation status */
    char pad2[94];  /* Layout padding */
    void (far *setFlow)(void far *port, int enable);  /* Set flow callback */
} PortRec;

typedef struct {
    char pad1[8];  /* Layout padding */
    long blocks;  /* Blocks */
    long pos;  /* Current position */
    char pad2[16];  /* Layout padding */
    void far *buf;  /* Working buffer */
    void far *fp;  /* Open stream */
    PortRec far *port;  /* Port reference */
    char pad3[4];  /* Layout padding */
    int status;  /* Operation status */
    int count;  /* Element count */
    char pad4[8];  /* Layout padding */
    int totalErrs;  /* Total errs */
    int blockErrs;  /* Block errs */
    char pad5[23];  /* Layout padding */
    int flowCtrl;  /* Flow ctrl */
} ZState;

#pragma option -a.

extern char ZTxtReadfiledataReadin[];  /* Display text for ZReadFileData */
extern char ZTxtReadfiledataErrorS[];  /* Display text for ZReadFileData */
extern char ZTxtReadfiledataFatalE[];  /* Display text for ZReadFileData */
extern char ZTxtReadfiledataMismat[];  /* Display text for ZReadFileData */
extern char ZFmtNewByteCountLx[];  /* Format template for ZReadFileData */
extern char ZFmtReadfiledataReadLd[];  /* Format template for ZReadFileData */
extern char ZTxtSendingZack[];  /* Display text for ZReadFileData */
extern char ZTxtZeofAtWrongPositio[];  /* Display text for ZReadFileData */
extern char ZFmtReadfiledataFrameT[];  /* Format template for ZReadFileData */
extern char ZTxtSendingNewFileOffs[];  /* Display text for ZReadFileData */

void far XferLog(ZState far *state, char far *fmt, ...);
void far EndXfer(ZState far *state);
int far AbortXfer(ZState far *state);
void far FlushInput(PortRec far *port);
void far WaitMillis(PortRec far *port, long ms);
int far fseek(void far *fp, long offset, int origin);
unsigned int far fwrite(void far *ptr, unsigned int size, unsigned int n,
                        void far *fp);
int far ZReadHeader(ZState far *state, int mode);
int far ZReadData(ZState far *state);

/* Local call target for BCC. The object joiner resolves ZSendPosition in its own module. */
void far ZSendPosition(ZState far *state, int type) {}
/* Local call target for BCC. The object joiner resolves ZPosition in its own module. */
long far ZPosition(ZState far *state) {}

/* Handle the ZMODEM read file data step. Uses XferLog and FlushInput. */
void far ZReadFileData(ZState far *state)
{
    int written;  /* Result from fwrite */
    int savedStatus;  /* Saved status */
    long pos;  /* Result from ZPosition */
    int frame;  /* Result from ZReadHeader */
    int res;  /* Result from ZReadData */

    res = 0;
    savedStatus = 0;
    XferLog(state, ZTxtReadfiledataReadin);
    ZSendPosition(state, 9);
    if (state->status < 0) {
        XferLog(state, ZTxtReadfiledataErrorS);
        return;
    }
    for (;;) {
        if (AbortXfer(state))
            return;
        frame = ZReadHeader(state, 1);
        if (state->status < 0) {
            XferLog(state, ZTxtReadfiledataFatalE);
            return;
        }
        if (frame == 10) {
            pos = ZPosition(state);
            if (state->pos != pos) {
                XferLog(state, ZTxtReadfiledataMismat);
                ZSendPosition(state, 9);
                continue;
            }
            if (state->flowCtrl) {
                savedStatus = state->port->status;
                state->port->setFlow(state->port, 1);
                WaitMillis(state->port, 70L);
            }
            XferLog(state, ZFmtNewByteCountLx, state->pos);
            fseek(state->fp, state->pos, 0);
            if (state->flowCtrl) {
                state->port->setFlow(state->port, 0);
                if (state->port->status == -24 || state->port->status == 0)
                    state->port->status = savedStatus;
            }
            do {
                if (AbortXfer(state))
                    return;
                res = ZReadData(state);
                if (state->status < 0)
                    return;
                if (res >= 0) {
                    state->blocks++;
                    state->blockErrs = 0;
                    if (state->flowCtrl) {
                        savedStatus = state->port->status;
                        state->port->setFlow(state->port, 1);
                        WaitMillis(state->port, 70L);
                    }
                    written = fwrite(state->buf, state->count, 1, state->fp);
                    if (state->flowCtrl) {
                        state->port->setFlow(state->port, 0);
                        if (state->port->status == -24 ||
                            state->port->status == 0)
                            state->port->status = savedStatus;
                    }
                    if (state->count != 0 && written != 1) {
                        state->status = -607;
                        EndXfer(state);
                        return;
                    }
                    XferLog(state, ZFmtReadfiledataReadLd, state->pos);
                    state->pos += state->count;
                    switch (res) {
                    case 106:
                    case 107:
                        XferLog(state, ZTxtSendingZack);
                        ZSendPosition(state, 3);
                        break;
                    }
                }
            } while (res == 0x69 || res == 0x6a);
        } else if (frame == 11) {
            if (ZPosition(state) != state->pos) {
                XferLog(state, ZTxtZeofAtWrongPositio);
            } else {
                XferLog(state, ZFmtReadfiledataFrameT, frame);
                return;
            }
        } else {
            XferLog(state, ZFmtReadfiledataFrameT, frame);
            res = -1;
        }
        if (res < 0 && (frame == 10 || frame == 11)) {
            state->totalErrs++;
            if (++state->blockErrs >= 10) {
                state->status = -610;
                return;
            }
            FlushInput(state->port);
            ZSendPosition(state, 9);
            XferLog(state, ZTxtSendingNewFileOffs);
        }
    }
}
