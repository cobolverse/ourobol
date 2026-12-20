       IDENTIFICATION DIVISION.
       PROGRAM-ID. CONTLINE.
      * a literal that runs to column 72 goes on after the quote of a
      * continuation line (- in column 7); the spaces up to column 72
      * are part of it
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 LONG-TXT                 PIC X(120) VALUE "The quick brown fox
      -    "er the lazy dog, and then over it again.".
       01 PADDED                   PIC X(60) VALUE "AB
      -    "CD".
       01 THREE                    PIC X(150).
       01 HX                       PIC X(20) VALUE X"4142434445464748494
      -    "A4B4C4D4E4F5051525354".
       PROCEDURE DIVISION.
           DISPLAY LONG-TXT
           DISPLAY "[" PADDED "]"
           MOVE "first line of three, then a second line of three, and
      -    "after that the third line of three, which ends the literal
      -    " here" TO THREE
           DISPLAY THREE
           DISPLAY "a 'quoted' word and a ""doubled"" quote across a lin
      -    "e break"
      * a comment line between the two halves
           DISPLAY "before the comment and
      * the comment
      -    " after it"
           DISPLAY HX
           STOP RUN.
