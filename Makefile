CC      := gcc
CFLAGS  := -std=c11 -O2 -Wall -Wextra -Werror

GTK3_CFLAGS := $(shell pkg-config --cflags gtk+-3.0)
GTK3_LIBS   := $(shell pkg-config --libs gtk+-3.0)

GTK4_CFLAGS := $(shell pkg-config --cflags gtk4)
GTK4_LIBS   := $(shell pkg-config --libs gtk4)

ADW_CFLAGS  := $(shell pkg-config --cflags gtk4 libadwaita-1)
ADW_LIBS    := $(shell pkg-config --libs gtk4 libadwaita-1)

LIBEXEC := libexec
TARGETS := gtk-tester \
           $(LIBEXEC)/gtk-tester-gtk3 \
           $(LIBEXEC)/gtk-tester-gtk4 \
           $(LIBEXEC)/gtk-tester-adw

.PHONY: all clean run

all: $(TARGETS)

$(LIBEXEC):
	mkdir -p $(LIBEXEC)

gtk-tester: src/launcher.c
	$(CC) $(CFLAGS) $(GTK4_CFLAGS) -o $@ $< $(GTK4_LIBS)

$(LIBEXEC)/gtk-tester-gtk3: src/gtk3_test.c | $(LIBEXEC)
	$(CC) $(CFLAGS) $(GTK3_CFLAGS) -o $@ $< $(GTK3_LIBS)

$(LIBEXEC)/gtk-tester-gtk4: src/gtk4_test.c | $(LIBEXEC)
	$(CC) $(CFLAGS) $(GTK4_CFLAGS) -o $@ $< $(GTK4_LIBS)

$(LIBEXEC)/gtk-tester-adw: src/adw_test.c | $(LIBEXEC)
	$(CC) $(CFLAGS) $(ADW_CFLAGS) -o $@ $< $(ADW_LIBS)

run: all
	./gtk-tester

clean:
	rm -rf gtk-tester $(LIBEXEC)
