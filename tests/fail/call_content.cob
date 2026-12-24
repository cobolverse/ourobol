       IDENTIFICATION DIVISION.
       PROGRAM-ID. CALLB.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 BUF                      PIC X(8) VALUE "abc".
       PROCEDURE DIVISION.
           CALL "puts" USING BY CONTENT BUF
           STOP RUN.
