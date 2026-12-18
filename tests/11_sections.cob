       IDENTIFICATION DIVISION.
       PROGRAM-ID. SECTS.
      * PERFORM of a section runs all its paragraphs; EXIT SECTION
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 K                        PIC 99 VALUE 0.
       PROCEDURE DIVISION.
       MAIN SECTION.
       M-1.
           PERFORM WORK-SEC
           DISPLAY "K=" K
           PERFORM WORK-SEC 2 TIMES
           DISPLAY "K=" K
           PERFORM EARLY-SEC
           DISPLAY "K=" K
           STOP RUN.
       WORK-SEC SECTION.
       W-1.
           ADD 1 TO K.
       W-2.
           ADD 10 TO K.
       EARLY-SEC SECTION.
       E-1.
           ADD 5 TO K
           IF K > 0
               EXIT SECTION
           END-IF
           ADD 50 TO K.
       E-2.
           ADD 50 TO K.
