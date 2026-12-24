# Solutions

Try each exercise before reading its section. Every fix here is also a patch
file in this folder. To apply one from the pack's top folder:

    patch -p1 < solutions/01-greet.patch

Addresses and process numbers in your sanitizer reports will differ. The bug
type, the function and the line number should match.

## 01 greet: stack buffer overflow

**Bug.** `buf` holds 16 bytes and `strcpy` copies until it meets a zero byte,
however long the name is. Byte 17 onward lands on whatever sits next on the
stack.

**Proof.** Any name of 16 characters or more:

    ./greet_san AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA

    ERROR: AddressSanitizer: stack-buffer-overflow
    WRITE of size 41
        in greet greet.c:6

**Fix.** Copy with a limit:

    snprintf(buf, sizeof buf, "%s", name);

A long name is now cut to 15 characters. Cutting is one choice; refusing the
input with an error is another. Both are safe. Which one is right depends on
the program.

## 02 checkin: the same bug behind a file format

**Bug.** `set_name` in `parse.c` copies the name into a 64-byte field with
`strcpy`. A line can be up to 1023 characters, so a ticket file controls how
far the copy runs.

**Proof.** A ticket whose name is 200 characters long:

    printf 'TICKET/1\nname: %0200d\nseat: 7\n' 0 > long.tkt
    ./checkin_san long.tkt

    ERROR: AddressSanitizer: stack-buffer-overflow
    WRITE of size 201
        in set_name parse.c:16

**Fix.** `snprintf(t->name, sizeof t->name, "%s", value);`

**The extra question.** `set_note` uses `strncpy`, which is famous for leaving
strings without a zero byte at the end. Here it is safe, because the next
line writes that zero byte itself. Suspicious-looking code is not always the
bug, and reporting it as one is how false reports are born.

**A limit worth knowing.** Try a name of 100 characters. It overflows `name`
and overwrites `seat` and `note`, yet the sanitizer says nothing: all three
live inside one `struct`, and AddressSanitizer guards the edges of the whole
variable, not the fields inside it. No report does not mean no bug.

## 03 shout: off by one on the heap

**Bug.** A string of `n` characters needs `n + 1` bytes: the characters plus
the zero byte that ends it. `malloc(n)` asks for one too few, so
`out[n] = '\0'` writes one byte past the block. Every input triggers it.

**Proof.**

    ./shout_san hello

    ERROR: AddressSanitizer: heap-buffer-overflow
    WRITE of size 1
        in shout shout.c:16
    located 0 bytes after 5-byte region

**Why the normal build never complained.** The allocator rounds small
requests up, so the extra byte usually lands in padding nobody uses. The
program is wrong on every run and looks right on every run. This is why
"it works on my machine" proves nothing about memory safety.

**Fix.** `char *out = malloc(n + 1);`

## 04 session: use after free

**Bug.** `logout` frees the session but leaves `current` pointing at the
freed memory. Everything that later checks `if (!current)` believes somebody
is still logged in.

**Proof.** Two orders reach it:

    ./session_san login asha logout whoami     # reads freed memory

    ERROR: AddressSanitizer: heap-use-after-free
    READ of size 4
        in whoami session.c:37

    ./session_san login asha logout logout     # frees it twice

    ERROR: AddressSanitizer: attempting double-free

`login asha logout login bob` is a third: `login` frees the old session
before it makes a new one.

**Why it matters.** Between the free and the use, the allocator may hand the
same memory to someone else. An attacker who controls what goes there
controls what `whoami` reads, including the `is_admin` flag.

**Fix.** One line in `logout`, after the `free`:

    current = NULL;

## 05 cart: one bug a sanitizer sees, one it cannot

**Bug 1, integer overflow.** `price * qty` is computed in a 32-bit `int`.
65000 x 40000 does not fit, the result wraps to a negative number, and a
negative total is "less than the wallet".

    ./cart_san laptop 40000

    cart.c:38: runtime error: signed integer overflow:
    65000 * 40000 cannot be represented in type 'int'

(The exact wording differs a little between gcc and clang.)

That report comes from UBSan. AddressSanitizer alone stays silent here,
because no memory was touched wrongly.

**Bug 2, logic.** Nothing stops a negative quantity:

    ./cart book -5
    Wallet: Rs 1000. Order: -5 x book = Rs -2250.
    Paid. Wallet now: Rs 3250.

No sanitizer reports this, and none ever will. Every instruction did exactly
what the language says. The program is wrong only because of what a shop is
supposed to do. Finding this kind of bug needs someone, human or AI, who
understands the purpose of the code.

**Fix.** Check the input before using it: parse with `strtol`, reject
anything that is not a whole number, and accept only 1 to 100. With the
quantity bounded, the multiplication can no longer overflow. See
`05-cart.patch`.
