#ifndef __MINIHASH_HPP__
#define __MINIHASH_HPP__

#include <cstddef>
#include <cstdint>

template <typename HashT>
class MiniHashIface {
public:
  virtual void Init() = 0;
  virtual void Update(const char *data, std::size_t size, bool last_block) = 0;
  virtual void Finalize() = 0;
  virtual HashT GetHash() const = 0;
};

class MiniHash64 : MiniHashIface<uint64_t> {
public:

  MiniHash64();

  void Init() override;
  void Update(const char *data, std::size_t size, bool last_block = false) override;
  void Finalize() override;
  uint64_t GetHash() const override;

private:

  uint64_t Compress(uint64_t x) const;
  uint64_t Mix(uint64_t x) const;

private:

  static constexpr int HASH_SIZE    = 8;
  static constexpr int ROUND_COUNT  = 17;

  // These values are taken from SHA2-512's round constants (K-s)
  static constexpr uint64_t iv      = 0x428A2F98D728AE22;
  static constexpr uint8_t  shuffle_table[HASH_SIZE] = {
    2, 4, 1, 5, 0, 6, 7, 3
  };
  static constexpr uint64_t padding[ROUND_COUNT] = {
      0x7137449123EF65CD, 0xB5C0FBCFEC4D3B2F, 0xE9B5DBA58189DBBC, 0x3956C25BF348B538,
      0x59F111F1B605D019, 0x923F82A4AF194F9B, 0xAB1C5ED5DA6D8118, 0xD807AA98A3030242,
      0x12835B0145706FBE, 0x243185BE4EE4B28C, 0x550C7DC3D5FFB4E2, 0x72BE5D74F27B896F,
      0x80DEB1FE3B1696B1, 0x9BDC06A725C71235, 0xC19BF174CF692694, 0xE49B69C19EF14AD2,
      0xEFBE4786384F25E3,
  };

  uint64_t state_;
  uint64_t reg_;
};

#endif // __MINIHASH_HPP__
