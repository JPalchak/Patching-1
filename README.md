### Puzzle solver for https://yppedia.puzzlepirates.com/Patching
A basic solver which will calculate the best move (it thinks) using multi threaded random simulations to gather the longest path.
Discussion thread https://bot-supply.com/forum/development/13919-patching-bot-logic-[c-].html

### Building (Windows / Linux)
On Windows, install Cygwin with the `make`, `gcc-g++`, and `binutils` packages.
To build this you will need to run ```make``` within the root directory.

### How to use
Inputting parameters into the program will appear to be complicated.
You will need to look at ```Definitions.hpp``` and lookup pieces of your board according to it to find the corresponding character representation.

For example, imagine you have the piece
![banner](http://i.imgur.com/dB3zN31.png)
This piece is considered a ```SPOOL_LEFT``` (read the comments and illustrations in ```Definitions.hpp```).

The define in ```Definitions.hpp``` tells us that this piece has a character representation of ```'A'```.
```
#define SPOOL_LEFT 0              // --0-      // A
```
Please note that the conversion from visual to textual can be quite confusing for the human brain the way I have done it so expect to make mistakes the first time you try to use this program.

Here is an example of parsing an entire board:
Visual representation

![banner](http://i.imgur.com/Jssxw37.jpg)

Character representation
```
IIIIIII
IOYPONI
IMPFZYI
INYPMAI
IYNONMI
IIIIIII
```

Program input
```
IIIIIIIIOYPONIIMPFZYIINYPMAIIYNONMIIIIIIII
```

Example output
```
IIIIIIIIOYPONIIMPFZYIINYPMAIIYNONMIIIIIIII
main() : creating thread, 0
5
IIIIIIIIPOPOOIIMOFZYIIZZMMAIIMPNMZIIIIIIII
7
IIIIIIIINPPYOIIYNFPNIINMMMAIIZZOPZIIIIIIII
9
IIIIIIIIMPOMZIIPNFMPIIMYYYAIIYOPMMIIIIIIII
11
IIIIIIIIOPOOMIIPNFMZIIZMPYAIIMYNYMIIIIIIII
```
Input to the program a series of 42 alphabetical characters to represent the board state.
Boards can also be provided as 42 whitespace-separated piece tokens. This tokenized format supports the four-way cross piece as `AA`, which cannot be represented unambiguously in the original compact 42-character format.

The program will continuously apply random moves to find better solutions on the go. Boards are printed as whitespace-separated piece tokens, using `AA` for cross pieces.

### Benchmarking
The `benchmarks` folder contains boards to test with:

```
benchmarks/boards.txt
```

To run the benchmark suite after building:

```
make benchmark
```

The benchmark executable runs each board for 2 seconds by default through the Makefile target.

To run it directly with a board file and seconds per board:

```
bin/Benchmark benchmarks/boards.txt 2
```

On Windows/Cygwin, the executable may be named:

```
bin/Benchmark.exe benchmarks/boards.txt 2
```

The solver runs indefinitely by design, so the benchmark executable runs each board for the requested number of seconds and records the best score found during that window.

### Testing
There is no dedicated unit test suite yet. Use `make benchmark` as the current smoke test.
