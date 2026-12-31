/* Copy or merge selected entries into another dialing directory. */

extern unsigned HostBuffer, HostBufSeg;  /* Used together in CopyEntries */
extern int PhoneioValue;  /* Shared by CopyEntries and ReadDirectory */
extern char PhoneioData[];  /* Phoneio data shared across routines */
extern char CopyEntriesFlag[];  /* Referenced by CopyEntries */
extern char PhoneioTxtY[];  /* Display text for CopyEntries */
extern char PhoneioTxtIes[];  /* Display text for CopyEntries */
extern char PhoneioTxtOneMomentPlease[];  /* Display text for CopyEntries */
extern char PhoneioFmtCopyDEntrSWhatDire[];  /* Format template for CopyEntries */
extern char PhoneioTxtCopyEntireDirector[];  /* Display text for CopyEntries */
extern char PhoneioTxtText[];  /* Display text for CopyEntries */
extern char PhoneioTxtPho[];  /* Display text for CopyEntries */
extern char PhoneioTxtMergeBothDirectory[];  /* Display text for CopyEntries */
extern char PhoneioFmtCantOpenFileS[];  /* Format template for CopyEntries */
extern char PhoneioFmtSingSdirectoryStoF[];  /* Format template for CopyEntries */
extern char PhoneioTxtCopy[];  /* Display text for CopyEntries */
extern char PhoneioTxtMerg[];  /* Display text for CopyEntries */
extern char PhoneioFmtD2[];  /* Format template for CopyEntries */
extern char PhoneioFmtEntrS[];  /* Format template for CopyEntries */
extern char PhoneioFmtErrorWritingSEntry[];  /* Format template for CopyEntries */
extern char PhoneioFmtInsufficientSpaceS[];  /* Format template for CopyEntries */
extern char PhoneioFmtCannotUpdateSRecor[];  /* Format template for CopyEntries */
extern char PhoneioTxtMergingComplete[];  /* Display text for CopyEntries */
extern char PhoneEntry[];  /* Phone entry shared across routines */
extern int far close();
extern int far open();
extern int far sleep();
extern int far sprintf();
extern int far strupr();
extern int far CheckPath();
extern int far DefaultExt();
extern long far StripDir();
extern int far YesNo();
extern int far TrimRight();
extern int far TrimLeft();
extern long far Format();
extern int far write();
extern int far Message();
extern int far Prompt();
extern long far Notice();
extern int far CloseWindow();
extern int far ClearEntry();
extern int far CountMarked();
extern int far MarkedEntry();
extern int far ReadEntry();

/* Local call target for BCC. The object joiner resolves MergeDirectory in its own module. */
int far MergeDirectory() {}
/* Local call target for BCC. The object joiner resolves EntryUsed in its own module. */
int far EntryUsed() {}
/* Local call target for BCC. The object joiner resolves ReadDirectory in its own module. */
int far ReadDirectory() {}

