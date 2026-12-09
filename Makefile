# Makefile for P1

CC 		= g++
CFLAGS 	= -g -Wall -std=c++11
OBJS 	= main.o buildTree.o traversals.o
TARGET 	= P1

$(TARGET): $(OBJS)
	$(CC) -o $(TARGET) $(OBJS)

main.o:	main.cpp
	$(CC) $(CFLAGS) -c main.cpp

traversals.o: traversals.cpp
	$(CC) $(CFLAGS) -c traversals.cpp

buildTree.o: buildTree.cpp
	$(CC) $(CFLAGS) -c buildTree.cpp

clean:
	/bin/rm -f *.o $(TARGET)
