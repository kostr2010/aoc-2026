# Task

**Source:** <https://adventofcode.com/2026/day/8>

Given algorithm:
- Start with N=1
- For each step N:
  - Find N letters that start from the Nth letter in the string
  - Copy those letters in the reverse order to the end of the string

## Part 1

**Input:** Seed, starting position of the password and end position of the password in `input/in.txt`
**Output:** Password derived from the seed using the algorithm above 

## Part 2

**Input:** Seed, starting position of the password and end position of the password in `input/in.txt`
**Output:** Password derived from the seed using the rules above. However, add `100000000000000` to the password starting position.
