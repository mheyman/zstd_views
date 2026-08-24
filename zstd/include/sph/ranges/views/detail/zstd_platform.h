#pragma once

// SPH_NO_UNIQUE_ADDRESS removes storage overhead for conditional empty iterator members.
// Microsoft-compatible targets use a vendor spelling that opts into the optimized layout
// without changing the ABI associated with MSVC's standard spelling. If neither attribute
// is available, the empty fallback remains correct and only affects iterator size.
#if !defined(SPH_NO_UNIQUE_ADDRESS)
#if defined(__has_cpp_attribute)
#if __has_cpp_attribute(msvc::no_unique_address)
#define SPH_NO_UNIQUE_ADDRESS [[msvc::no_unique_address]]
#elif __has_cpp_attribute(no_unique_address)
#define SPH_NO_UNIQUE_ADDRESS [[no_unique_address]]
#endif
#endif

#if !defined(SPH_NO_UNIQUE_ADDRESS)
#define SPH_NO_UNIQUE_ADDRESS
#endif
#endif
