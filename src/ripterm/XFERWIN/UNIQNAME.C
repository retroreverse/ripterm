/* Unique name. */

extern char XferwinFmt03D[];  /* Format template for UniqueName */
extern char UniqueNameBuf[];  /* Working buffer used by UniqueName */
extern int far access();
extern int far sprintf();
extern int far strlen();
extern int far fnmerge();
extern int far fnsplit();

/* Determine the unique name. Uses access and fnmerge. */
long far UniqueName(long path)
{
    char drive[4];  /* Drive */
    char name[10];  /* Name string */
    char ext[6];  /* Passed to strlen */
    int serial;  /* Result from fnsplit */
    int len;  /* Data length */
    char pathBuf[66];  /* Path buffer */

    if (!(access(path, 0)) && ((unsigned)(strlen(path))) <= 127) {
        serial = fnsplit(path, drive, pathBuf, name, ext);
        if (serial & 2) {
            if ((strlen(ext)) == 4) {
                len = 0;
                do {
                    if (len < 10) {
                        (*(char *)(ext + 3)) = (*(char *)(char *)&len) + 48;
                    } else {
                        if (len < 100) {
                            (*(char *)(ext + 2)) = ((char)(len / 10)) + 48;
                            (*(char *)(ext + 3)) = ((char)(len % 10)) + 48;
                        } else {
                            sprintf(ext, XferwinFmt03D, len);
                        }
                    }
                    fnmerge(UniqueNameBuf, drive, pathBuf, name, ext);
                    if (access(UniqueNameBuf, 0)) {
                        return UniqueNameBuf;
                    }
                    len++;
                } while (len < 999);
            } else {
                if ((strlen(ext)) == 3) {
                    (*(char *)(ext + 4)) = 0;
                    len = 0;
                    do {
                        if (len < 10) {
                            (*(char *)(ext + 2)) = 48;
                            (*(char *)(ext + 3)) = (*(char *)(char *)&len) +
                                48;
                        } else {
                            if (len < 100) {
                                (*(char *)(ext + 2)) = ((char)(len / 10)) + 48;
                                (*(char *)(ext + 3)) = ((char)(len % 10)) + 48;
                            } else {
                                sprintf(ext, XferwinFmt03D, len);
                            }
                        }
                        fnmerge(UniqueNameBuf, drive, pathBuf, name, ext);
                        if (access(UniqueNameBuf, 0)) {
                            return UniqueNameBuf;
                        }
                        len++;
                    } while (len < 999);
                } else {
                    (*(char *)(ext + 2)) = ((*(char *)(ext + 3)) = ((*(char
                        *)(ext + 4)) = 0));
                    len = 0;
                    do {
                        if (len < 10) {
                            (*(char *)(ext + 2)) = 48;
                            (*(char *)(ext + 3)) = (*(char *)(char *)&len) +
                                48;
                        } else {
                            if (len < 100) {
                                (*(char *)(ext + 2)) = ((char)(len / 10)) + 48;
                                (*(char *)(ext + 3)) = ((char)(len % 10)) + 48;
                            } else {
                                sprintf(ext, XferwinFmt03D, len);
                            }
                        }
                        fnmerge(UniqueNameBuf, drive, pathBuf, name, ext);
                        if (access(UniqueNameBuf, 0)) {
                            return UniqueNameBuf;
                        }
                        len++;
                    } while (len < 999);
                }
            }
        } else {
            len = 0;
            do {
                sprintf(ext, XferwinFmt03D, len);
                fnmerge(UniqueNameBuf, drive, pathBuf, name, ext);
                if (access(UniqueNameBuf, 0)) {
                    return UniqueNameBuf;
                }
                len++;
            } while (len < 999);
        }
    }
    return path;
}
