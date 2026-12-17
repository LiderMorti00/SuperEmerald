# Build-time translation. See docs/localization.md.
#
#   make                    English ROM (pokeemerald.gba), the code's own text
#   make LANG_ROM=es        Spanish ROM (pokeemerald-es.gba), objects in build/emerald-es
#   make loc-dump           record every translatable string (run after an English build)
#   make loc-extract        loc-dump, then sync localization/text/**.csv with the code
#   make loc-stats          translation coverage
#   make loc-report LANG_ROM=es   list missing, stale and invalid translations
#
#   LOC_STRICT=1            missing or stale translations are errors

LOC_LANGUAGES := en es
LANG_ROM ?= en
ifeq ($(filter $(LANG_ROM),$(LOC_LANGUAGES)),)
  $(error Unknown LANG_ROM '$(LANG_ROM)'. Supported: $(LOC_LANGUAGES))
endif

LOC_TOOL      := python3 tools/loc/loc.py
LOC_DUMP_DIR  := $(BUILD_DIR)/loc/dump
LOC_BUILD_DIR := $(BUILD_DIR)/loc/$(LANG_ROM)
LOC_GAME_LANGUAGE_es := LANGUAGE_SPANISH

ifeq ($(LANG_ROM),en)
  LOC_SUFFIX        :=
  LOC_PREPROC_FLAGS :=
  LOC_CPPFLAGS      :=
else
  LOC_SUFFIX        := -$(LANG_ROM)
  LOC_PREPROC_FLAGS := -t $(LOC_BUILD_DIR)/strings
  LOC_CPPFLAGS      := -DGAME_LANGUAGE=$(LOC_GAME_LANGUAGE_$(LANG_ROM)) -DLOC_LANG_$(shell echo $(LANG_ROM) | tr a-z A-Z)=1
  # Translated graphics: preproc and scaninc read localization/graphics/<lang>/X
  # instead of X when it exists (see tools/loc_override.h).
  export LOC_OVERRIDE_DIR := localization/graphics/$(LANG_ROM)
endif

FILE_NAME := $(FILE_NAME)$(LOC_SUFFIX)

LOC_RULES := loc-dump loc-extract loc-stats loc-report clean-loc
RULES_NO_SCAN += $(LOC_RULES)
.PHONY: $(LOC_RULES)

# Tables for the translated build are made when the Makefile is read, so
# make sees them (and the objects that depend on them) before it starts.
ifneq ($(LANG_ROM),en)
ifeq (,$(filter $(LOC_RULES) clean tidy tidymodern generated clean-generated,$(MAKECMDGOALS)))
  $(foreach line,$(shell $(LOC_TOOL) generate --lang $(LANG_ROM) $(if $(filter 1,$(LOC_STRICT)),--strict) 2>&1 | sed "s/ /__SPACE__/g"),$(info $(subst __SPACE__, ,$(line))))
  ifneq ($(.SHELLSTATUS),0)
    $(error Translation tables for '$(LANG_ROM)' failed validation; see $(LOC_BUILD_DIR)/report.txt)
  endif
  -include $(LOC_BUILD_DIR)/deps.mk
endif
endif

# Runs preproc over every C and assembly source the way the build does,
# recording strings instead of compiling them.
loc-dump:
	@$(MAKE) -s generated
	@rm -rf $(LOC_DUMP_DIR) && mkdir -p $(LOC_DUMP_DIR)
	@printf '%s\n' $(C_SRCS) | xargs -P$$(nproc) -I{} sh -c '$(CPP) $(CPPFLAGS) {} | $(PREPROC) -i -g $(ASSETS_DIR_NAME) -x $(LOC_DUMP_DIR)/$$(echo {} | tr / _).tsv {} charmap.txt > /dev/null'
	@printf '%s\n' $(DATA_ASM_SRCS) $(C_ASM_SRCS) | xargs -P$$(nproc) -I{} sh -c '$(PREPROC) -s -x $(LOC_DUMP_DIR)/$$(echo {} | tr / _).tsv {} charmap.txt > /dev/null'
	@echo "loc-dump: $$(cat $(LOC_DUMP_DIR)/*.tsv | wc -l) strings recorded in $(LOC_DUMP_DIR)"

loc-extract: loc-dump
	$(LOC_TOOL) extract $(if $(filter 1,$(PRUNE)),--prune)

loc-stats:
	@$(LOC_TOOL) stats

loc-report:
	@$(LOC_TOOL) generate --lang $(if $(filter en,$(LANG_ROM)),es,$(LANG_ROM)) --report-only -v

clean-loc:
	rm -rf $(BUILD_DIR)/loc

# A translated graphic that is added or removed changes which file an object
# reads. scaninc records the candidate override files of every object in its
# .d (LOC_PROBE_*) and the ones that existed (LOC_FOUND_*); when that differs
# from what exists now, the .d is rescanned, which also deletes the object.
loc_diff = $(strip $(filter-out $1,$2) $(filter-out $2,$1))
loc_now = $(patsubst $(LOC_OVERRIDE_DIR)/%,%,$(wildcard $(addprefix $(LOC_OVERRIDE_DIR)/,$1)))
LOC_STALE_OBJS = $(foreach o,$(C_OBJS),$(if $(call loc_diff,$(LOC_FOUND_$(o)),$(call loc_now,$(LOC_PROBE_$(o)))),$(o)))
define LOC_RESCAN_RULE
ifneq ($(LOC_OVERRIDE_DIR),)
LOC_STALE := $$(LOC_STALE_OBJS)
ifneq ($$(LOC_STALE),)
$$(LOC_STALE:.o=.d): loc-rescan
endif
endif
endef
.PHONY: loc-rescan
loc-rescan:
