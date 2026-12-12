: count-down ( n -- )
   dup 1 < if drop else 1 - ['] count-down tail-call then ;
1000000 count-down .s

: fact-acc ( n acc -- r )
  over 1 < if swap drop
  else over * swap 1 - swap ['] fact-acc tail-call then ;
: fact 1 fact-acc ;
5 fact .
bye
