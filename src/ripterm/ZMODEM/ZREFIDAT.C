/* ZMODEM read file data. */

#pragma option -a-

typedef struct {
    char pad1[0x0a];
    int status;
    char pad2[0x5e];
    void (far *setFlow)(void far *port, int enable);
} PortRec;

typedef struct {
    char pad1[8];
    long blocks;
    long pos;
    char pad2[0x10];
    void far *buf;
    void far *fp;
    PortRec far *port;
    char pad3[4];
    int status;
    int count;
    char pad4[8];
    int totalErrs;
    int blockErrs;
    char pad5[0x17];
    int flowCtrl;
} ZState;

#pragma option -a.

extern char ZTxtReadfiledataReadin[];
extern char ZTxtReadfiledataErrorS[];
extern char ZTxtReadfiledataFatalE[];
extern char ZTxtReadfiledataMismat[];
extern char ZFmtNewByteCountLx[];
extern char ZFmtReadfiledataReadLd[];
extern char ZTxtSendingZack[];
extern char ZTxtZeofAtWrongPositio[];
extern char ZFmtReadfiledataFrameT[];
extern char ZTxtSendingNewFileOffs[];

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

void far ZSendPosition(ZState far *state, int type) {}
long far ZPosition(ZState far *state) {}

void far ZReadFileData(ZState far *state)
{
    int written;
    int savedStatus;
    long pos;
    int frame;
    int res;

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
                    case 0x6a:
                    case 0x6b:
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
