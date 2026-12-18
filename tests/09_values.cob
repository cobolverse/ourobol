       IDENTIFICATION DIVISION.
       PROGRAM-ID. VALS.
      * initial values: defaults, VALUE, REDEFINES, group VALUE,
      * OCCURS defaults, figuratives
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 A                        PIC X(4).
       01 N                        PIC 9(4).
       01 S                        PIC S9(4) VALUE -12.
       01 G.
           05 G1                   PIC X(2) VALUE "hi".
           05 G2                   PIC 99 VALUE 5.
       01 GV                       VALUE "ABCDEF".
           05 GV1                  PIC X(3).
           05 GV2                  PIC X(3).
       01 NUMS.
           05 NM OCCURS 3          PIC 99.
       01 NUMS-X REDEFINES NUMS    PIC X(6).
       01 HV                       PIC X(2) VALUE HIGH-VALUES.
       01 Z                        PIC X(3) VALUE ZEROS.
       01 Q                        PIC X(2) VALUE ALL "*".
       77 SEVEN                    PIC 9 VALUE 7.
       PROCEDURE DIVISION.
       MAIN-PARA.
           DISPLAY "[" A "] " N " " S
           DISPLAY G " " G1 G2
           DISPLAY GV1 "/" GV2
           DISPLAY NUMS-X
           MOVE "010203" TO NUMS-X
           DISPLAY NM(2)
           IF HV = HIGH-VALUES DISPLAY "high" END-IF
           DISPLAY Z Q SEVEN
           MOVE 9999 TO N
           ADD 1 TO N
           DISPLAY N
           STOP RUN.
