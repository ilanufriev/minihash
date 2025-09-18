#include "minihash.hpp"
#include <cstdint>
#include <cstring>

MiniHash64::MiniHash64() {}

void MiniHash64::Init() {
  state_ = iv;
}

void MiniHash64::Update(const char *data, std::size_t size, bool last_block) {
  std::size_t i;

  for (i = 0; i < size; i += HASH_SIZE) {
    std::memcpy(&reg_, data + i, HASH_SIZE);
    state_ ^= Compress(reg_);
  }

  // Last iteration
  if (last_block) {
    reg_ = padding[state_ % HASH_SIZE];

    if (i != HASH_SIZE) {
      i -= HASH_SIZE;
      std::memcpy(&reg_, data, size - i);
    }

    state_ ^= Compress(reg_);
  }
}

void MiniHash64::Finalize() {
  reg_ = Mix(padding[reg_ % HASH_SIZE]);
  state_ = Compress(reg_ ^ state_);
}

uint64_t MiniHash64::GetHash() const {
  return state_;
}

uint64_t MiniHash64::Compress(uint64_t x) const {
  for (int r = 0; r < ROUND_COUNT; r++) {
    x = x * x;
    x = Mix(x + padding[r]);
  }

  return x;
}

uint64_t MiniHash64::Mix(uint64_t x) const {
  uint64_t y;
  const char *x_bytes = reinterpret_cast<const char *>(&x);
  char *y_bytes = reinterpret_cast<char *>(&y);

  // Shuffle the bytes. This is NOT cryptographically strong!
  y_bytes[0] = x_bytes[shuffle_table[0]];
  y_bytes[1] = x_bytes[shuffle_table[1]];
  y_bytes[2] = x_bytes[shuffle_table[2]];
  y_bytes[3] = x_bytes[shuffle_table[3]];
  y_bytes[4] = x_bytes[shuffle_table[4]];
  y_bytes[5] = x_bytes[shuffle_table[5]];
  y_bytes[6] = x_bytes[shuffle_table[6]];
  y_bytes[7] = x_bytes[shuffle_table[7]];

  return y;
}

