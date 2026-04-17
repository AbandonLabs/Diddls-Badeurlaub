CC     = g++
CFLAGS = -Wall -O2

# Installation paths — override with "make install PREFIX=/usr/local" if needed
PREFIX    = /usr
datadir   = $(PREFIX)/share
libexecdir = $(PREFIX)/libexec
SAVERDIR  = $(libexecdir)/xfce4-screensaver
DATADIR   = $(datadir)

PROG = diddl

SDL2_FLAGS   = $(shell sdl2-config --cflags --libs)
XFCONF_FLAGS = $(shell pkg-config --cflags --libs libxfconf-0 2>/dev/null)
HAS_XFCONF   = $(shell pkg-config --exists libxfconf-0 2>/dev/null && echo yes)

SRCS = src/main.cpp src/tarloader.c src/pngtexture.c \
       src/audio_source.cpp src/animation.cpp \
       src/renderable.cpp src/sprite.cpp \
       src/seabed_manager.cpp src/bubble.cpp \
       src/fish.cpp src/fish_manager.cpp \
       src/bubble_manager.cpp src/background_music.cpp \
       src/scene.cpp src/scene_manager.cpp \
       src/diddl_schwan.cpp src/diddl_fass.cpp \
       src/diddl_delphinschaukel.cpp src/diddl_palmenboot.cpp \
       src/diddl_logo.cpp src/diddl_trinkend.cpp src/diddl_uboot.cpp \
       src/diddl_fisch.cpp src/diddl_luftblase.cpp \
       src/diddl_fahrrad.cpp src/diddl_liebesboot.cpp \
       src/diddl_seenot.cpp src/diddl_ruderboot.cpp \
       src/diddl_delphinboot.cpp \
       src/mini_bubble.cpp src/mini_bubble_group.cpp src/mini_bubble_manager.cpp \
       src/frequencies.c

HEADS = src/tarloader.h src/pngtexture.h src/audio_source.h src/animation.h \
        src/renderable.h src/sprite.h src/seabed_manager.h \
        src/bubble.h src/fish.h src/fish_manager.h \
        src/bubble_manager.h src/background_music.h \
        src/scene.h src/scene_manager.h \
        src/diddl_schwan.h src/diddl_fass.h \
        src/diddl_delphinschaukel.h src/diddl_palmenboot.h \
        src/diddl_logo.h src/diddl_trinkend.h src/diddl_uboot.h \
        src/diddl_fisch.h src/diddl_luftblase.h \
        src/diddl_fahrrad.h src/diddl_liebesboot.h src/diddl_seenot.h \
        src/diddl_ruderboot.h src/diddl_delphinboot.h \
        src/mini_bubble.h src/mini_bubble_group.h src/mini_bubble_manager.h \
        src/frequencies.h src/media.h src/settings.h src/platform.h

LIBS    = -lGL -lX11 -lpng -lopenal -lrt
DEFINES =

# xfconf: stores / loads all per-screensaver settings in the
# xfce4-screensaver channel under /screensavers/diddls-badeurlaub/.
# Settings are managed via the XFCE screensaver preferences UI.
ifeq ($(HAS_XFCONF),yes)
SRCS    += src/settings.cpp
LIBS    += $(XFCONF_FLAGS)
DEFINES += -DHAVE_XFCONF
endif

all: $(PROG)

$(PROG): $(SRCS) $(HEADS) Makefile media.tar
	$(CC) $(CFLAGS) $(DEFINES) -DDATADIR=\"$(DATADIR)\" -o $(PROG) $(SRCS) $(SDL2_FLAGS) $(LIBS)

media.tar:
	tar cf media.tar media/

# ---- Install ----
install: $(PROG) media.tar
	install -D -m 755 $(PROG)   $(DESTDIR)$(SAVERDIR)/diddl
	install -D -m 644 media.tar $(DESTDIR)$(DATADIR)/diddls-badeurlaub/media.tar
	install -d $(DESTDIR)$(DATADIR)/applications/screensavers
	sed 's|@SAVERDIR@|$(SAVERDIR)|g' diddls-badeurlaub.desktop \
		> $(DESTDIR)$(DATADIR)/applications/screensavers/diddls-badeurlaub.desktop
	chmod 644 $(DESTDIR)$(DATADIR)/applications/screensavers/diddls-badeurlaub.desktop
	install -D -m 644 diddls-badeurlaub.xml $(DESTDIR)$(DATADIR)/xscreensaver/config/diddls-badeurlaub.xml

uninstall:
	rm -f $(DESTDIR)$(SAVERDIR)/diddl
	rm -f $(DESTDIR)$(DATADIR)/diddls-badeurlaub/media.tar
	rmdir --ignore-fail-on-non-empty $(DESTDIR)$(DATADIR)/diddls-badeurlaub
	rm -f $(DESTDIR)$(DATADIR)/applications/screensavers/diddls-badeurlaub.desktop
	rm -f $(DESTDIR)$(DATADIR)/xscreensaver/config/diddls-badeurlaub.xml                                                                  
	rmdir --ignore-fail-on-non-empty $(DESTDIR)$(DATADIR)/xscreensaver/config                                                             
	rmdir --ignore-fail-on-non-empty $(DESTDIR)$(DATADIR)/xscreensaver    

clean:
	rm -f $(PROG)

distclean: clean
	rm -f media.tar
