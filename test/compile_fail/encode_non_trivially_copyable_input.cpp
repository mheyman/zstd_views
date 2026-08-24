#include <array>
#include <sph/ranges/views/zstd_encode.h>

struct non_trivially_copyable
{
    ~non_trivially_copyable() {}
};

auto encoded = std::array<non_trivially_copyable, 4>{} | sph::views::zstd_encode();
