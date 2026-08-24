#pragma once

#include <ranges>
#include <type_traits>

namespace sph::ranges::views
{
    /**
     * @brief A range that can be captured by a lazy Zstandard view and consumed once.
     *
     * This requirement is named separately so failed diagnostics can distinguish an
     * unsupported range from an unsupported element representation.
     */
    template<typename R>
    concept zstd_viewable_input_range =
        std::ranges::viewable_range<R> &&
        std::ranges::input_range<R>;

    /**
     * @brief A Zstandard input range whose element bytes may be read directly.
     */
    template<typename R>
    concept zstd_range_with_trivially_copyable_values =
        zstd_viewable_input_range<R> &&
        std::is_trivially_copyable_v<std::ranges::range_value_t<R>>;

    /**
     * @brief A value type that may be populated from compressed or decompressed bytes.
     *
     * Callers remain responsible for choosing a type for which those bytes form valid values.
     */
    template<typename T>
    concept zstd_trivially_copyable_value = std::is_trivially_copyable_v<T>;
}
