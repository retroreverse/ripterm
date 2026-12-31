/* Port count. */

typedef struct {
    int ports;  /* Ports */
    char copyright[90];  /* Copyright */
    char parity[6];  /* Parity */
} SerialInfo;

SerialInfo PortCount = {  /* Used by AllocChannel and AllocRx */
    0,
    "Copyright (C) 1985, 1986, 1987, 1988, 1989 Greenleaf Software Inc.\n"
    "  All Rights Reserved.",
    "NOESM"
};
