/* Serial port driver and flow control. */

int PortBases[8] = {                        /* standard COM addresses */
    1016,760,1000,744,0,0,0,0};
unsigned AltPortBases[8] = {                /* UART addresses */
    0x3f8, 0x2f8, 0x3220, 0x3228, 0x4220, 0x4228, 0x5220, 0x5228
};
int PortVectors[8] = {  /* Used by BindUart and GetHardware */
    12,11,12,11,0,0,0,0};
int AltVectors[8] = {  /* Used by BindUart and GetHardware */
    12,11,11,11,11,11,11,11};
char FifoMode[2] = "A";  /* Shared by BindUart and SetFifo */
int TriggerLevel = 1;                       /* receive FIFO threshold */
