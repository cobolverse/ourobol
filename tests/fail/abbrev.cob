       IDENTIFICATION DIVISION.
       PROGRAM-ID. ABBR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 A                        PIC 99 VALUE 7.
       PROCEDURE DIVISION.
           IF A = 1 OR 2
               DISPLAY "x"
           END-IF
           STOP RUN.
