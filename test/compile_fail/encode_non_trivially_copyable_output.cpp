#include <array>
#include <cstdint>
#include <sph/ranges/views/zstd_encode.h>

struct non_trivially_copyable
{
    ~non_trivially_copyable() {}
};

auto encoded = std::array<uint8_t, 4>{} | sph::views::zstd_encode<non_trivially_copyable>();
