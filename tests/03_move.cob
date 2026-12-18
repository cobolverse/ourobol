       IDENTIFICATION DIVISION.
       PROGRAM-ID. MOVES.
      * MOVE between alphanumeric, numeric and group items
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 X3                       PIC X(3).
       01 X8                       PIC X(8).
       01 N5                       PIC 9(5).
       01 S5                       PIC S9(5).
       01 DG                       PIC 9.
       01 GRP.
           05 G-A                  PIC X(2) VALUE "AB".
           05 G-N                  PIC 9(3) VALUE 7.
           05 G-B                  PIC X(3) VALUE "xyz".
       01 GRP2                     PIC X(10).
       PROCEDURE DIVISION.
       MAIN-PARA.
           MOVE "HELLO" TO X3
           DISPLAY "[" X3 "]"
           MOVE "HI" TO X8
           DISPLAY "[" X8 "]"
           MOVE 42 TO N5
           DISPLAY N5
           MOVE N5 TO X8
           DISPLAY "[" X8 "]"
           MOVE -42 TO S5
           DISPLAY S5
           MOVE S5 TO X3
           DISPLAY "[" X3 "]"
           MOVE S5 TO N5
           DISPLAY N5
           MOVE "123" TO N5
           DISPLAY N5
           MOVE "7" TO DG
           DISPLAY DG
           DISPLAY GRP
           MOVE GRP TO GRP2
           DISPLAY "[" GRP2 "]"
           MOVE SPACES TO GRP
           DISPLAY "[" GRP "]"
           MOVE ALL "-" TO X8
           DISPLAY X8
           MOVE ZEROS TO X3
           DISPLAY X3
           MOVE QUOTE TO X3
           DISPLAY X3
           MOVE 5 TO X3
           DISPLAY "[" X3 "]"
           MOVE ZERO TO S5
           DISPLAY S5
           MOVE "ABCDEFGHIJ" TO GRP
           DISPLAY G-A " " G-B
           STOP RUN.
