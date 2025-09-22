APP_NAME      := 3DViewer
BUILD_DIR     := build
DIST_DIR      := dist
DOCS_DIR      := docs
TEST_DIR      := tests

UNAME_S       := $(shell uname -s)
QMAKE         := $(shell command -v qmake6 2>/dev/null || command -v qmake-qt6 2>/dev/null || command -v qmake-qt5 2>/dev/null || command -v qmake 2>/dev/null || ls -d $$HOME/Qt/*/macos/bin/qmake 2>/dev/null | head -n1 || ls -d $$HOME/Qt/*/gcc_64/bin/qmake 2>/dev/null | head -n1)
MAKE          ?= make
CLANG_FORMAT  := $(shell command -v clang-format 2>/dev/null)
CPPCHECK      := $(shell command -v cppcheck 2>/dev/null)
LCOV          := $(shell command -v lcov 2>/dev/null)
GENHTML       := $(shell command -v genhtml 2>/dev/null)
DOXYGEN       := $(shell command -v doxygen 2>/dev/null)

PRO_FILE      ?= $(firstword $(wildcard *.pro))

ifeq ($(UNAME_S),Darwin)
  APP_BUNDLE    := $(BUILD_DIR)/$(APP_NAME).app
  RUN_TARGET    := $(APP_BUNDLE)/Contents/MacOS/$(APP_NAME)
  INSTALL_PATH  := $(DIST_DIR)/$(APP_NAME).app
  OPEN_CMD      := open "$(INSTALL_PATH)"
  LEAKS_TOOL    := leaks
  DOCS_OPEN     := open
else
  RUN_TARGET    := $(BUILD_DIR)/$(APP_NAME)
  INSTALL_PATH  := $(DIST_DIR)/$(APP_NAME)
  OPEN_CMD      := "$(INSTALL_PATH)"
  LEAKS_TOOL    := valgrind
  DOCS_OPEN     := xdg-open
endif

CXXFLAGS_COV  := -O0 -g --coverage -fprofile-arcs -ftest-coverage
LDFLAGS_COV   := --coverage 

CXX           ?= c++
QT_VERSION    := $(shell [ -n "$(QMAKE)" ] && "$(QMAKE)" -query QT_VERSION 2>/dev/null)
QT_MAJOR      := $(firstword $(subst ., ,$(QT_VERSION)))
QT_PREFIX     := $(shell [ -n "$(QMAKE)" ] && "$(QMAKE)" -query QT_INSTALL_PREFIX 2>/dev/null)
QT_INC        := $(shell [ -n "$(QMAKE)" ] && "$(QMAKE)" -query QT_INSTALL_HEADERS 2>/dev/null)
QT_LIB        := $(shell [ -n "$(QMAKE)" ] && "$(QMAKE)" -query QT_INSTALL_LIBS 2>/dev/null)

ifeq ($(UNAME_S),Darwin)
  QT_LIBS     := -F"$(QT_LIB)" -framework QtCore -framework QtGui -framework QtConcurrent
  MEMCHECK_CMD = leaks -atExit --
  LDFLAGS_TEST ?= -Wl,-rpath,"$(QT_LIB)"
else
  QT_LIBS     := -L"$(QT_LIB)" -lQt$(QT_MAJOR)Core -lQt$(QT_MAJOR)Gui -lQt$(QT_MAJOR)Concurrent
  MEMCHECK_CMD = valgrind --tool=memcheck --leak-check=full \
               --track-origins=yes --show-leak-kinds=all
  LDFLAGS_TEST ?= -Wl,-rpath,"$(QT_LIB)"
  LDFLAGS_COV += -lgcov
endif

