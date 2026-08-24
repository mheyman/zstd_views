#include <array>
#include <sph/ranges/views/zstd_decode.h>

struct non_trivially_copyable
{
    ~non_trivially_copyable() {}
};

auto decoded = std::array<char, 8>{} | sph::views::zstd_decode<non_trivially_copyable>();
