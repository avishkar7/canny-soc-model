# Makefile for EECS222 A5 and later

SYSTEMC = /opt/pkg/systemc-2.3.3

INCLUDE = -I. -I$(SYSTEMC)/include
LIBRARY = $(SYSTEMC)/lib-linux64
SYSC_CFLAG = $(INCLUDE) -L$(LIBRARY) -Xlinker -R -Xlinker $(LIBRARY) -lsystemc
OPT	= -O2
#OPT	= -g

CC = g++
RM = rm -f

VIDEO	= EngPlaza
FRAMES	= $(VIDEO)[0-9][0-9][0-9]_edges.pgm
DIFFS	= $(VIDEO)[0-9][0-9][0-9]_edges_diff.pgm

EXE =	canny

all: $(EXE)

clean:
	$(RM) $(EXE)
	$(RM) *.bak *~
	$(RM) *.o *.ti gmon.out
	$(RM) $(IMG_OUT)
	$(RM) $(FRAMES)
	$(RM) $(DIFFS)

cleanall: clean
	$(RM) *.log

# Test bench model in SystemC

canny: canny.cpp
	$(CC) $(SYSC_CFLAG) $(OPT) $< -o $@

test: canny video/$(FRAMES)
	ulimit -s 128000; ./$<
	for f in video/$(FRAMES); do \
		./ImageDiff `basename $$f` $$f `basename $$f .pgm`_diff.pgm; \
	done

# EOF