GTEST_LIBS    ?= -lgtest -lgtest_main -lpthread
TEST_BIN      := $(TEST_DIR)/tests
TEST_SOURCES  := $(wildcard $(TEST_DIR)/test_*.cpp)
CORE_SOURCES  := parser/parser.cpp objloader/objloader.cpp affine_transformer/affine_transformer.cpp model/model.cpp
CORE_SOURCES  += $(wildcard command/*.cpp)
TEST_OBJS     := $(patsubst $(TEST_DIR)/%.cpp,$(BUILD_DIR)/tests/%.o,$(TEST_SOURCES))
CORE_OBJS     := $(patsubst %.cpp,$(BUILD_DIR)/tests/%.o,$(CORE_SOURCES))

CXXFLAGS_TEST ?= -std=c++20 -O2 -g -I. \
                 -I"$(QT_PREFIX)/include" \
                 -I"$(QT_INC)" -I"$(QT_INC)/QtCore" -I"$(QT_INC)/QtGui" -I"$(QT_INC)/QtConcurrent" -I"$(QT_INC)/QtOpenGL" -I"$(QT_INC)/QtOpenGLWidgets" \
                 -fPIC

ifeq ($(UNAME_S),Darwin)
  CXXFLAGS_TEST += -F"$(QT_LIB)" \
                   -I"$(QT_LIB)/QtCore.framework/Headers" \
                   -I"$(QT_LIB)/QtGui.framework/Headers" \
                   -I"$(QT_LIB)/QtConcurrent.framework/Headers" \
                   -I"$(QT_LIB)/QtOpenGL.framework/Headers" \
                   -I"$(QT_LIB)/QtOpenGLWidgets.framework/Headers"
endif

.PHONY: all gui run install uninstall clean dist dvi test gcov_report format check memcheck cppcheck rebuild help check_qt

all: gui gcov_report

$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/Makefile: $(BUILD_DIR)
	@if [ -z "$(PRO_FILE)" ]; then \
		echo "ERROR: .pro файл не найден в корне. Добавь 3DViewer.pro."; \
		exit 1; \
	fi
	@if [ -z "$(QMAKE)" ]; then \
		echo "ERROR: qmake не найден. Установи Qt и добавь qmake в PATH или вызови: make QMAKE=/path/to/qmake"; \
		exit 1; \
	fi
	@echo ">> qmake: $$($(QMAKE) -v | head -1)"
	@cd $(BUILD_DIR) && "$(QMAKE)" CONFIG+=release "../$(PRO_FILE)"

gui: $(BUILD_DIR)/Makefile
	@$(MAKE) -C $(BUILD_DIR)
ifneq ($(UNAME_S),Darwin)
	@if [ -f run_3dviewer.sh ]; then chmod 777 run_3dviewer.sh && ./run_3dviewer.sh; fi
endif

run:
	@echo ">> Running: $(RUN_TARGET)"
ifeq ($(UNAME_S),Darwin)
	@"$(RUN_TARGET)" || true
else
	@if [ -f run_3dviewer.sh ]; then chmod 777 run_3dviewer.sh && ./run_3dviewer.sh; fi
endif

install: gui dvi
	@rm -rf "$(DIST_DIR)"
	@mkdir -p "$(DIST_DIR)"
ifeq ($(UNAME_S),Darwin)
	@cp -R "$(APP_BUNDLE)" "$(DIST_DIR)/"
else
	@install -m 755 "$(RUN_TARGET)" "$(DIST_DIR)/"
endif
	@if [ -d "objects" ]; then cp -R objects "$(DIST_DIR)/" ; fi
	@mkdir -p "$(DIST_DIR)/records/gif" "$(DIST_DIR)/records/jpeg"
	@if [ -d "$(DOCS_DIR)" ]; then cp -R "$(DOCS_DIR)" "$(DIST_DIR)/" ; fi
	@echo ">> Installed to: $(DIST_DIR)"

uninstall:
	@rm -rf "$(DIST_DIR)"
	@rm -rf "$(DOCS_DIR)"
	@echo ">> Uninstalled: $(DIST_DIR) and $(DOCS_DIR) removed"

dvi:
	@if [ -n "$(DOXYGEN)" ] && [ -f Doxyfile ]; then \
		echo ">> Generating docs via doxygen"; \
		rm -rf "$(DOCS_DIR)"; \
		mkdir -p "$(DOCS_DIR)"; \
		"$(DOXYGEN)" Doxyfile; \
		if [ -d html ]; then \
			mv html/* "$(DOCS_DIR)/" 2>/dev/null || true; \
			rmdir html 2>/dev/null || true; \
		fi; \
		if [ -d latex ]; then \
			mv latex "$(DOCS_DIR)/" 2>/dev/null || true; \
		fi; \
		echo ">> Documentation generated in $(DOCS_DIR)/"; \
		if [ -f "$(DOCS_DIR)/index.html" ]; then \
			echo ">> Opening documentation..."; \
			$(DOCS_OPEN) "$(DOCS_DIR)/index.html" 2>/dev/null || true; \
		fi; \
	else \
		echo "ERROR: doxygen not found or no Doxyfile. Install doxygen: sudo apt-get install doxygen"; \
		echo "Create Doxyfile with: doxygen -g"; \
		exit 1; \
	fi

dist: clean
	@mkdir -p "$(DIST_DIR)"
	@NAME="$(APP_NAME)_$$(date +%Y%m%d_%H%M%S)_$$(git rev-parse --short HEAD 2>/dev/null || echo local)"; \
	echo ">> Creating tarball: $$NAME.tar.gz"; \
	$(MAKE) dvi >/dev/null 2>&1 || true; \
	tar --exclude="$(BUILD_DIR)" --exclude="$(DIST_DIR)" --exclude="coverage" \
	    --exclude=".git" --exclude=".DS_Store" \
	    -czf "$(DIST_DIR)/$$NAME.tar.gz" . $(DOCS_DIR) 2>/dev/null || \
	tar --exclude="$(BUILD_DIR)" --exclude="$(DIST_DIR)" --exclude="coverage" \
	    --exclude=".git" --exclude=".DS_Store" \
	    -czf "$(DIST_DIR)/$$NAME.tar.gz" .
	@echo ">> Done: $(DIST_DIR)"

check_qt:
	@if [ -z "$(QMAKE)" ]; then echo "ERROR: qmake не найден. Укажи QMAKE=/path/to/qmake"; exit 1; fi
	@if [ -z "$(QT_INC)" ] || [ -z "$(QT_LIB)" ] || [ -z "$(QT_PREFIX)" ]; then echo "ERROR: не удалось получить пути Qt (QT_INSTALL_*)."; exit 1; fi

$(BUILD_DIR)/tests/%.o: $(TEST_DIR)/%.cpp | check_qt
	@mkdir -p "$(dir $@)"
	@$(CXX) $(CXXFLAGS_TEST) -c "$<" -o "$@"

$(BUILD_DIR)/tests/%.o: %.cpp | check_qt
	@mkdir -p "$(dir $@)"
	@$(CXX) $(CXXFLAGS_TEST) -c "$<" -o "$@"

$(TEST_BIN): $(TEST_OBJS) $(CORE_OBJS) | check_qt
	@$(CXX) $^ -o "$@" $(QT_LIBS) $(GTEST_LIBS) $(LDFLAGS_TEST)

test: $(TEST_BIN)
	@echo ">> Running tests"
	@"$(TEST_BIN)"

gcov_report_macos:
	@if [ ! -d "$(TEST_DIR)" ]; then echo "No 'tests/' directory. Skipping coverage."; exit 0; fi
	@rm -rf coverage *.gcno *.gcda *.info || true
	@$(MAKE) LDFLAGS_TEST="$(LDFLAGS_TEST) $(LDFLAGS_COV)" CXXFLAGS_TEST="$(CXXFLAGS_TEST) $(CXXFLAGS_COV)" $(TEST_BIN)
	@echo ">> Running tests (coverage)..."
	@if [ "$(UNAME_S)" = "Darwin" ]; then \
		DYLD_FRAMEWORK_PATH="$(QT_LIB)" DYLD_LIBRARY_PATH="$(QT_LIB)" "$(TEST_BIN)" || true; \
	else \
		"$(TEST_BIN)" || true; \
	fi
	@if [ -z "$(LCOV)" ] || [ -z "$(GENHTML)" ]; then \
		echo "lcov/genhtml not found. On macOS: brew install lcov. Skipping HTML."; \
		exit 0; \
	fi
	@GCOV_TOOL=$$(command -v llvm-cov >/dev/null 2>&1 && echo "llvm-cov gcov" || echo "gcov"); \
	LCOV_FLAGS="--gcov-tool \"$$GCOV_TOOL\" --rc derive_function_end_line=0 --ignore-errors mismatch,inconsistent,empty,usage"; \
	mkdir -p coverage; \
	sh -c "\"$(LCOV)\" $$LCOV_FLAGS --capture --directory . --base-directory . --no-external --output-file coverage/coverage.raw.info >/dev/null"; \
	sh -c "\"$(LCOV)\" $$LCOV_FLAGS --remove coverage/coverage.raw.info \
	          '*/Qt*.framework/*' '*/Qt/*' '/System/*' '/Library/*' '/usr/*' \
	          '*/XcodeDefault.xctoolchain/*' '*/SDKs/*' \
	          '*/tests/*' '*/model/*' '*/command/*' \
	          '*/view/*' '*/controller/*' '*/glwidget/*' '*/scope_timer/*' \
	          '*.h' '*/main.cpp' \
	          --output-file coverage/coverage.info >/dev/null"; \
	"$(GENHTML)" coverage/coverage.info --output-directory coverage >/dev/null; \
	echo ">> Coverage report: coverage/index.html"
	@echo ">> open report"
	@open coverage/index.html

gcov_report_linux:
	@if [ ! -d "$(TEST_DIR)" ]; then echo "Нет директории 'tests/'. Пропускаю покрытие."; exit 0; fi
	@echo "Генерация отчета о покрытии..."
	@rm -rf coverage_3dviewer *.gcno *.gcda *.info || true
	@echo ">> Очистка старых объектных файлов с покрытием..."
	@find $(BUILD_DIR)/tests -name "*.o" -delete 2>/dev/null || true
	@$(MAKE) clean_coverage_objs
	@echo ">> Компиляция тестов с флагами покрытия..."
	@$(MAKE) LDFLAGS_TEST="$(LDFLAGS_TEST) $(LDFLAGS_COV)" CXXFLAGS_TEST="$(CXXFLAGS_TEST) $(CXXFLAGS_COV)" $(TEST_BIN)
	@echo ">> Запуск тестов с покрытием..."
	@if [ ! -f "$(TEST_BIN)" ]; then echo "ОШИБКА: Тестовый бинарный файл $(TEST_BIN) не найден"; exit 1; fi
	@LD_LIBRARY_PATH="$(QT_LIB):$LD_LIBRARY_PATH" "$(TEST_BIN)" || true
	@echo ">> Проверка наличия .gcda файлов..."
	@GCDA_COUNT=$(find . -name "*.gcda" | wc -l); \
	echo "Найдено .gcda файлов: $GCDA_COUNT"; \
	if [ $GCDA_COUNT -eq 0 ]; then \
		echo "ОШИБКА: .gcda файлы не созданы. Проверьте компиляцию с флагами покрытия."; \
		echo "Проверьте флаги компилятора:"; \
		echo "CXXFLAGS_TEST: $(CXXFLAGS_TEST) $(CXXFLAGS_COV)"; \
		echo "LDFLAGS_TEST: $(LDFLAGS_TEST) $(LDFLAGS_COV)"; \
		find . -name "*.gcno" -exec ls -la {} \; || echo "Нет .gcno файлов"; \
		exit 1; \
	fi
	@if [ -z "$(LCOV)" ] || [ -z "$(GENHTML)" ]; then \
		echo "lcov или genhtml не найдены. Установите: sudo apt-get install lcov"; \
		exit 0; \
	fi
	@mkdir -p coverage_3dviewer
	@echo ">> Генерация отчета lcov..."
	@$(LCOV) --capture --directory . --base-directory . --output-file coverage_3dviewer.info \
		--ignore-errors unused,empty,mismatch,inconsistent,negative \
		--rc lcov_branch_coverage=1 --rc geninfo_unexecuted_blocks=1
	@echo ">> Фильтрация отчета (только affine_transformer, objloader, parser)..."
	@$(LCOV) --extract coverage_3dviewer.info \
		'*/affine_transformer/*' '*/objloader/*' '*/parser/*' \
		--output-file coverage_3dviewer_filtered.info \
		--ignore-errors unused,empty,mismatch,inconsistent,negative
	@$(GENHTML) coverage_3dviewer_filtered.info --output-directory coverage_3dviewer \
		--ignore-errors unused,empty,mismatch,inconsistent,negative \
		--title "3DViewer Coverage Report" --branch-coverage
	@echo "Отчет о покрытии находится в coverage_3dviewer/index.html"
	@$(DOCS_OPEN) coverage_3dviewer/index.html 2>/dev/null || echo "Откройте coverage_3dviewer/index.html вручную"

clean_coverage_objs:
	@find $(BUILD_DIR)/tests -name "*.o" -delete 2>/dev/null || true
	@find . -name "*.gcno" -delete 2>/dev/null || true
	@find . -name "*.gcda" -delete 2>/dev/null || true

gcov_report:
	@if [ "$(UNAME_S)" = "Darwin" ]; then \
		$(MAKE) gcov_report_macos; \
	else \
		$(MAKE) gcov_report_linux; \
	fi

format:
	@if [ -z "$(CLANG_FORMAT)" ]; then \
		echo "ERROR: clang-format not found. Install: sudo apt-get install clang-format"; \
		exit 1; \
	fi
	@echo ">> Formatting sources with clang-format"
	@find . -type f \( -name "*.cpp" -o -name "*.h" \) \
		-not -path "./3rdparty/*" -not -path "./$(BUILD_DIR)/*" -not -path "./$(DIST_DIR)/*" \
		-not -path "./coverage/*" -not -path "./$(DOCS_DIR)/*" \
		-print0 | xargs -0 "$(CLANG_FORMAT)" -i

format_check:
	@if [ -z "$(CLANG_FORMAT)" ]; then \
		echo "ERROR: clang-format not found. Install: sudo apt-get install clang-format"; \
		exit 1; \
	fi
	@echo ">> Checking code format (--dry-run -Werror)"
	@TEMP_FILE=$$(mktemp); \
	find . -type f \( -name "*.cpp" -o -name "*.h" \) \
		-not -path "./3rdparty/*" -not -path "./$(BUILD_DIR)/*" -not -path "./$(DIST_DIR)/*" \
		-not -path "./coverage/*" -not -path "./$(DOCS_DIR)/*" \
		-print0 | xargs -0 "$(CLANG_FORMAT)" --dry-run -Werror 2>"$$TEMP_FILE" || { \
		echo ">> Code formatting issues found:"; \
		cat "$$TEMP_FILE"; \
		rm -f "$$TEMP_FILE"; \
		echo ">> Run 'make format' to fix formatting issues"; \
		exit 1; \
	}; \
	rm -f "$$TEMP_FILE"; \
	echo ">> Code formatting is correct"

memcheck: $(TEST_BIN)
	@if [ "$(UNAME_S)" = "Darwin" ]; then \
		echo ">> Running leaks on GUI process (press Ctrl+C to stop after window shown, tests, macOS: -atExit)"; \
		MallocStackLogging=1 MallocScribble=1 MallocNanoZone=0 \
		$(MEMCHECK_CMD) "$(TEST_BIN)" || true; \
	else \
		if [ -z "$$(command -v valgrind 2>/dev/null)" ]; then \
			echo "ERROR: valgrind not found. Install: sudo apt-get install valgrind"; \
			exit 1; \
		fi; \
		echo ">> Running valgrind memcheck on tests (valgrind --tool=memcheck (tests))"; \
		if [ -f "$(TEST_BIN)" ]; then \
			$(MEMCHECK_CMD) --num-callers=20 "$(TEST_BIN)" || true; \
		else \
			echo "ERROR: Test binary not found. Run 'make test' first"; \
			exit 1; \
		fi; \
	fi

cppcheck:
	@if [ -z "$(CPPCHECK)" ]; then \
		echo "ERROR: cppcheck not found. Install: sudo apt-get install cppcheck"; \
		exit 1; \
	fi
	@echo ">> Running cppcheck static analysis..."
	@$(CPPCHECK) --enable=all --std=c++20 \
		--suppress=missingIncludeSystem \
		--suppress=unusedFunction \
		--suppress=unmatchedSuppression \
		--suppress=syntaxError \
		$(wildcard parser/*.cpp parser/*.h) \
		$(wildcard objloader/*.cpp objloader/*.h) \
		$(wildcard affine_transformer/*.cpp affine_transformer/*.h) \
		$(wildcard model/*.cpp model/*.h) \
		$(wildcard command/*.cpp command/*.h) \
		$(wildcard view/*.cpp view/*.h) \
		$(wildcard controller/*.cpp controller/*.h) \
		$(wildcard glwidget/*.cpp glwidget/*.h) \
		$(wildcard scope_timer/*.cpp scope_timer/*.h) \
		$(wildcard *.h *.cpp) \
		$(wildcard $(TEST_DIR)/test_*.cpp) || true
	@echo ">> Cppcheck analysis completed"

clean:
	@$(MAKE) -C "$(BUILD_DIR)" clean >/dev/null 2>&1 || true
	@rm -rf "$(BUILD_DIR)" coverage coverage_3dviewer *.o *.gcno *.gcda *.info 3DViewer
	@rm -f tests/tests
	@rm -rf docs
	@rm -rf dist
	@rm -rf records
	@rm -rf *.txt
	@echo ">> Cleaned"

rebuild: clean all

help:
	@echo "Available targets:"
	@echo "  all (default), gui   - Build the GUI application"
	@echo "  run                  - Run the application"
	@echo "  open                 - Install and open the application"
	@echo "  install              - Install application with documentation"
	@echo "  uninstall            - Remove installed files and docs"
	@echo "  clean, rebuild       - Clean build files / Clean and rebuild"
	@echo "  dvi                  - Generate documentation with Doxygen"
	@echo "  dist                 - Create distribution archive with docs"
	@echo "  test                 - Run unit tests"
	@echo "  gcov_report         - Generate coverage report (requires lcov)"
	@echo "  format              - Format code with clang-format"
	@echo "  check               - Check code formatting"
	@echo "  memcheck            - Run memory checker (valgrind on Linux)"
	@echo "  help                - Show this help"
	@echo ""
	@echo "Dependencies for Ubuntu/Linux:"
	@echo "  sudo apt-get install qt6-base-dev qt6-tools-dev"
	@echo "  sudo apt-get install doxygen lcov clang-format valgrind"
	@echo "  sudo apt-get install libgtest-dev && cd /usr/src/gtest && sudo cmake . && sudo make && sudo cp lib/*.a /usr/lib"