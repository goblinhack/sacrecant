include ../build/Makefile.template

#
# For incremental builds, this is a lot faster
#
#ifeq ($(origin USE_PRECOMPILED),undefined)
#COMPILER_FLAGS+=-O0
#endif

NAME=sacrecant
BUILD_DIR=../.o
SCRIPT_DIR=../build/

TARGET_GAME=../$(NAME)$(EXE)
SRC_DIR=.

#
# To force clean and avoid "up to date" warning.
#
.PHONY: all clean clobber

all: $(TARGET_GAME)

# function to make object names from source files
# (changes suffix to .o, encodes directory names so subdirectories in build dir aren't necessary)
obj_name = $(addsuffix .o,$(subst /,__,$(subst ../,,$(basename $1))))

# recursively search all src/ subdirectories for cpp source files
CPP_SOURCES := $(subst ./,,$(shell find $(SRC_DIR) -name \*.cpp -not -path "*3rdparty*"))
HPP_SOURCES := $(subst ./,,$(shell find $(SRC_DIR) -name \*.hpp -not -path "*3rdparty*"))
CPP_SOURCES_TESTS := $(subst ./,,$(shell find $(SRC_DIR)/tests -name \*.cpp))
CPP_SOURCES_THINGS := $(subst ./,,$(shell find $(SRC_DIR)/things -name \*.cpp))
CPP_SOURCES_CORE := $(wildcard *.cpp)
CPP_3RD_PARTY_SOURCES := $(subst ./,,$(shell find $(SRC_DIR)/3rdparty -name \*.cpp))
ASM_SOURCES := $(wildcard *.S)

#
# Unity build of the many small things/ and tests/ files. Use UNITY=0 to compile them one by one.
#
UNITY ?= 1
UNITY_BATCH ?= 16
UNITY_DIR := $(BUILD_DIR)/unity

