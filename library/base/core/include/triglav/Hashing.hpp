#pragma once

#include "Int.hpp"

namespace triglav {

namespace detail {

constexpr u64 mix_hash(u64 x)
{
   x += 0x9e3779b97f4a7c15ULL;
   x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
   x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
   return x ^ (x >> 31);
}

constexpr u64 load_u64_le(const char* ptr)
{
   u64 out = 0;
   for (std::size_t i = 0; i < sizeof(u64); ++i) {
      out |= static_cast<u64>(static_cast<unsigned char>(ptr[i])) << (i * 8);
   }
   return out;
}


}// namespace detail

constexpr u64 next_hash(u64 base, u64 nonce = 0) noexcept
{
   // Combine base hash with a domain-separated counter so consecutive calls
   // with advancing nonces don't fall into short cycles.
   const std::uint64_t state = base ^ (nonce * 0xD6E8FEB86659FD93ULL + 0xA0761D6478BD642FULL);
   return detail::mix_hash(state);
}

struct HashState
{
   u64 seed = 0xcbf29ce484222325ULL;

   constexpr void combine(const u64 value)
   {
      seed ^= detail::mix_hash(value + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2));
   }

   constexpr void combine_str(const std::string_view value)
   {
      const mem_size size = value.size();
      mem_size offset = 0;

      while (offset + sizeof(u64) <= size) {
         combine(detail::load_u64_le(value.data() + offset));
         offset += sizeof(u64);
      }

      if (offset < size) {
         u64 tail = 0;
         for (std::size_t i = 0; offset + i < size; ++i) {
            tail |= static_cast<u64>(static_cast<unsigned char>(value[offset + i])) << (i * 8);
         }
         combine(tail);
      }

      // Mix in string length so trailing zero bytes don't collide identically
      combine(static_cast<u64>(size));
   }

   [[nodiscard]] u64 get() const
   {
      return seed;
   }
};

}// namespace triglav