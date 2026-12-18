       IDENTIFICATION DIVISION.
       PROGRAM-ID. LITWORDS.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 A                        PIC X(8) VALUE "VALUE".
       01 B                        PIC X(8) VALUE "PIC".
       01 C                        PIC X(8) VALUE "THRU".
       01 D                        PIC X(8) VALUE "OCCURS".
       01 F                        PIC X VALUE "Y".
           88 F-YES                VALUE "THRU".
       PROCEDURE DIVISION.
           MOVE "END-IF" TO A
           IF A = "ELSE"
               DISPLAY "ELSE"
           ELSE
               DISPLAY "END-IF" " " "PERFORM"
           END-IF
           DISPLAY "[" A "][" B "][" C "][" D "]"
           EVALUATE TRUE
               WHEN B = "WHEN"
                   DISPLAY "WHEN"
               WHEN OTHER
                   DISPLAY "OTHER"
           END-EVALUATE
           STOP RUN.
