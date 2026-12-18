       IDENTIFICATION DIVISION.
       PROGRAM-ID. REFMOD.
      * reference modification with literals and variables
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 TXT                      PIC X(20)
           VALUE "COBOL compiles COBOL".
       01 P                        PIC 99 VALUE 7.
       01 L                        PIC 99 VALUE 8.
       01 OUTX                     PIC X(10).
       01 NUM                      PIC 9(6) VALUE 123456.
       PROCEDURE DIVISION.
       MAIN-PARA.
           DISPLAY TXT(1:5)
           DISPLAY TXT(P:L)
           DISPLAY TXT(P + 1:L - 1)
           DISPLAY TXT(16:)
           MOVE TXT(1:5) TO OUTX
           DISPLAY "[" OUTX "]"
           MOVE "XY" TO OUTX(3:2)
           DISPLAY "[" OUTX "]"
           IF TXT(P:1) = "c"
               DISPLAY "lower c at " P
           END-IF
           DISPLAY NUM(2:3)
           MOVE "9" TO NUM(6:1)
           DISPLAY NUM
           STOP RUN.
