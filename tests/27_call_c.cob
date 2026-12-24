       IDENTIFICATION DIVISION.
       PROGRAM-ID. CALLC.
      * CALL of C library functions, as cobc -fstatic-call does it:
      * BY VALUE passes a number, BY REFERENCE an address, RETURNING
      * takes the function's int. (No string.h functions: cobc's own
      * C includes that header, and their declarations would clash.)
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 N                        BINARY-LONG VALUE -42.
       01 NEG8                     BINARY-DOUBLE VALUE -7.
       01 R                        BINARY-LONG.
       01 R8                       BINARY-DOUBLE.
       01 U                        BINARY-LONG UNSIGNED.
       01 AF-INET                  BINARY-LONG VALUE 2.
       01 TEXT-LEN                 BINARY-LONG VALUE 16.
       01 DOTTED.
           05 DOTTED-TEXT          PIC X(9) VALUE "10.20.3.4".
           05 FILLER               PIC X VALUE X"00".
       01 ADDR4                    PIC X(4).
       01 ADDR-N REDEFINES ADDR4   BINARY-LONG UNSIGNED.
       01 LOOPBACK                 PIC X(4) VALUE X"7F000001".
       01 OUT-TEXT                 PIC X(20) VALUE ALL "*".
       01 SHOW                     PIC 9(10).
       PROCEDURE DIVISION.
           CALL "abs" USING BY VALUE N RETURNING R
           MOVE R TO SHOW
           DISPLAY "abs " SHOW
      *    without RETURNING, the result is RETURN-CODE (in GnuCOBOL;
      *    gcobol 16 leaves RETURN-CODE at 0)
           CALL "abs" USING BY VALUE N
           MOVE RETURN-CODE TO SHOW
           DISPLAY "RETURN-CODE " SHOW
           CALL "toupper" USING BY VALUE 97 RETURNING U
           MOVE U TO SHOW
           DISPLAY "toupper " SHOW
           CALL "labs" USING BY VALUE NEG8 RETURNING R8
           MOVE R8 TO SHOW
           DISPLAY "labs " SHOW
           CALL "inet_pton" USING BY VALUE AF-INET
                BY REFERENCE DOTTED ADDR4 RETURNING R
           MOVE R TO SHOW
           DISPLAY "inet_pton " SHOW
           MOVE ADDR-N TO SHOW
           DISPLAY "address " SHOW
      *    a reference-modified argument: the text lands at byte 3
           CALL "inet_ntop" USING BY VALUE AF-INET BY REFERENCE LOOPBACK
                BY REFERENCE OUT-TEXT(3:16) BY VALUE TEXT-LEN
           END-CALL
           DISPLAY "inet_ntop " OUT-TEXT(1:2) OUT-TEXT(3:9)
           CALL "getpid" RETURNING R
           IF R > 0
               DISPLAY "getpid > 0"
           END-IF
           MOVE 0 TO RETURN-CODE
           STOP RUN.
