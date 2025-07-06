#!/bin/bash

# Usage: ./parsing_tester.sh
# This script runs a bunch of parsing tests for your minishell

MINISHELL=./minishell  # Path to your minishell executable

run_test() {
    local input="$1"
    echo "🔹 $input"
    echo "$input" | $MINISHELL
    echo ""
}

echo "🧪 Testing basic tokenization:"
run_test "echo hello | wc -l"
run_test "ls > out.txt"
run_test "cat < input.txt"
run_test "echo hi >> log.txt"
run_test "cat << EOF"

echo "🧪 Testing whitespace skipping:"
run_test "   echo        hello    world   "

echo "🧪 Testing single quotes:"
run_test "echo 'hello'"
run_test "echo 'quoted text'"

echo "🧪 Testing double quotes:"
run_test 'echo "Hello user42"'
run_test 'echo "hello user42"'

echo "🧪 Testing mixed quotes:"
run_test 'echo "A '\''mixed'\'' test"'
run_test "echo 'It'\\''s fine'"
run_test 'echo "Double $VAR and '\''single'\''"'

echo "🧪 Testing variable expansion:"
export USERNAME=mini
export VAR=hello
run_test "echo \$USERNAME"
run_test 'echo "User: $USERNAME"'

echo "🧪 Testing special variable \$?:"
run_test "echo \$?"

echo "🧪 Testing edge cases:"
run_test 'echo "$UNDEFINED_VAR"'
run_test "echo ''"
run_test 'echo ""'
run_test "echo '\$?'"
run_test 'echo "$?"'
run_test "echo \$\$VAR"
run_test "echo \$VAR trailing"
run_test "echo '   spaced   '"
run_test 'echo "quoted with \$ and space"'

echo "🧪 Testing redirection with quoted filenames:"
run_test 'cat < "file with space.txt"'
run_test "echo hello > 'out file.txt'"

echo "🧪 Testing unclosed quotes (should show error):"
run_test "echo 'unclosed"
run_test 'echo "also unclosed"'













aschalh@DESKTOP-M60MALR:/mnt/c/Users/Assia chalh/OneDrive/Bureau/minishell$ ./minishell
minishell$ echo "assia
error : unclosed quote
minishell$ echo "hello world"
******* TOKENS **********
Token 1 --> WORD == echo
Token 2 --> WORD == hello world
***************
minishell$ echo 'hello     $USER'
******* TOKENS **********
Token 1 --> WORD == echo
Token 2 --> WORD == hello     $USER
***************
minishell$ echo hello$USER'goodbye'"done"
******* TOKENS **********
Token 1 --> WORD == echo
Token 2 --> WORD == helloaschalhgoodbyedone
***************
minishell$ cat << EOF | grep "word" > file.txt
******* TOKENS **********
Token 1 --> WORD == cat
Token 2 --> REDI_HEREDOC == <<
Token 3 --> WORD == EOF
Token 4 --> PIPE == |
Token 5 --> WORD == grep
Token 6 --> WORD == word
Token 7 --> REDI_OUT == >
Token 8 --> WORD == file.txt
***************
minishell$

aschalh@DESKTOP-M60MALR:/mnt/c/Users/Assia chalh/OneDrive/Bureau/minishell$ ./minishell
minishell$ echo "assia
error : unclosed quote
minishell$ echo "$USER"
******* TOKENS **********  
Token 1 --> WORD == echo   
Token 2 --> WORD == aschalh
***************
minishell$ echo 'assia
error : unclosed quote
minishell$ echo 'assia'
******* TOKENS **********
Token 1 --> WORD == echo
Token 2 --> WORD == assia
***************
minishell$ echo '$USER'
******* TOKENS **********
Token 1 --> WORD == echo
Token 2 --> WORD == $USER
***************
minishell$ echo "$USER"
******* TOKENS **********
Token 1 --> WORD == echo
Token 2 --> WORD == aschalh
***************
minishell$ assia $USER
******* TOKENS **********
Token 1 --> WORD == assia
Token 2 --> WORD == aschalh
***************
minishell$ echo "assia"
******* TOKENS **********
Token 1 --> WORD == echo
Token 2 --> WORD == assia
***************
minishell$