BUILD_DIR ?= build
RELEASE_BUILD_DIR ?= $(BUILD_DIR)/release
CMAKE ?= cmake
CTEST ?= ctest
CLANG_FORMAT ?= clang-format

.PHONY: std_check test build_management build_bidder apps format format-check configure_apps configure_tests \
        run_bidder run_management release_bidder release_management configure_release \
        check_bidder check_management check_structs

std_check: configure_apps
	$(CMAKE) --build $(BUILD_DIR) --target cpp_standard_test
	$(BUILD_DIR)/bin/cpp_standard_test

configure_apps:
	$(CMAKE) -S . -B $(BUILD_DIR) -DBUILD_TESTING=OFF

configure_release:
	$(CMAKE) -S . -B $(RELEASE_BUILD_DIR) -DBUILD_TESTING=OFF -DCMAKE_BUILD_TYPE=Release

format:
	$(CLANG_FORMAT) -i $$(find src tests -type f \( -name '*.cpp' -o -name '*.hpp' \))

format-check:
	$(CLANG_FORMAT) --dry-run --Werror $$(find src tests -type f \( -name '*.cpp' -o -name '*.hpp' \))

configure_tests:
	$(CMAKE) -S . -B $(BUILD_DIR) -DBUILD_TESTING=ON

test: configure_tests
	$(CMAKE) --build $(BUILD_DIR) --target cpp_standard_test adbidable_core_structs_tests adbidable_core_helpers_tests adbidable_core_http_tests adbidable_ortb_tests adbidable_management_tests adbidable_bidder_tests
	$(CTEST) --test-dir $(BUILD_DIR) --output-on-failure

check_bidder: configure_tests
	$(CMAKE) --build $(BUILD_DIR) --target adbidable_bidder_tests adbidable_core_helpers_tests adbidable_core_http_tests adbidable_ortb_tests
	$(CTEST) --test-dir $(BUILD_DIR) --label-regex '^(bidder|helpers|http|ortb)$$' --no-tests=error --output-on-failure

check_management: configure_tests
	$(CMAKE) --build $(BUILD_DIR) --target adbidable_management_tests adbidable_core_helpers_tests adbidable_core_http_tests
	$(CTEST) --test-dir $(BUILD_DIR) --label-regex '^(management|helpers|http)$$' --no-tests=error --output-on-failure

check_structs: configure_tests
	$(CMAKE) --build $(BUILD_DIR) --target adbidable_core_structs_tests adbidable_core_helpers_tests adbidable_ortb_tests
	$(CTEST) --test-dir $(BUILD_DIR) --label-regex '^(structs|helpers|ortb)$$' --no-tests=error --output-on-failure

build_management: configure_apps
	$(CMAKE) --build $(BUILD_DIR) --target adbidable_management

build_bidder: configure_apps
	$(CMAKE) --build $(BUILD_DIR) --target adbidable_bidder

run_management: build_management
	$(BUILD_DIR)/bin/adbidable_management

run_bidder: build_bidder
	$(BUILD_DIR)/bin/adbidable_bidder

release_management: configure_release
	$(CMAKE) --build $(RELEASE_BUILD_DIR) --target adbidable_management

release_bidder: configure_release
	$(CMAKE) --build $(RELEASE_BUILD_DIR) --target adbidable_bidder

apps: configure_apps
	$(CMAKE) --build $(BUILD_DIR) --target adbidable_management adbidable_bidder
