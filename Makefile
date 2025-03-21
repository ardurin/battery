OBJECTS = dbus.o main.o
NAME = battery

INCLUDE=$(shell pkgconf --cflags dbus-1)

$(NAME): $(OBJECTS)
	cc -flto -o $@ $^ -ldbus-1

%.o: src/%.c
	cc -c $(INCLUDE) -flto -O2 -o $@ -Wall -Wextra $<

clean:
	rm -f $(NAME) $(OBJECTS)