/* Copy or merge selected entries into another dialing directory. Called by PhoneBook. */
void far CopyEntries(long directory)
{
    int choice, handle, i;  /* Result from MergeDirectory, Result from open */
    long window;  /* Result from Notice */
    int marked;  /* Result from CountMarked */
    int create;  /* Create */
    char path[66];  /* Passed to strupr */

    if (directory)
        ;
    path[0] = 0;
    marked = CountMarked();
    if (marked) {
        sprintf(HostBuffer, HostBufSeg, PhoneioFmtCopyDEntrSWhatDire, marked,
                (marked == 1 ? PhoneioTxtY : PhoneioTxtIes));
    } else {
        sprintf(HostBuffer, HostBufSeg, PhoneioTxtCopyEntireDirector);
    }
    if (Prompt(50, 40, path, 60, HostBuffer, HostBufSeg, 532)) {
        strupr(path);
        TrimLeft(path);
        TrimRight(path);
        DefaultExt(path, PhoneioTxtText, PhoneioTxtPho);
        if (CheckPath(path)) {
            Message(-1, PhoneioData);
        } else {
            if ((choice = MergeDirectory(path))) {
                if (choice == 1) {
                    create = 1;
                } else {
                    choice =
                        YesNo(75, 50, PhoneioTxtMergeBothDirectory, 1, -1);
                    if (choice < 1) {
                        return;
                    }
                    create = 0;
                }
                choice = -32508;
                if (create) {
                    choice |= 512;
                }
                if ((handle = open(path, choice, 384)) == -1) {
                    Message(-1, PhoneioFmtCantOpenFileS, StripDir(path));
                } else {
                    sprintf(HostBuffer, HostBufSeg,
                            PhoneioFmtSingSdirectoryStoF,
                            (create ? PhoneioTxtCopy : PhoneioTxtMerg),
                            (marked ? Format(PhoneioFmtD2, marked)
                                    : CopyEntriesFlag),
                            (marked ? Format(PhoneioFmtEntrS,
                                             (marked == 1 ? PhoneioTxtY
                                                          : PhoneioTxtIes))
                                    : CopyEntriesFlag),
                            StripDir(path));
                    window = Notice(0, 7, 0, 1, 60, 60, HostBuffer, HostBufSeg,
                                    PhoneioTxtOneMomentPlease);
                    if (create) {
                        if (marked) {
                            i = 0;
                            while (i < marked) {
                                choice = MarkedEntry(i);
                                if (!(ReadEntry(choice, PhoneEntry))) {
                                    close(handle);
                                    CloseWindow(window);
                                    return;
                                }
                                if ((write(handle, PhoneEntry, 100)) == -1) {
                                    close(handle);
                                    CloseWindow(window);
                                    Message(-1, PhoneioFmtErrorWritingSEntry,
                                            path, i);
                                    return;
                                }
                                i++;
                            }
                            ClearEntry();
                            i = 0;
                            while ((100 - marked) > i) {
                                if ((write(handle, PhoneEntry, 100)) == -1) {
                                    close(handle);
                                    CloseWindow(window);
                                    Message(-1, PhoneioFmtErrorWritingSEntry,
                                            path, i + marked);
                                    return;
                                }
                                i++;
                            }
                        } else {
                            i = 0;
                            do {
                                if (!(ReadEntry(i, PhoneEntry))) {
                                    close(handle);
                                    CloseWindow(window);
                                    return;
                                }
                                if ((write(handle, PhoneEntry, 100)) == -1) {
                                    close(handle);
                                    CloseWindow(window);
                                    Message(-1, PhoneioFmtErrorWritingSEntry,
                                            path, i);
                                    return;
                                }
                                i++;
                            } while (i < 100);
                        }
                    } else {
                        if (marked) {
                            i = 0;
                            if (i < marked) {
                                do {
                                    choice = MarkedEntry(i);
                                    if (!(ReadEntry(choice, PhoneEntry))) {
                                        goto finish;
                                    }
                                    if (!(ReadDirectory(path, handle))) {
                                        close(handle);
                                        CloseWindow(window);
                                        Message(-1,
                                                PhoneioFmtInsufficientSpaceS,
                                                path, marked - i);
                                        goto finish;
                                    }
                                    if ((write(handle, PhoneEntry, 100)) ==
                                        -1) {
                                        close(handle);
                                        CloseWindow(window);
                                        Message(-1,
                                                PhoneioFmtCannotUpdateSRecor,
                                                path, PhoneioValue);
                                        return;
                                    }
                                    i++;
                                } while (i < marked);
                            }
                        } else {
                            i = 0;
                            do {
                                if (!(ReadEntry(i, PhoneEntry))) {
                                    break;
                                }
                                if (!(EntryUsed(PhoneEntry))) {
                                    if (!(ReadDirectory(path, handle))) {
                                        close(handle);
                                        CloseWindow(window);
                                        Message(-1,
                                                PhoneioFmtInsufficientSpaceS,
                                                path, 100 - i);
                                        return;
                                    }
                                    if ((write(handle, PhoneEntry, 100)) ==
                                        -1) {
                                        close(handle);
                                        CloseWindow(window);
                                        Message(-1,
                                                PhoneioFmtCannotUpdateSRecor,
                                                path, PhoneioValue);
                                        return;
                                    }
                                }
                                i++;
                            } while (i < 100);
                        }
                    }
                finish:
                    close(handle);
                    if (create) {
                        sleep(1);
                        CloseWindow(window);
                    } else {
                        CloseWindow(window);
                        Message(-1, PhoneioTxtMergingComplete);
                    }
                }
            }
        }
    }
}
