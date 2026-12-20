       IDENTIFICATION DIVISION.
       PROGRAM-ID. BINLL.
      * BINARY-LONG-LONG is GnuCOBOL's other name for BINARY-DOUBLE
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 A                        BINARY-LONG-LONG VALUE -5.
       01 AX REDEFINES A           PIC X(8).
       01 B                        BINARY-LONG-LONG UNSIGNED VALUE 7.
       01 C                        USAGE BINARY-LONG-LONG SIGNED.
       01 D                        BINARY-DOUBLE.
       01 G.
           05 G1                   BINARY-LONG-LONG VALUE 258.
           05 G2                   PIC X(2) VALUE "ZZ".
       01 GX REDEFINES G           PIC X(10).
      * DISPLAY through S9(18): gcobol 16 shows binary items one digit
      * narrower than GnuCOBOL
       01 E1                       PIC S9(18).
       01 E2                       PIC S9(18).
       01 E3                       PIC S9(18).
       01 E4                       PIC S9(18).
       PROCEDURE DIVISION.
           COMPUTE C = A * 1000000000000 + B
           MOVE C TO D
           MOVE A TO E1
           MOVE B TO E2
           MOVE C TO E3
           MOVE D TO E4
           DISPLAY E1 " " E2 " " E3 " " E4
           ADD 1 TO B
           SUBTRACT 10 FROM A
           MOVE A TO E1
           MOVE B TO E2
           DISPLAY E1 " " E2
           IF AX = LOW-VALUES
               DISPLAY "zero"
           ELSE
               DISPLAY "not zero"
           END-IF
           IF GX(9:2) = "ZZ"
               DISPLAY "G1 takes 8 bytes"
           END-IF
           STOP RUN.
