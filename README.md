# Advent of Code 2026
This is my repo of the solution (attempts) for the advent of code 2026.
Last year, I spoilered to use another _exotic_ language, but _another_ already was not that true last year by using C. So, a) because I don't have a lot of spare time this year and b) because that with the help of AI-Agents my semantics besides Python and C aren't really in a good shape, I decided to once again use **C** as my language of choice for this year.Binaries were compiled on an M3 Pro MacOS w/ Tahoe 27.2.1.

## Repo Structure
This repo contains, as you can see, every day from Day 1 to Day 12 as a folder. In each folder is a `decoder.c` and a `decoder-{*specific-task*}.c`. The first part of the puzzle is always the `decoder.c`, the specified task is it's own program that can be run without any dependencies against `decoder.c`.

The solution always use system-level base dependencies.
They will not be the fastest, most ideal nor the cleanest solution.

> [!TIP]
> Use your own `input.txt`-files to have correct solutions for your scenario.

## Solutions with my given input files

### [Day 1: Dusty Shed](day-1-dusty-shed)
1. answer: 239018234
2. answer pt. 2: 136246968

### [Day 2: Fulminating Farmland](day-2-fulminating-farmland)
1. answer: 3585
2. answer pt. 2: 5977

### [Day 3: Foggy Forest](day-3-foggy-forest)
1. answer: 290
2. answer pt. 2: 1115

### [Day 4: Foggy Forest](day-4-perilous-pier)
1. answer: 8221
2. answer: TBD

### [Day 5: Rythmic Factory](day-3-rythmic-factory)
1. answer: 17952
2. answer pt. 2: 41269647