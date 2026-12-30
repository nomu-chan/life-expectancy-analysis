# Life Expectancy Analysis

Three C programs explore baseline life expectancy and estimated years lost to health risks across 202 territories. They use a course extract of the [State of Global Air](https://www.stateofglobalair.org/) 2019 data. Each program runs a fixed set of questions and test cases.

| Part | Data representation and I/O | Questions |
| --- | --- | --- |
| 1 | Parallel arrays, standard input and output | Find the territory at a given rank, list the largest losses from air pollution, find the maximum loss from unsafe sex, average dietary losses and look up a territory's baseline and rank. |
| 2 | An array of `SoGADataRow` structures, standard input and output | Find the largest loss from high fasting plasma glucose, average losses from unsafe sex, rank territories by baseline, count losses above or equal to a threshold and look up four risk factors by territory. |
| 3 | The same records with text file I/O | Run Part 2's five questions and write a report to `OUTPUT_CHAN_GO.txt`. |

The ranking functions use selection sort. The lookup functions sort a copy by name before binary search. Repeating the sort for each lookup makes the whole operation quadratic in the number of territories.

## Running the examples

From the repository root, use GCC in **Windows Command Prompt**. The example file contains fictional territories and artificial values created for this archive. Expect the named territory lookups to return `INVALID PARAMETER` with this file. The output is only useful for checking program behavior.

```bat
gcc -Wall part-1\CHAN_GO-MP1.c -o part1.exe
gcc -Wall part-2\CHAN_GO-MP2.c -o part2.exe
gcc -Wall part-3\CHAN_GO-3.c -o part3.exe
part1.exe < examples\synthetic.txt
part2.exe < examples\synthetic.txt
```

Part 3 expects a specific filename and overwrites its report in the current directory. Run it in a fresh working folder.

```bat
mkdir demo-run
copy examples\synthetic.txt demo-run\SoGA_DATASET.txt
cd demo-run
..\part3.exe
type OUTPUT_CHAN_GO.txt
cd ..
```

For a quick check, the synthetic data puts `Demo_202` first in baseline life expectancy and `Demo_001` last. The original course input is not included.

## Input format

Use a headerless, whitespace-separated file with a `Global` row first and 202 territory rows. Use underscores in multiword names and keep names within 63 bytes. Each row starts with the name, followed by 15 numbers in this order.

1. Baseline life expectancy
2. Air pollution, ambient PM2.5, ozone and household air pollution
3. Environmental and occupational risks combined, occupational risks, and unsafe water, sanitation and hygiene
4. Metabolic risks, dietary risks and high fasting plasma glucose
5. Tobacco, smoking, secondhand smoke and unsafe sex

## Known limitations

- Part 1 assumes the exact row count and order above. It prints two decimal places for questions 4 and 5, and its ordinal suffix helper omits the string terminator. GCC 15.1 reports two misleading indentation warnings with `-Wall`.
- Parts 2 and 3 copy the requested number of rows before checking that the request is valid. The built-in test for 203 results with 202 territories reads past the array. Bounds-checked builds stop here even if an ordinary build prints the expected error message.
- Input lengths and row counts are not safely enforced. Part 3 does not check whether the files opened successfully. Use only trusted, correctly formatted inputs.

## Project history

Enzo Rafael Chan and Aaron Daniel Go submitted this team project for Programming with Structured Data Types (CCPROG2) at De La Salle University in 2024. The team formulated Part 1's questions. Part 2 used a set assigned by the course, which Part 3 reused.

The C files are unchanged. The original headers `CHAN_GO-MP2.h` and `CHAN_GO-2.h` are stored as `CHAN_GO.h` in their respective directories to match the source includes. The README and synthetic input were added during archival review.

