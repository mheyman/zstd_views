cmake_minimum_required(VERSION 3.28)
include (GNUInstallDirs)

find_package(doctest CONFIG REQUIRED)
find_package(fmt CONFIG REQUIRED)
find_package(zstd CONFIG REQUIRED)

function(expect_compile_failure name source expected_diagnostic)
	set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
	set(source_path "${CMAKE_CURRENT_SOURCE_DIR}/compile_fail/${source}")
	get_target_property(zstd_include_directories zstd::libzstd INTERFACE_INCLUDE_DIRECTORIES)
	set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${source_path}")
	message(CHECK_START "Checking compile failure: ${name}")

	try_compile(
		compiled
		SOURCES "${source_path}"
		LOG_DESCRIPTION "Expected compile failure: ${name}"
		NO_CACHE
		CMAKE_FLAGS
			"-DINCLUDE_DIRECTORIES:STRING=${PROJECT_SOURCE_DIR}/zstd/include;${zstd_include_directories}"
		CXX_STANDARD 23
		CXX_STANDARD_REQUIRED ON
		CXX_EXTENSIONS OFF
		OUTPUT_VARIABLE compiler_output
	)

	# message(STATUS "  ${compiler_output}")

	if(compiled)
		message(CHECK_FAIL "compilation unexpectedly succeeded")
		message(SEND_ERROR "${name}: compilation unexpectedly succeeded")
	elseif(NOT compiler_output MATCHES "${expected_diagnostic}")
		message(CHECK_FAIL "expected diagnostic was not found")
		message(SEND_ERROR
			"${name}: compilation failed without expected diagnostic '${expected_diagnostic}'\n"
			"${compiler_output}"
		)
	else()
		message(CHECK_PASS "failed with expected diagnostic '${expected_diagnostic}'")
	endif()
endfunction()

expect_compile_failure(
	encode_non_range
	encode_non_range.cpp
	"zstd_viewable_input_range"
)
expect_compile_failure(
	encode_non_range_direct
	encode_non_range_direct.cpp
	"zstd_viewable_input_range"
)
expect_compile_failure(
	encode_non_trivially_copyable_input
	encode_non_trivially_copyable_input.cpp
	"zstd_range_with_trivially_copyable_values"
)
expect_compile_failure(
	encode_non_trivially_copyable_output
	encode_non_trivially_copyable_output.cpp
	"zstd_trivially_copyable_value"
)
expect_compile_failure(
	decode_non_range
	decode_non_range.cpp
	"zstd_viewable_input_range"
)
expect_compile_failure(
	decode_non_range_direct
	decode_non_range_direct.cpp
	"zstd_viewable_input_range"
)
expect_compile_failure(
	decode_non_trivially_copyable_input
	decode_non_trivially_copyable_input.cpp
	"zstd_range_with_trivially_copyable_values"
)
expect_compile_failure(
	decode_non_trivially_copyable_output
	decode_non_trivially_copyable_output.cpp
	"zstd_trivially_copyable_value"
)

add_executable(unit_tests)

target_sources(
	unit_tests 
	PRIVATE
		main.cpp
		unit_tests.cpp
		
 "doctest_util.h")

target_compile_options(unit_tests PRIVATE "$<$<C_COMPILER_FRONTEND_VARIANT:MSVC>:/utf-8>")
target_compile_options(unit_tests PRIVATE "$<$<CXX_COMPILER_FRONTEND_VARIANT:MSVC>:/utf-8>")
target_compile_options(
	unit_tests
	INTERFACE
		$<$<OR:$<CXX_COMPILER_FRONTEND_VARIANT:Clang>,$<CXX_COMPILER_FRONTEND_VARIANT:AppleClang>>:-g -Werror -Wall -Wextra -Wshadow  -Wnon-virtual-dtor -Wold-style-cast  -Wcast-align  -Wunused  -Woverloaded-virtual  -Wpedantic  -Wconversion  -Wsign-conversion  -Wnull-dereference  -Wdouble-promotion  -Wformat=2  -Wimplicit-fallthrough -Wno-c++17-compat -Wno-c++17-compat-pedantic -Wno-c++98-compat -Wno-c++98-compat-pedantic>
		$<$<CXX_COMPILER_FRONTEND_VARIANT:GNU>:-g -Werror -Wall -Wextra -Wshadow  -Wnon-virtual-dtor -Wold-style-cast  -Wcast-align  -Wunused  -Woverloaded-virtual  -Wpedantic  -Wconversion  -Wsign-conversion  -Wnull-dereference  -Wdouble-promotion  -Wformat=2  -Wimplicit-fallthrough -Wmisleading-indentation -Wduplicated-cond -Wduplicated-branches -Wlogical-op -Wuseless-cast -Wsuggest-override>
		$<$<CXX_COMPILER_FRONTEND_VARIANT:MSVC>:/WX /W4 /w14242 /w14254 /w14263 /w14265 /w14287 /we4289 /w14296 /w14311 /w14545 /w14546 /w14547 /w14549 /w14555 /w14619 /w14640 /w14826 /w14905  /w14906  /w14928  /permissive->
)
target_compile_options(
	unit_tests
	INTERFACE
		$<$<CXX_COMPILER_ID:MSVC>:/Zc:externC-> # clang-cl doesn't have this but it is needed for MSVC
)
target_compile_options(
	unit_tests
	INTERFACE
		$<$<OR:$<CXX_COMPILER_FRONTEND_VARIANT:Clang>,$<CXX_COMPILER_FRONTEND_VARIANT:AppleClang>,$<$<CXX_COMPILER_FRONTEND_VARIANT:GNU>>:-fstack-protector-strong -fcf-protection -fstack-clash-protection -fsanitize=undefined -fsanitize-minimal-runtime -fno-sanitize-recover=undefined>
		$<$<CXX_COMPILER_FRONTEND_VARIANT:MSVC>:/sdl /DYNAMICBASE /guard:cf>
)
target_compile_definitions(
	unit_tests
	INTERFACE
		$<$<OR:$<CXX_COMPILER_FRONTEND_VARIANT:Clang>,$<CXX_COMPILER_FRONTEND_VARIANT:AppleClang>,$<$<CXX_COMPILER_FRONTEND_VARIANT:GNU>>:D_GLIBCXX_ASSERTIONS>
		$<$<CXX_COMPILER_FRONTEND_VARIANT:MSVC>:>
)
target_link_options(
	unit_tests
	INTERFACE
		$<$<OR:$<CXX_COMPILER_FRONTEND_VARIANT:Clang>,$<CXX_COMPILER_FRONTEND_VARIANT:AppleClang>,$<$<CXX_COMPILER_FRONTEND_VARIANT:GNU>>:-fstack-protector-strong -fcf-protection -fstack-clash-protection -fsanitize=undefined -fsanitize-minimal-runtime -fno-sanitize-recover=undefined>
		$<$<CXX_COMPILER_FRONTEND_VARIANT:MSVC>:/NXCOMPAT /CETCOMPAT>
)

target_link_libraries(
	unit_tests 
	PRIVATE
		sph-zstd
		doctest::doctest
		fmt::fmt
)
