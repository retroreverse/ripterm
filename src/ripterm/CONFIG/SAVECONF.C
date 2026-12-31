/* Write the current modem and terminal settings. */

extern char PortNumber[];
extern int GraphicsMode;
extern char CmdlineFlag2;
extern char ConfigFile[];
extern char ConfigTxtRiptermCnf[];
extern char ConfigTxtCantCreateConfigFi[];
extern char _streams[];
extern int far close();
extern int far fprintf();
extern int far open();
extern int far unlink();
extern int far strcmp();
extern int far write();
extern int far Message();
extern int far StoreModem();
extern int far Quit();

int far SaveConfig(void)
{
    int value;
    char far *cursor;

    if (CmdlineFlag2 != 0) {
        cursor = ConfigFile;
    } else {
        cursor = ConfigTxtRiptermCnf;
    }
    StoreModem();
    if ((value = open(cursor, -31998, 384)) != (-1)) {
        if ((write(value, PortNumber, 512)) != 512) {
            close(value);
            if (strcmp(cursor, ConfigTxtRiptermCnf)) {
                unlink(cursor);
            }
        } else {
            close(value);
            return 1;
        }
    }
    if (GraphicsMode) {
        Message(308, ConfigTxtCantCreateConfigFi);
    } else {
        fprintf((_streams + 40), ConfigTxtCantCreateConfigFi);
        Quit(80);
    }
    return 0;
}
