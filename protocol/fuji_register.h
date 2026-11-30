// Copyright 2020 Fuji-Iot authors. All rights reserved.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//    http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#ifndef FUJI_REGISTER_H_
#define FUJI_REGISTER_H_

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

#include "fuji_types.h"

namespace fuji_iot {
// Controller communicates with AC unit using 8-byte frames (see fuji_frame.h).
// Helper for accessing the 5-byte payload of the STATUS register.
class FujiStatusRegister {
 public:
  FujiStatusRegister() = default;
  explicit FujiStatusRegister(const std::array<uint8_t, 5> &data);

  const std::array<uint8_t, 5> &Payload() const { return bytes_; }

  void SetMode(mode_t mode);
  mode_t Mode() const;
  void SetEnabled(bool enabled);
  bool Enabled() const;
  void SetFan(fan_t fan);
  fan_t Fan() const;
  void SetError(bool error);
  bool Error() const;
  void SetEconomy(bool economy);
  bool Economy() const;
  void SetTemperature(uint8_t temp);
  uint8_t Temperature() const;
  void SetSwing(bool swing);
  bool Swing() const;
  void SetSwingStep(bool swing_step);
  bool SwingStep() const;
  void SetControllerPresent(bool controller_present);
  bool ControllerPresent() const;
  void SetUpdateMagic(uint8_t update_magic);
  uint8_t UpdateMagic() const;
  std::string DebugInfo() const;

 private:
  static constexpr uint8_t BitOffset(uint8_t mask) {
    uint8_t offset = 0;
    while ((mask & 1u) == 0) {
      mask >>= 1;
      ++offset;
    }
    return offset;
  }

  template <size_t Index, uint8_t Mask>
  uint8_t GetBits() const {
    static_assert(Index < 5, "Register payload index out of bounds");
    static_assert(Mask != 0, "Bit mask must be non-zero");
    return (bytes_[Index] & Mask) >> BitOffset(Mask);
  }

  template <size_t Index, uint8_t Mask>
  void SetBits(uint8_t value) {
    static_assert(Index < 5, "Register payload index out of bounds");
    static_assert(Mask != 0, "Bit mask must be non-zero");
    bytes_[Index] =
        (bytes_[Index] & ~Mask) | ((value << BitOffset(Mask)) & Mask);
  }

  std::array<uint8_t, 5> bytes_{};
};

}  // namespace fuji_iot

#endif

