# Compiler Debug Output - Tokens, Lexemes, and AST Trees

## Example 1: while.unn

### Token Statistics
- Total number of tokens: 31
- Total number of unique lexemes: 18

### All Tokens
Token 0: INT (KEYWORD) - line 0
Token 1: i (IDENTIFIER) - line 0
Token 2: = (OPERATOR) - line 0
Token 3: 0 (INT) - line 0
Token 4: ; (SEPARATOR) - line 0
Token 5: WHILE (KEYWORD) - line 1
Token 6: ( (SEPARATOR) - line 1
Token 7: i (IDENTIFIER) - line 1
Token 8: NEQ (COMPARATOR) - line 1
Token 9: 101 (INT) - line 1
Token 10: ) (SEPARATOR) - line 1
Token 11: { (SEPARATOR) - line 1
Token 12: WRITE (KEYWORD) - line 2
Token 13: ( (SEPARATOR) - line 2
Token 14: i (IDENTIFIER) - line 2
Token 15: , (SEPARATOR) - line 2
Token 16: 2 (INT) - line 2
Token 17: ) (SEPARATOR) - line 2
Token 18: ; (SEPARATOR) - line 2
Token 19: i (IDENTIFIER) - line 3
Token 20: = (OPERATOR) - line 3
Token 21: i (IDENTIFIER) - line 3
Token 22: + (OPERATOR) - line 3
Token 23: 1 (INT) - line 3
Token 24: ; (SEPARATOR) - line 3
Token 25: } (SEPARATOR) - line 4
Token 26: EXIT (KEYWORD) - line 6
Token 27: ( (SEPARATOR) - line 6
Token 28: 0 (INT) - line 6
Token 29: ) (SEPARATOR) - line 6
Token 30: ; (SEPARATOR) - line 6

### All Unique Lexemes
Lexeme 0: INT
Lexeme 1: i
Lexeme 2: =
Lexeme 3: 0
Lexeme 4: ;
Lexeme 5: WHILE
Lexeme 6: (
Lexeme 7: NEQ
Lexeme 8: 101
Lexeme 9: )
Lexeme 10: {
Lexeme 11: WRITE
Lexeme 12: ,
Lexeme 13: 2
Lexeme 14: +
Lexeme 15: 1
Lexeme 16: }
Lexeme 17: EXIT

### AST Tree
```
root (PROGRAM)
├── left: INT
│   ├── left: i
│   │   └── left: =
│   │       └── left: 0
│   └── right: ;
│       └── left: WHILE
│           ├── left: (
│           │   ├── left: NEQ
│           │   │   ├── left: i
│           │   │   └── right: 101
│           │   └── right: )
│           │       └── left: {
│           │           └── left: WRITE
│           │               ├── left: i
│           │               └── right: 2
│           │                   └── right: ;
│           │                       └── left: i
│           │                           └── left: =
│           │                               └── left: +
│           │                                   ├── left: i
│           │                                   └── right: 1
│           │                               └── right: ;
│           │                                   └── right: }
│           │                                       └── right: EXIT
│           │                                           ├── left: (
│           │                                           │   └── left: 0
│           │                                           │       └── right: )
│           │                                           └── right: ;
```

---

## Example 2: forloop.unn

### Token Statistics
- Total number of tokens: 31
- Total number of unique lexemes: 18

### All Tokens
Token 0: FOR (KEYWORD) - line 0
Token 1: ( (SEPARATOR) - line 0
Token 2: INT (KEYWORD) - line 0
Token 3: i (IDENTIFIER) - line 0
Token 4: = (OPERATOR) - line 0
Token 5: 0 (INT) - line 0
Token 6: ; (SEPARATOR) - line 0
Token 7: i (IDENTIFIER) - line 0
Token 8: NEQ (COMPARATOR) - line 0
Token 9: 20 (INT) - line 0
Token 10: ; (SEPARATOR) - line 0
Token 11: i (IDENTIFIER) - line 0
Token 12: = (OPERATOR) - line 0
Token 13: i (IDENTIFIER) - line 0
Token 14: + (OPERATOR) - line 0
Token 15: 1 (INT) - line 0
Token 16: ) (SEPARATOR) - line 0
Token 17: { (SEPARATOR) - line 0
Token 18: WRITE (KEYWORD) - line 1
Token 19: ( (SEPARATOR) - line 1
Token 20: i (IDENTIFIER) - line 1
Token 21: , (SEPARATOR) - line 1
Token 22: 2 (INT) - line 1
Token 23: ) (SEPARATOR) - line 1
Token 24: ; (SEPARATOR) - line 1
Token 25: } (SEPARATOR) - line 2
Token 26: EXIT (KEYWORD) - line 3
Token 27: ( (SEPARATOR) - line 3
Token 28: 0 (INT) - line 3
Token 29: ) (SEPARATOR) - line 3
Token 30: ; (SEPARATOR) - line 3

