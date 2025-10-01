# ===== Macro & Assembler (ANSI C90) =====
# Build:   mingw32-make
# Run:     mingw32-make run ARGS="examples\inputs\test_ps.as"
# Clean:   mingw32-make clean

CC       = gcc
CSTD     = c90
CFLAGS   = -std=$(CSTD) -Wall -Wextra -pedantic -I./src
LDFLAGS  =

SRC_DIR  = src
OBJ_DIR  = build
BIN      = $(OBJ_DIR)\assembler.exe

SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# create .d dependency files (GCC)
DEPFLAGS = -MMD -MP
DEPS := $(OBJS:.o=.d)

.PHONY: all
all: $(BIN)

# link
$(BIN): $(OBJ_DIR) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(BIN) $(LDFLAGS)

# ensure build/ exists (Windows-safe)
$(OBJ_DIR):
	if not exist "$(OBJ_DIR)" mkdir "$(OBJ_DIR)"

# compile .c -> .o (DO NOT mkdir here!)
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

.PHONY: run
run: $(BIN)
	$(BIN) $(ARGS)

.PHONY: clean
clean:
	if exist "$(OBJ_DIR)" rmdir /S /Q "$(OBJ_DIR)"

# include header deps (silent if not created yet)
-include $(DEPS)


####################

# ========= Tests (super simple on Windows) =========
# Usage:
#   mingw32-make test INPUT=examples/inputs/test_ps.as NAME=test_ps

INPUT ?= examples/inputs/test_ps.as
NAME  ?= test_ps

IN_WIN := $(subst /,\,$(INPUT))

.PHONY: test
test: $(BIN)
	$(BIN) $(INPUT)
	@echo Comparing .ob...
	cmd /c fc "$(IN_WIN).ob" "examples\expected\$(NAME).ob"
	@echo Comparing .ent (if exists)...
	cmd /c if exist "examples\expected\$(NAME).ent" (fc "$(IN_WIN).ent" "examples\expected\$(NAME).ent") else (echo Skipping .ent compare - no expected file)
	@echo Comparing .ext (if exists)...
	cmd /c if exist "examples\expected\$(NAME).ext" (fc "$(IN_WIN).ext" "examples\expected\$(NAME).ext") else (echo Skipping .ext compare - no expected file)
	@echo All comparisons done.


.PHONY: test-all
test-all: $(BIN)
	@echo Running tests for all .as files under examples/inputs...
	powershell -NoProfile -Command "Get-ChildItem 'examples/inputs' -Filter '*.as' | ForEach-Object { \
		& '$(BIN)' $$_.FullName; \
		$$n  = [IO.Path]::GetFileNameWithoutExtension($$_.Name); \
		$$in = $$_.FullName; \
		if (Test-Path ('examples/expected/' + $$n + '.ob'))  { cmd /c fc ($$in + '.ob')  ('examples\\expected\\' + $$n + '.ob') } else { Write-Output '[OB]  skipping' }; \
		if (Test-Path ('examples/expected/' + $$n + '.ent')) { cmd /c fc ($$in + '.ent') ('examples\\expected\\' + $$n + '.ent') } else { Write-Output '[ENT] skipping' }; \
		if (Test-Path ('examples/expected/' + $$n + '.ext')) { cmd /c fc ($$in + '.ext') ('examples\\expected\\' + $$n + '.ext') } else { Write-Output '[EXT] skipping' } \
	}"
	@echo All test-all comparisons done.


.PHONY: test-all-cmd
test-all-cmd: $(BIN)
	@echo Running tests for all .as files under examples/inputs... (cmd)
	@for %%f in (examples\inputs\*.as) do ( \
		"$(BIN)" "%%f" && \
		for %%E in (ob ent ext) do ( \
			if exist "examples\expected\%%~nf.%%E" ( \
				cmd /c fc "%%f.%%E" "examples\expected\%%~nf.%%E" \
			) else ( \
				echo [%%E] skipping \
			) \
		) \
	)
	@echo All test-all-cmd comparisons done.

# format (אם יש לך clang-format)
.PHONY: fmt
fmt:
	@for %%f in ($(SRCS)) do if exist "%%f" clang-format -i "%%f" || echo skipping clang-format

# אריזה להגשה
PKG = macro-assembler-$(shell date +%Y%m%d)
.PHONY: pack
pack:
	@mkdir "$(PKG)" 2>NUL || rem
	@copy Makefile "$(PKG)" >NUL
	@xcopy /E /I /Y src "$(PKG)\src" >NUL
	@xcopy /E /I /Y examples "$(PKG)\examples" >NUL
	@tar -a -c -f "$(PKG).zip" "$(PKG)" && rmdir /S /Q "$(PKG)"
	@echo Created $(PKG).zip

.PHONY: help
help:
	@echo Targets:
	@echo   all / clean / run ARGS=...
	@echo   test NAME=... INPUT=...
	@echo   test-all   ^(PowerShell^)  ^|  test-all-cmd
	@echo   accept NAME=...   ^|  accept-all
	@echo   build-strict  ^|  fmt  ^|  pack
