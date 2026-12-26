CC = gcc
CFLAGS = -Wall -O2 -g

# FILE := $(shell read -p "Enter: " enter ; echo $${enter})
OBJDIR := build
# USAGE: foreach var,list,expression
SRCS	:= $(foreach d,$(wildcard */), $(wildcard $(d)*.c))
DIRS 	:= $(dir $(SRCS)) 
OBJS 	:= $(SRCS:.c=.o)
INCL	:= $(addprefix -I,$(DIRS)) 

main: main.c libmylib.a
	$(CC) $(CFLAGS) $(INCL) $< -L. -lmylib -o $@

libmylib.a: $(OBJS)
	ar rcs $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm libmylib.a main $(OBJS)
