/* Terminal key sequences. */

char SendkeyFmtC[3] = "%c";  /* Format template for SendAscii */
char SeqA[4] = "\033[A";  /* Referenced by KeyUp */
char SeqB[4] = "\033[B";  /* Referenced by KeyDown */
char SeqD[4] = "\033[D";  /* Referenced by KeyLeft */
char SeqC[4] = "\033[C";  /* Referenced by KeyRight */
char SeqH[4] = "\033[H";  /* Referenced by KeyHome */
char SeqF[4] = "\033[F";  /* Referenced by KeyEnd */
char SeqK[4] = "\033[K";  /* Referenced by KeyEnd */
char InsertSequence[4] = "\033[L";  /* Shared by KeyEscL and KeyIns */
char DeleteSequence[4] = "\033[M";  /* Referenced by KeyDel */
char PgUpSequence[4] = "\033[N";  /* Referenced by KeyPgUp */
char PgDnSequence[4] = "\033[O";  /* Referenced by KeyPgDn */
char SeqP[4] = "\033[P";  /* Referenced by KeyEscP */
char SeqQ[4] = "\033[Q";  /* Referenced by KeyEscQ */
char SeqR[4] = "\033[R";  /* Referenced by KeyEscR */
char SeqS[4] = "\033[S";  /* Referenced by KeyEscS */
char SeqT[4] = "\033[T";  /* Referenced by KeyEscT */
char SeqU[4] = "\033[U";  /* Referenced by KeyEscU */
char SeqV[4] = "\033[V";  /* Referenced by KeyMenu */
char SeqI[4] = "\033[I";  /* Referenced by KeyUpload */
char SeqG[5] = "\033[G";  /* Referenced by KeyDownload */
