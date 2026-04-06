#pragma once

namespace std {
template <>
struct hash<SLNet::RakNetGUID>
{
    std::size_t operator()(const SLNet::RakNetGUID& guid) const noexcept
    {
        return std::hash<uint64_t>()(guid.g);
    }
};
}
