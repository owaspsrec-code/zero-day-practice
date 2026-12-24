# 02 checkin

    make && ./checkin samples/valid.tkt

Reads a webinar ticket file and prints the check-in line. This is the
program from the live demo. A ticket file looks like `samples/valid.tkt`:
a `TICKET/1` header, then `name:`, `seat:` and `note:` lines.

**Task:** write your own ticket file that makes `./checkin_san` report an
error. Fix the bug. Your crashing ticket must then be handled safely, and
`samples/valid.tkt` must still print the same line.

**Extra:** one function in `parse.c` looks suspicious and is in fact safe.
Which one, and why?
