#include <array>
#include <cstdint>
#include <sph/ranges/views/zstd_decode.h>

struct non_trivially_copyable
{
    ~non_trivially_copyable() {}
};

auto decoded = std::array<non_trivially_copyable, 4>{} | sph::views::zstd_decode<uint8_t>();
