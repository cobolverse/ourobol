       IDENTIFICATION DIVISION.
       PROGRAM-ID. USEBYTES.
      * the bytes of each USAGE, printed in hex through a REDEFINES
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 G-P1.
           05 P1                     PIC S9(5) PACKED-DECIMAL
               VALUE -123.
       01 X-P1 REDEFINES G-P1 PIC X(3).
       01 G-P2.
           05 P2                     PIC 9(4) COMP-3 VALUE 42.
       01 X-P2 REDEFINES G-P2 PIC X(3).
       01 G-P3.
           05 P3                     PIC S9(4) COMP-3 VALUE 42.
       01 X-P3 REDEFINES G-P3 PIC X(3).
       01 G-PV.
           05 PV                     PIC S9(3)V99 COMP-3 VALUE -1.5.
       01 X-PV REDEFINES G-PV PIC X(3).
       01 G-B1.
           05 B1                     PIC S9(4) COMP VALUE -2.
       01 X-B1 REDEFINES G-B1 PIC X(2).
       01 G-B2.
           05 B2                     PIC 9(2) BINARY VALUE 7.
       01 X-B2 REDEFINES G-B2 PIC X(1).
       01 G-B3.
           05 B3                     PIC S9(9) COMP-4 VALUE 100000.
       01 X-B3 REDEFINES G-B3 PIC X(4).
       01 G-B4.
           05 B4                     PIC 9(10) COMPUTATIONAL VALUE 1.
       01 X-B4 REDEFINES G-B4 PIC X(8).
       01 G-B5.
           05 B5                     PIC S9(3)V9 BINARY VALUE -1.5.
       01 X-B5 REDEFINES G-B5 PIC X(2).
       01 G-C1.
           05 C1                     PIC S9(4) COMP-5 VALUE 300.
       01 X-C1 REDEFINES G-C1 PIC X(2).
       01 G-C2.
           05 C2                     PIC S9(2) COMP-5 VALUE -3.
       01 X-C2 REDEFINES G-C2 PIC X(1).
       01 G-C3.
           05 C3                     PIC 9(9) COMP-5 VALUE 65536.
       01 X-C3 REDEFINES G-C3 PIC X(4).
       01 G-BC.
           05 BC                     BINARY-CHAR VALUE -5.
       01 X-BC REDEFINES G-BC PIC X(1).
       01 G-BU.
           05 BU                     BINARY-CHAR UNSIGNED VALUE 200.
       01 X-BU REDEFINES G-BU PIC X(1).
       01 G-BS.
           05 BS                     BINARY-SHORT VALUE 1000.
       01 X-BS REDEFINES G-BS PIC X(2).
       01 G-BL.
           05 BL                     BINARY-LONG VALUE -70000.
       01 X-BL REDEFINES G-BL PIC X(4).
       01 G-BD.
           05 BD                     BINARY-DOUBLE VALUE 258.
       01 X-BD REDEFINES G-BD PIC X(8).
       01 HEX-DIGITS               PIC X(16) VALUE "0123456789ABCDEF".
       01 DUMP-IN                  PIC X(8).
       01 DUMP-N                   PIC 9.
       01 DUMP-OUT                 PIC X(16).
       01 I                        PIC 99.
       01 HI                       PIC 99.
       01 LO                       PIC 99.
       01 BYTE-G.
           05 BYTE-X               PIC X.
       01 BYTE-N REDEFINES BYTE-G  BINARY-CHAR UNSIGNED.
       PROCEDURE DIVISION.
           MOVE X-P1 TO DUMP-IN
           MOVE 3 TO DUMP-N
           PERFORM HEX-DUMP
           DISPLAY "P1 " DUMP-OUT " " P1
           MOVE X-P2 TO DUMP-IN
           MOVE 3 TO DUMP-N
           PERFORM HEX-DUMP
           DISPLAY "P2 " DUMP-OUT " " P2
           MOVE X-P3 TO DUMP-IN
           MOVE 3 TO DUMP-N
           PERFORM HEX-DUMP
           DISPLAY "P3 " DUMP-OUT " " P3
           MOVE X-PV TO DUMP-IN
           MOVE 3 TO DUMP-N
           PERFORM HEX-DUMP
           DISPLAY "PV " DUMP-OUT " " PV
           MOVE X-B1 TO DUMP-IN
           MOVE 2 TO DUMP-N
           PERFORM HEX-DUMP
           DISPLAY "B1 " DUMP-OUT " " B1
           MOVE X-B2 TO DUMP-IN
           MOVE 1 TO DUMP-N
           PERFORM HEX-DUMP
           DISPLAY "B2 " DUMP-OUT " " B2
           MOVE X-B3 TO DUMP-IN
           MOVE 4 TO DUMP-N
           PERFORM HEX-DUMP
           DISPLAY "B3 " DUMP-OUT " " B3
           MOVE X-B4 TO DUMP-IN
           MOVE 8 TO DUMP-N
           PERFORM HEX-DUMP
           DISPLAY "B4 " DUMP-OUT " " B4
           MOVE X-B5 TO DUMP-IN
           MOVE 2 TO DUMP-N
           PERFORM HEX-DUMP
           DISPLAY "B5 " DUMP-OUT " " B5
           MOVE X-C1 TO DUMP-IN
           MOVE 2 TO DUMP-N
           PERFORM HEX-DUMP
           DISPLAY "C1 " DUMP-OUT " " C1
           MOVE X-C2 TO DUMP-IN
           MOVE 1 TO DUMP-N
           PERFORM HEX-DUMP
           DISPLAY "C2 " DUMP-OUT " " C2
           MOVE X-C3 TO DUMP-IN
           MOVE 4 TO DUMP-N
           PERFORM HEX-DUMP
           DISPLAY "C3 " DUMP-OUT " " C3
           MOVE X-BC TO DUMP-IN
           MOVE 1 TO DUMP-N
           PERFORM HEX-DUMP
           DISPLAY "BC " DUMP-OUT " " BC
           MOVE X-BU TO DUMP-IN
           MOVE 1 TO DUMP-N
           PERFORM HEX-DUMP
           DISPLAY "BU " DUMP-OUT " " BU
           MOVE X-BS TO DUMP-IN
           MOVE 2 TO DUMP-N
           PERFORM HEX-DUMP
           DISPLAY "BS " DUMP-OUT " " BS
           MOVE X-BL TO DUMP-IN
           MOVE 4 TO DUMP-N
           PERFORM HEX-DUMP
           DISPLAY "BL " DUMP-OUT " " BL
           MOVE X-BD TO DUMP-IN
           MOVE 8 TO DUMP-N
           PERFORM HEX-DUMP
           DISPLAY "BD " DUMP-OUT " " BD
           STOP RUN.
       HEX-DUMP.
           MOVE SPACES TO DUMP-OUT
           PERFORM VARYING I FROM 1 BY 1 UNTIL I > DUMP-N
               MOVE DUMP-IN(I:1) TO BYTE-X
               COMPUTE HI = BYTE-N / 16
               COMPUTE LO = BYTE-N - HI * 16
               MOVE HEX-DIGITS(HI + 1:1) TO DUMP-OUT(I * 2 - 1:1)
               MOVE HEX-DIGITS(LO + 1:1) TO DUMP-OUT(I * 2:1)
           END-PERFORM.
