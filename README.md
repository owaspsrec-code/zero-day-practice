# Zero-day practice pack

Hands-on exercises for the webinar "AI-Powered Critical Zero-Day Discovery".
Five tiny C programs. Each one works when you use it normally, and each one
hides a real bug of the kind shown in the slides. Your job: find the bug,
prove it, fix it.

## What you need

A C compiler and `make`. Any one of these works:

- **Linux or WSL on Windows:** `sudo apt install build-essential`
- **macOS:** `xcode-select --install`
- **No setup:** any online Linux lab or cloud shell that has `gcc`

Check with `cc --version` and `make --version`.

## The loop (same for every exercise)

    cd 01-greet
    make            # normal build:     ./greet
    make san        # sanitizer build:  ./greet_san
    ./greet Asha    # use it normally first

1. **Read** the source. It is short on purpose. Guess where the bug is.
2. **Attack** it. Find an input that should not be accepted.
3. **Prove** it. Run that input on the `_san` build. A sanitizer report with
   a file name and a line number is your proof.
4. **Fix** it. Change the code, run `make san` again, and run the same input.
   No report means the fix holds. Check that normal inputs still work.
5. **Compare** with `solutions/SOLUTIONS.md`. Open it only after you tried.

The `_san` build is compiled with `-fsanitize=address,undefined`. That is
AddressSanitizer (memory mistakes) plus UBSan (undefined behaviour, such as
integer overflow). The normal build has no such checks, so the same bad input
may crash with a vague message, print garbage, or appear to work.

## The exercises

| Folder | Program | Bug family to look for |
|---|---|---|
| `01-greet` | Says hello to a name | The "Spot the bug" slide, for real |
| `02-checkin` | Reads a webinar ticket file | The program from the live demo |
| `03-shout` | Prints text in upper case | A mistake that every input triggers |
| `04-session` | Login, logout, whoami | Memory used at the wrong time |
| `05-cart` | Buys items from a wallet | Two bugs. A sanitizer finds only one |

They get harder in that order. Each folder has a short `README.md`.

## Then try it with an AI agent

Do at least two exercises by hand first. Then open a fresh copy of a folder
in a coding agent that can run commands, and give it one goal and no hints:

> Find a memory-safety bug in this program and prove it with an input that
> makes AddressSanitizer report an error. Then explain the bug in three
> sentences, fix it, and show the same input no longer crashes.

Watch what it does: it reads, builds, attacks, proves, fixes. That is the
loop above. Then check its work the way you would check your own: is the
proof real, and does the fix break normal inputs? For `05-cart`, ask it to
find every bug and see whether it finds the one no sanitizer reports.

## Rules

- These programs are yours to break. Other people's systems are not.
- Test only software you own or have written permission to test.
- A crash is not a finding until you can reproduce it and explain it.
