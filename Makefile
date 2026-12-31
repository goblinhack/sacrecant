include build/Makefile.template

pre:
	@build/check_files.sh
	@build/ramdisk.py

TOP=$(shell pwd)
DIRS=src
FORMAT_DIRS=$(DIRS) \
		src/things \
		src/things/beams \
		src/things/boosts \
		src/things/boots \
		src/things/boss \
		src/things/buffs \
		src/things/debuffs \
		src/things/dungeon \
		src/things/effect \
		src/things/environ \
		src/things/food \
		src/things/fungus \
		src/things/internal \
		src/things/internal/cursor \
		src/things/internal/levels \
		src/things/internal/things \
		src/things/minion \
		src/things/mob \
		src/things/monst \
		src/things/player \
		src/things/potions \
		src/things/projectiles \
		src/things/rings \
		src/things/sacrifices \
		src/things/spells \
		src/things/staff \
		src/things/traps \
		src/things/treasure \
		src/things/wand \
		src/tests

tidy:
	$(foreach var,$(DIRS), $(MAKE) -C $(var) $(CORES) $@; )

format:
	(cd $(TOP)/src; $(TOP)/build/check_tps.sh)
	(cd $(TOP)/src; $(TOP)/build/check_sound.sh)
	$(foreach var,$(FORMAT_DIRS), (cd $(var); cp $(TOP)/.clang-format .) ;)
	$(foreach var,$(FORMAT_DIRS), (cd $(var); sh $(TOP)/build/shell_source.sh do) ;)
	$(foreach var,$(FORMAT_DIRS), (cd $(var); sh $(TOP)/build/tidy_source.sh do) ;)
	$(foreach var,$(FORMAT_DIRS), (cd $(var); sh $(TOP)/build/format.sh do) ;)

spell:
	-codespell src
	-cspell lint . 2>/dev/null | grep -v 3rd | grep "fix:" | sed 's/^.* - //g' | sort | uniq

cleanup:
	$(foreach var,$(DIRS), $(MAKE) -C $(var) $(CORES) $@; )

fixall: format tidy format cleanup spell

clean_files:
	@rm -rf data/sounds/
	@rm -rf data/gfx/
	@rm -rf appdata/$(TARGET)/stdout*
	@rm -rf appdata/$(TARGET)/stderr*
	@rm -f build.log
	@rm -f index.html
	@rm -f sacrecant-create-release.sh
	@rm -f $(TARGET)
	@rm -f $(TARGET).html
	@rm -f $(TARGET).zip
	@rm -f $(TARGET).js
	@rm -f $(TARGET).sh
	@rm -f $(TARGET).wasm
	@rm -rf $(TARGET).dsym
	@rm -f $(TARGET).exe

clean: clean_files
	$(foreach var,$(DIRS), $(MAKE) -C $(var) $@; )

clobber: clean

all: pre
	@$(foreach var,$(DIRS), $(MAKE) -C $(var) $(CORES) $@; )

#
# Installable packages, written to dist/. Build the game with ./RUNME first.
#
deb:
	@sh build/packaging/linux/deb.sh

snap:
	@sh build/packaging/linux/snap.sh

dmg:
	@sh build/packaging/macos/dmg.sh

flatpak:
	@sh build/packaging/flatpak/flatpak.sh

web:
	@sh build/packaging/web/package.sh

win-installer:
	@sh build/packaging/windows/installer.sh

.PHONY: all clean_files clean clobber format pre deb snap dmg win-installer flatpak web

.DEFAULT_GOAL := all
