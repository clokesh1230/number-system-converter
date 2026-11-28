# Number System Converter (C)

A C program that converts a number between Binary, Octal, Decimal and Hexadecimal, and shows the working.

## Features
- Menu-driven program with input validation for each base
- Shows the answer in all four number systems at once
- Binary grouped in 4 bits (nibbles) for easy reading
- Optional working steps after the answer (type y):
- Number of bits needed
- BCD (Binary Coded Decimal)
- Step-by-step repeated division by 2 method
- 1's complement and 2's complement (8, 16, 32 or 64 bits, chosen so the number fits as a signed value)

Answer comes first. After it the program asks whether to show the working steps.

## How to compile and run
```
gcc converter.c -o converter
./converter
```

## Sample output (decimal 25)
```
Binary:      11001
Grouped:     0001 1001
Octal:       31
Decimal:     25
Hexadecimal: 19
BCD:         0010 0101

  25 / 2 = 12 remainder 1
  12 / 2 = 6 remainder 0
  6 / 2 = 3 remainder 0
  3 / 2 = 1 remainder 1
  1 / 2 = 0 remainder 1

  Number:         00011001
  1's complement: 11100110
  2's complement: 11100111  (this represents -25)
```

## What I learned
- Loops, functions, arrays and strings in C
- Input validation and error handling
- Number systems, BCD and complements used in digital electronics

## Future improvements
- Support fractional numbers
- Add Gray code and ASCII conversion

## Author
Lokeshwaran C, ECE, KPR Institute of Engineering and Technology, Coimbatore
