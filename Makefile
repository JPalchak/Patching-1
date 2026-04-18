CC			= g++
OBJDIR	= obj
CFLAGS  = -std=gnu++0x -Wall -Werror -pedantic -pthread -Wno-error=int-to-pointer-cast
SRCDIR	= src
OUTDIR	= bin

OOBJ		= Parser.o Game.o

_DEPS		= Definitions.hpp Parser.hpp Game.hpp Location.hpp
DEPS    = $(patsubst %,$(SRCDIR)/%,$(_DEPS))

_OBJ		= $(OOBJ) Main.o
OBJ			= $(patsubst %,$(OBJDIR)/%,$(_OBJ))
_BENCH_OBJ	= $(OOBJ) Benchmark.o
BENCH_OBJ	= $(patsubst %,$(OBJDIR)/%,$(_BENCH_OBJ))

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp $(DEPS)
	$(CC) -c -o $@ $< $(CFLAGS)

$(OUTDIR)/Patcher: $(OBJ)
	$(CC) -o $@ $^ $(CFLAGS)

$(OUTDIR)/Benchmark: $(BENCH_OBJ)
	$(CC) -o $@ $^ $(CFLAGS)

.PHONY: clean check all benchmark

clean:
	rm -f $(OBJDIR)/*.o $(OUTDIR)/Patcher $(OUTDIR)/Benchmark $(OUTDIR)/Test

check: $(OUTDIR)/Patcher $(OUTDIR)/Test

benchmark: $(OUTDIR)/Benchmark
	$(OUTDIR)/Benchmark benchmarks/boards.txt 2