ifeq ($(UNITY),1)
ifeq ($(filter clean clobber,$(MAKECMDGOALS)),)
$(shell sh $(SCRIPT_DIR)unity.sh things $(UNITY_DIR) $(UNITY_BATCH))
$(shell sh $(SCRIPT_DIR)unity.sh tests $(UNITY_DIR) $(UNITY_BATCH))
endif
UNITY_SOURCES := $(wildcard $(UNITY_DIR)/*.cpp)
UNITY_OBJS := $(UNITY_SOURCES:.cpp=.o)
CPP_SOURCES_THINGS := $(filter things/boss/% things/spells/%,$(CPP_SOURCES_THINGS))
CPP_SOURCES_TESTS :=
endif

SOURCES := $(CPP_3RD_PARTY_SOURCES) $(CPP_SOURCES_CORE) $(CPP_SOURCES_THINGS) $(CPP_SOURCES_TESTS) $(ASM_SOURCES)

OBJECTS := $(call obj_name,$(SOURCES))
OBJECTS += $(subst $(BUILD_DIR)/,,$(UNITY_OBJS))
OBJ_FILES := $(addprefix $(BUILD_DIR)/,$(OBJECTS))

DEP_FILES := $(OBJ_FILES:.o=.d)
DEP_FLAGS = -MMD -MP

#
# -isystem ignores header files for clang tidy
#
CFLAGS := -I. -isystem $(SDL2_INC_PATH) $(COMPILER_FLAGS) $(COMPILER_WARNINGS) $(DEP_FLAGS)

$(BUILD_DIR): ; mkdir -p $(BUILD_DIR)
$(OBJ_FILES): | $(BUILD_DIR)

# custom compile command for each source file needed because object file
# base names don't match source files that were in src/ subdirectories

PRECOMPILED_H := precompiled.hpp
PRECOMPILED_H_OBJ := $(PRECOMPILED_H).gch

#
# Must use the same flags as normal .cpp files for precompiled
#
# clang (and em++) can instantiate the headers' templates once, in the PCH, instead of in every file
PCH_FLAGS :=
ifneq ($(filter clang em++,$(CHOSEN_COMPILER)),)
PCH_FLAGS += -fpch-instantiate-templates
endif

$(PRECOMPILED_H_OBJ): $(PRECOMPILED_H) $(filter-out my_build.hpp,$(HPP_SOURCES))
		$(CC) $(CFLAGS) $(PCH_FLAGS) -c -o $@ $<

#
# Precompiled headers are good for the initial build, but after that it
# is faster to use dependencies
#
ifeq ($(origin USE_PRECOMPILED),undefined)

$(foreach x,$(CPP_SOURCES_CORE),\
$(eval $(BUILD_DIR)/$(call obj_name,$x): $x ;\
  $(CC) $(CFLAGS) -c -o $$@ $$<))

else

$(foreach x,$(CPP_SOURCES_CORE),\
$(eval $(BUILD_DIR)/$(call obj_name,$x): $x $(PRECOMPILED_H_OBJ) ;\
  $(CC) -include $(PRECOMPILED_H) $(CFLAGS) -c -o $$@ $$<))

endif

$(foreach x,$(CPP_SOURCES_THINGS),\
$(eval $(BUILD_DIR)/$(call obj_name,$x): $x $(PRECOMPILED_H_OBJ) ;\
  $(CC) -include $(PRECOMPILED_H) $(CFLAGS) -c -o $$@ $$<))

$(foreach x,$(CPP_SOURCES_TESTS),\
$(eval $(BUILD_DIR)/$(call obj_name,$x): $x $(PRECOMPILED_H_OBJ) ;\
  $(CC) -include $(PRECOMPILED_H) $(CFLAGS) -c -o $$@ $$<))

$(UNITY_OBJS): %.o: %.cpp $(PRECOMPILED_H_OBJ)
	$(CC) -include $(PRECOMPILED_H) $(CFLAGS) -c -o $@ $<

$(foreach x,$(CPP_3RD_PARTY_SOURCES),\
$(eval $(BUILD_DIR)/$(call obj_name,$x): $x ;\
  $(CC) $(CFLAGS) -c -o $$@ $$<))

$(foreach x,$(ASM_SOURCES),\
$(eval $(BUILD_DIR)/$(call obj_name,$x): $x ;\
  $(CC) $(CFLAGS) -c -o $$@ $$<))

# use file list instead of wildcard for link command so we don't accidentally
# link with old object files for removed source files
ifeq ($(origin MINGW),undefined)
$(TARGET_GAME): $(OBJ_FILES)
	cd $(BUILD_DIR); $(CC) $(OBJECTS) $(LDLIBS) $(LDFLAGS) -o $(TARGET_GAME)
else
$(TARGET_GAME): $(OBJ_FILES)
	# work around too many files on mingw
	ar rcs $(BUILD_DIR)/1.a  \
		$(shell echo $(OBJECTS) | sed 's/ /\n/g' | grep -v main.o | sed -n '1,300p' | sed "s;^;$(BUILD_DIR)\/;g" | paste -sd " " -) 
	ar rcs $(BUILD_DIR)/2.a  \
		$(shell echo $(OBJECTS) | sed 's/ /\n/g' | grep -v main.o | sed -n '301,600p' | sed "s;^;$(BUILD_DIR)\/;g" | paste -sd " " -) 
	ar rcs $(BUILD_DIR)/3.a  \
		$(shell echo $(OBJECTS) | sed 's/ /\n/g' | grep -v main.o | sed -n '601,900p' | sed "s;^;$(BUILD_DIR)\/;g" | paste -sd " " -) 
	cd $(BUILD_DIR); $(CC) \
		$(BUILD_DIR)/main.o \
		$(BUILD_DIR)/1.a \
		$(BUILD_DIR)/2.a \
		$(BUILD_DIR)/3.a \
		$(LDLIBS) $(LDFLAGS) -o $(TARGET_GAME)
endif

#####################################################
# to show options:
# clang-tidy checks=* -list-checks
#
#	NOTE: Use these defines to avoid clang changing an area of code
#			xxx // NOLINT
#			// NOLINTBEGIN
#			xxx
#			// NOLINTEND
#####################################################
tidy:
	$(foreach x,$(CPP_SOURCES_CORE),\
		echo "Running tidy on $x..." ; \
		clang-tidy \
			-fix \
			-fix-errors \
			-fix-notes \
			--quiet \
			--system-headers=0 \
			-header-filter="*.hpp" \
			-checks="-*,\
			readability-*,\
			bugprone-*,\
			clang-analyzer-*,\
			cppcoreguidelines-*,\
			google-*,\
			hicpp-*,\
			misc-*,\
			modernize-*,\
			conc*,\
			cert*,\
			performance-*"\
			-header-filter=".*" \
			$x -- $(CFLAGS); \
	)


cleanup:
	git checkout 3rdparty
	$(SCRIPT_DIR)/splat "if (g == nullptr) {" "if (g == nullptr) [[unlikely]] {" "*pp" do
	$(SCRIPT_DIR)/splat "if (v == nullptr) {" "if (v == nullptr) [[unlikely]] {" "*pp" do
	$(SCRIPT_DIR)/splat "if (l == nullptr) {" "if (l == nullptr) [[unlikely]] {" "*pp" do
	$(SCRIPT_DIR)/splat "if (t == nullptr) {" "if (t == nullptr) [[unlikely]] {" "*pp" do
	$(SCRIPT_DIR)/splat "if (ext == nullptr) {" "if (ext == nullptr) [[unlikely]] {" "*pp" do
	$(SCRIPT_DIR)/splat "if (player == nullptr) {" "if (player == nullptr) [[unlikely]] {" "*pp" do
	$(SCRIPT_DIR)/splat "if (tp == nullptr) {" "if (tp == nullptr) [[unlikely]] {" "*pp" do
	$(SCRIPT_DIR)/splat "if (0)" "if (compiler_unused)" "*pp" do
	$(SCRIPT_DIR)/splat "1 \|\| compiler_unused" "compiler_unused" "*pp" do
	$(SCRIPT_DIR)/splat "Gamep *\/\*g\*\/" "Gamep g" "*pp" do
	$(SCRIPT_DIR)/splat "Levelsp *\/\*v\*\/" "Levelsp v" "*pp" do
	$(SCRIPT_DIR)/splat "Levelp *\/\*l\*\/" "Levelp l" "*pp" do
	$(SCRIPT_DIR)/splat "Widp *\/\*w\*\/" "Widp w" "*pp" do
	$(SCRIPT_DIR)/splat "int *\/\*x\*\/" "int x" "*pp" do
	$(SCRIPT_DIR)/splat "int *\/\*y\*\/" "int y" "*pp" do
	$(SCRIPT_DIR)/splat "uint32_t *\/\*button\*\/" "uint32_t button" "*pp" do
	$(SCRIPT_DIR)/splat "level_is_\([a-z0-9_]*\)(g, v, l, p) != nullptr" "level_is_\1_bool(g, v, l, p)" "*pp" do
	$(SCRIPT_DIR)/splat "empty() != 0u" "empty()" "*pp" do
	$(SCRIPT_DIR)/splat "level_is_\([a-z0-9_]*\)(g, v, l, \(.*\)) != nullptr" "level_is_\1_bool(g, v, l, \2)" "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *AnimIndex *>" "(AnimIndex) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *bool *>" "(bool) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *char \* *>" "(char \*) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *char *>" "(char) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *const uint8_t \* *>" "(const uint8_t \*) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *const void \* *>" "(const void \*) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *Cost *>" "(Cost) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *double *>" "(double) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *f16 *>" "(f16) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *FboEnum *>" "(FboEnum) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *float *>" "(float) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *Gamep *>" "(Gamep) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *GLdouble *>" "(GLdouble) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *GLenum *>" "(GLenum) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *GLshort *>" "(GLshort) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *GLsizei *>" "(GLsizei) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *GLsizeiptr *>" "(GLsizeiptr) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *GLuint *>" "(GLuint) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *int \* *>" "(int \*) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *int *>" "(int) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *int16_t *>" "(int16_t) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *int8_t *>" "(int8_t) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *intptr_t *>" "(intptr_t) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *is_join_enum *>" "(is_join_enum) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *LevelArrIdx *>" "(LevelArrIdx) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *Levelsp *>" "(Levelsp) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *long *>" "(long) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *MapZDepthType *>" "(MapZDepthType) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *my_size_t *>" "(my_size_t) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *ptrdiff_t *>" "(ptrdiff_t) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *SDL_Keycode *>" "(SDL_Keycode) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *SDL_Scancode *>" "(SDL_Scancode) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *short *>" "(short) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *size_t *>" "(size_t) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *ThingAnimType *>" "(ThingAnimType) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *ThingDmapId *>" "(ThingDmapId) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *ThingEnvironType *>" "(ThingEnvironType) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *ThingEventType *>" "(ThingEventType) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *ThingExtId *>" "(ThingExtId) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *Thingp *>" "(Thingp) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *ThingStatType *>" "(ThingStatType) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *TileIndex *>" "(TileIndex) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *TileTexIndex *>" "(TileTexIndex) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *TpId *>" "(TpId) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *Tpp *>" "(Tpp) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *ts_t *>" "(ts_t) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *Uint16 *>" "(Uint16) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *uint16_t *>" "(uint16_t) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *Uint32 *>" "(Uint32) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *uint32_t \* *>" "(uint32_t \*) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *uint32_t *>" "(uint32_t) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *uint64_t *>" "(uint64_t) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *uint8_t \* *>" "(uint8_t \*) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *uint8_t *>" "(uint8_t) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *uintptr_t *>" "(uintptr_t) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *unsigned char *>" "(unsigned char) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *unsigned int *>" "(unsigned int) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *void \* *>" "(void \*) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *wid_keyboard_ctx \* *>" "(wid_keyboard_ctx \*) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *wid_mode *>" "(wid_mode) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *Widp *>" "(Widp) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast< *WornType *>" "(WornType) " "*pp" do
	$(SCRIPT_DIR)/splat "static_cast<void \*>" "(void \*) " "*pp" do
	$(SCRIPT_DIR)/splat-del "include.*SDL" "*cpp" do 
	$(SCRIPT_DIR)/splat-del "include.*OpenGL" "*cpp" do
	$(SCRIPT_DIR)/splat "<_" "<" "*cpp" do

.PHONY: format tidy cleanup

clean:
	@rm -f $(TARGET_GAME) ../stdout.txt ../stderr.txt
	@rm -f $(BUILD_DIR)/*.o
	@rm -f $(BUILD_DIR)/*.d
	@rm -f $(BUILD_DIR)/*.gch
	@rm -rf $(UNITY_DIR)
	@rm -f $(BUILD_DIR)/test-tmp-file
	@([ -d "$(BUILD_DIR)" ] && rmdir $(BUILD_DIR) 2>/dev/null) || true

clobber: clean
	@rm -f ramdisk_data.cpp $(wildcard ramdisk_data*.S) $(wildcard *.gch)

# delete corresponding object file if dependency file needs regeneration
$(BUILD_DIR)/%.d: ; @rm -f "$(@:.d=.o)"

# include all dependency files
-include $(DEP_FILES)
