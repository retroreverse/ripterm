/* Answer a host request for file information. */

#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <io.h>
#include <stat.h>
#include <time.h>

extern char FilePresent[], FileFound[], FileSizeReply[], FilePrefix[];  /* Used together in FileQuery */
extern char FileAbsent[], FileTimeFormat[], FileDateReply[], FileNoDate[];  /* Used together in FileQuery */
extern char FileNameReply[], FileNoStamp[], FileMissing[], FileNotFound[];  /* Used together in FileQuery */
extern int CheckPath(char *);
extern char *FindIcon(char *), *Format(char *, ...);
extern void SendHost(char *);

/* Answer a host request for file information. Uses CheckPath and Format. */
void FileQuery(int flags, int *query, char *name)
{
    char *reply;  /* Result from FindIcon */
    struct tm *date;  /* Result from localtime */
    struct stat info;  /* Info */
    char line[256], stamp[80];  /* Passed to strftime */
    int file;  /* Result from open */

    if (flags) {
        /* no options in use */
    }
    if (CheckPath(name))
        return;
    strupr(name);
    reply = FindIcon(name);
    if ((file = open(reply, O_RDONLY | O_BINARY)) != -1) {
        switch (*query) {
        case 0:
            SendHost(FilePresent);
            break;
        case 1:
            SendHost(FileFound);
            break;
        case 2:
            if (!fstat(file, &info)) {
                reply = Format(FileSizeReply, info.st_size);
            } else {
                reply = FilePrefix;
            }
            SendHost(reply);
            break;
        case 3:
            if (!fstat(file, &info)) {
                date = localtime(&info.st_atime);
                strftime(line, 79, FileTimeFormat, date);
                reply = Format(FileDateReply, info.st_size, line);
            } else
                reply = FileNoDate;
            SendHost(reply);
            break;
        case 4:
            if (!fstat(file, &info)) {
                date = localtime(&info.st_atime);
                strftime(stamp, 79, FileTimeFormat, date);
                sprintf(line, FileNameReply, name, info.st_size, stamp);
            } else
                sprintf(line, FileNoStamp, name);
            reply = line;
respond:
            SendHost(reply);
            break;
        default:
            SendHost(FileFound);
        }
        close(file);
    } else {
        switch (*query) {
        case 0:
            SendHost(FileMissing);
            break;
        case 1: case 2: case 3:
            SendHost(FileAbsent);
            break;
        case 4:
            sprintf(line, FileNotFound, name);
            SendHost(line);
            break;
        default:
            SendHost(FileMissing);
        }
    }
}
