Setup:
- Put 'calculator.desktop' into $HOME/.local/share/applications
- Put 'calc' into $HOME/.local/bin
- Open 'calc' and change the path so that it aligns with where you have this directory
- type 'make'

Launch:
- Write 'calc' into terminal
- Find app called 'Calculator' among your apps

Use:
- Type using you keyboard
- Enter to get result
- Press on answer (black part of the screen) to copy answer into your clipboard
- CTL-V to paste input as equation ------ DOES NOT WORK FOR ME
- History of equations and answers is saved in 'history.txt'
- Follow format:
    - ln(a)
    - log_a(b)
    - a^b
    - use '.' for decimals
    - spaces do not matter

# TODO:

## CLI:
- everything

## app:
- save function
- variable impelementation

## calculator:
- variable impelementation
- exponent of a negative number will do: -3^12 -> (-3)^12 instead of -(3^12)
- make "token.h" and "node.h" not be global
- change "node.h" to be "ast.h" and make it remove itself with unique_ptr

## Other
- Makefile
