# CMakeList.txt : Top-level CMake project file, do global configuration
# and include sub-projects here.
#
cmake_minimum_required (VERSION 3.28)
option(DEVELOPER_MODE "Build tests, warnings as errors" ON)
if(DEVELOPER_MODE)
  list(APPEND VCPKG_MANIFEST_FEATURES "tests")
endif()

project (zstd_stream VERSION 0.0.1 LANGUAGES CXX)

include(CheckCXXSourceCompiles)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(DEVELOPER_MODE)
    check_cxx_source_compiles([=[
        #include <array>
        #include <ranges>
        #include <vector>

        int main()
        {
            std::array values{1, 2, 3};

            auto converted =
                values
                | std::views::stride(1)
                | std::ranges::to<std::vector>();

            auto zipped = std::views::zip(values, converted);
            (void)zipped;
        }
    ]=] SPH_HAS_REQUIRED_CXX23_RANGES)

    if(NOT SPH_HAS_REQUIRED_CXX23_RANGES)
        message(FATAL_ERROR
            "The developer tests require a C++23 standard library with "
            "std::ranges::to, std::views::zip, and std::views::stride. "
            "Use GCC/libstdc++ 14+, MSVC 19.34+, or another standard "
            "library that implements these features."
        )
    endif()
endif()

# Include sub-projects.
add_subdirectory ("zstd")
if (DEVELOPER_MODE)
	add_subdirectory(test)
endif()