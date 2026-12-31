/* Write the current modem and terminal settings. */

extern char PortNumber[];  /* Port number shared across routines */
extern int GraphicsMode;  /* Graphics mode shared across routines */
extern char CmdlineFlag2;  /* Cmdline flag 2 shared across routines */
extern char ConfigFile[];  /* Config file shared across routines */
extern char ConfigTxtRiptermCnf[];  /* Display text for LoadConfig */
extern char ConfigTxtCantCreateConfigFi[];  /* Display text for SaveConfig */
extern char _streams[];  /* Streams shared across routines */
extern int far close();
extern int far fprintf();
extern int far open();
extern int far unlink();
extern int far strcmp();
extern int far write();
extern int far Message();
extern int far StoreModem();
extern int far Quit();

/* Write the current modem and terminal settings. Uses StoreModem and Quit. */
int far SaveConfig(void)
{
    int value;  /* Result from open */
    char far *cursor;  /* Local copy of ConfigFile */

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
