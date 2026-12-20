       IDENTIFICATION DIVISION.
       PROGRAM-ID. LEVEL78.
      * level 78 constants: a name for a literal, wherever the literal
      * could go
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       78 MAX-ITEMS                VALUE 5.
       78 NAME-LEN                 VALUE IS 12.
       78 GREETING                 VALUE "hello there".
       78 MINUS-ONE                VALUE -1.
       78 RATE                     VALUE 0.25.
       78 FILL-CH                  VALUE "*".
       01 NAMES.
           05 NM                   PIC X(NAME-LEN) OCCURS MAX-ITEMS.
       01 MSG                      PIC X(NAME-LEN) VALUE GREETING.
       01 STARS                    PIC X(8) VALUE ALL FILL-CH.
       01 I                        PIC 99.
       01 TOT                      PIC S9(4) VALUE MINUS-ONE.
       01 AMT                      PIC 9(3)V99 VALUE 100.
       01 MODE-SW                  PIC X VALUE "B".
           88 MODE-A               VALUE "A".
           88 MODE-B               VALUE "B".
       PROCEDURE DIVISION.
           DISPLAY "[" MSG "]"
           DISPLAY STARS
           DISPLAY MAX-ITEMS " " NAME-LEN " " GREETING
           PERFORM VARYING I FROM 1 BY 1 UNTIL I > MAX-ITEMS
               MOVE GREETING TO NM(I)
               ADD I TO TOT
           END-PERFORM
           DISPLAY NM(MAX-ITEMS) "|" TOT
           COMPUTE AMT = AMT * RATE + MAX-ITEMS
           DISPLAY AMT
           IF TOT > MAX-ITEMS * 2
               DISPLAY "big"
           END-IF
           EVALUATE TOT
               WHEN MINUS-ONE
                   DISPLAY "minus one"
               WHEN 14
                   DISPLAY "fourteen"
           END-EVALUATE
           MOVE ALL FILL-CH TO MSG
           DISPLAY MSG
           STOP RUN.