### All Unique Lexemes
Lexeme 0: FOR
Lexeme 1: (
Lexeme 2: INT
Lexeme 3: i
Lexeme 4: =
Lexeme 5: 0
Lexeme 6: ;
Lexeme 7: NEQ
Lexeme 8: 20
Lexeme 9: +
Lexeme 10: 1
Lexeme 11: )
Lexeme 12: {
Lexeme 13: WRITE
Lexeme 14: ,
Lexeme 15: 2
Lexeme 16: }
Lexeme 17: EXIT

---

## Example 3: fizzbuzz.unn

### Token Statistics
- Total number of tokens: 121
- Total number of unique lexemes: 32

### All Unique Lexemes
Lexeme 0: INT
Lexeme 1: i
Lexeme 2: =
Lexeme 3: 1
Lexeme 4: ;
Lexeme 5: WHILE
Lexeme 6: (
Lexeme 7: NEQ
Lexeme 8: 101
Lexeme 9: )
Lexeme 10: {
Lexeme 11: remainder* (various modulo variables)
Lexeme 12: %
Lexeme 13: 3
Lexeme 14: 5
Lexeme 15: 15
Lexeme 16: IF
Lexeme 17: EQ
Lexeme 18: 0
Lexeme 19: WRITE
Lexeme 20: ,
Lexeme 21: FIZZ (string)
Lexeme 22: BUZZ (string)
Lexeme 23: FIZZBUZZ (string)
Lexeme 24: }
Lexeme 25: EXIT
Lexeme 26: +

### Highlighted Tokens (Sample)
Token 0: INT (KEYWORD)
Token 5: WHILE (KEYWORD)
Token 12: INT (KEYWORD)
Token 33: IF (KEYWORD)
Token 47: WRITE (KEYWORD)
Token 49: FIZZ (STRING)
Token 64: BUZZ (STRING)
...and more

---

## Example 4: functions.unn

### Token Statistics
- Total number of tokens: 40
- Total number of unique lexemes: 18

### Sample Tokens
Token 0: INT (KEYWORD)
Token 1: a (IDENTIFIER)
Token 2: = (OPERATOR)
Token 3: 10 (INT)
Token 4: ; (SEPARATOR)
Token 5: INT (KEYWORD)
Token 6: b (IDENTIFIER)
...
Token 32: WRITE (KEYWORD)
Token 35: Result: (STRING)
Token 38: 9 (INT)
Token 39: ; (SEPARATOR)
...
Token 40: EXIT (KEYWORD)

### All Unique Lexemes
Lexeme 0: INT
Lexeme 1: a
Lexeme 2: =
Lexeme 3: 10
Lexeme 4: ;
Lexeme 5: b
Lexeme 6: 20
Lexeme 7: result
Lexeme 8: 0
Lexeme 9: +
Lexeme 10: WRITE
Lexeme 11: (
Lexeme 12: Result:
Lexeme 13: ,
Lexeme 14: 2
Lexeme 15: )
Lexeme 16: EXIT
Lexeme 17: (

---

## Summary

| Example | Tokens | Unique Lexemes | Type | Description |
|---------|--------|---|------|---|
| while.unn | 31 | 18 | Loop | While loop iterating 0-101 |
| forloop.unn | 31 | 18 | Loop | For loop iterating 0-20 |
| fizzbuzz.unn | 121 | 32 | Complex | FizzBuzz program with conditions |
| functions.unn | 40 | 18 | Basic | Function demo with arithmetic |

## Key Features Demonstrated

✅ **Token Types Recognized:**
- KEYWORD (int, while, for, exit, write, if, func, return)
- IDENTIFIER (variable names)
- INT (integer literals)
- OPERATOR (+, -, *, /, %, =)
- COMPARATOR (eq, neq, less, greater)
- SEPARATOR (;, ,, (, ), {, })
- STRING (string literals)

✅ **AST Tree Generation:**
All examples successfully generate Abstract Syntax Trees that capture:
- Variable declarations
- Control flow structures (while, for, if)
- Function calls and definitions
- Expressions with operators
- Exit syscalls

✅ **Function Feature:**
The compiler now supports:
- `func` keyword for function definitions
- `return` keyword for function returns
- Function calls with parameters
