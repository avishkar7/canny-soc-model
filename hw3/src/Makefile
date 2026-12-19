# Makefile for EECS 222, Assignment 3

SYSTEMC = /opt/pkg/systemc-2.3.3

INCLUDE = -I. -I$(SYSTEMC)/include
CFLAGS = -Wall -O2 $(INCLUDE)
LIBRARY = $(SYSTEMC)/lib-linux64
LFLAGS = -L$(LIBRARY) -Xlinker -R -Xlinker $(LIBRARY) -lsystemc

CC = g++
RM = rm -f

TARGET	= hw3
OFILES = main.o \
	mon.o \
	stim.o \
	mult.o        

all: $(TARGET)

test: hw3
	./hw3

clean:
	$(RM) *.o $(TARGET)


hw3: $(OFILES)
	$(CC) $^ $(LFLAGS) -o $@

main.o : main.cpp top.h stim.h mult.h mon.h
	$(CC) -c main.cpp $(CFLAGS) -o $@

stim.o : stim.cpp stim.h
	$(CC) -c stim.cpp $(CFLAGS) -o $@

mon.o : mon.cpp mon.h 
	$(CC) -c mon.cpp $(CFLAGS) -o $@

mult.o : mult.cpp mult.h
	$(CC) -c mult.cpp $(CFLAGS) -o $@
