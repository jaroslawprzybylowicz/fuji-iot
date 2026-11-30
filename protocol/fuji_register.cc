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

#include "fuji_register.h"

namespace fuji_iot {
namespace {

constexpr size_t kEnabledIndex = 0;
constexpr uint8_t kEnabledMask = 0b00000001;

constexpr size_t kModeIndex = 0;
constexpr uint8_t kModeMask = 0b00001110;

constexpr size_t kFanIndex = 0;
constexpr uint8_t kFanMask = 0b01110000;

constexpr size_t kErrorIndex = 0;
constexpr uint8_t kErrorMask = 0b10000000;

constexpr size_t kTemperatureIndex = 1;
constexpr uint8_t kTemperatureMask = 0b01111111;

constexpr size_t kEconomyIndex = 1;
constexpr uint8_t kEconomyMask = 0b10000000;

constexpr size_t kSwingStepIndex = 2;
constexpr uint8_t kSwingStepMask = 0b00000010;

constexpr size_t kSwingIndex = 2;
constexpr uint8_t kSwingMask = 0b00000100;

constexpr size_t kUpdateMagicIndex = 2;
constexpr uint8_t kUpdateMagicMask = 0b11110000;

constexpr size_t kControllerPresentIndex = 3;
constexpr uint8_t kControllerPresentMask = 0b00000001;

}  // namespace

FujiStatusRegister::FujiStatusRegister(const std::array<uint8_t, 5> &data)
    : bytes_(data) {}

void FujiStatusRegister::SetMode(mode_t mode) {
  SetBits<kModeIndex, kModeMask>(static_cast<uint8_t>(mode));
}

mode_t FujiStatusRegister::Mode() const {
  switch (GetBits<kModeIndex, kModeMask>()) {
    case static_cast<uint8_t>(mode_t::AUTO):
      return mode_t::AUTO;
    case static_cast<uint8_t>(mode_t::COOL):
      return mode_t::COOL;
    case static_cast<uint8_t>(mode_t::DRY):
      return mode_t::DRY;
    case static_cast<uint8_t>(mode_t::FAN):
      return mode_t::FAN;
    case static_cast<uint8_t>(mode_t::HEAT):
      return mode_t::HEAT;
    default:
      return mode_t::UNKNOWN;
  }
}

void FujiStatusRegister::SetEnabled(bool enabled) {
  SetBits<kEnabledIndex, kEnabledMask>(enabled);
}

bool FujiStatusRegister::Enabled() const {
  return GetBits<kEnabledIndex, kEnabledMask>() != 0;
}

void FujiStatusRegister::SetFan(fan_t fan) {
  SetBits<kFanIndex, kFanMask>(static_cast<uint8_t>(fan));
}

fan_t FujiStatusRegister::Fan() const {
  switch (GetBits<kFanIndex, kFanMask>()) {
    case static_cast<uint8_t>(fan_t::AUTO):
      return fan_t::AUTO;
    case static_cast<uint8_t>(fan_t::MAX):
      return fan_t::MAX;
    case static_cast<uint8_t>(fan_t::HIGH):
      return fan_t::HIGH;
    case static_cast<uint8_t>(fan_t::MEDIUM):
      return fan_t::MEDIUM;
    case static_cast<uint8_t>(fan_t::LOW):
      return fan_t::LOW;
    default:
      // TODO: Log an error.
      return fan_t::UNKNOWN;
  }
}

void FujiStatusRegister::SetError(bool error) {
  SetBits<kErrorIndex, kErrorMask>(error);
}

bool FujiStatusRegister::Error() const {
  return GetBits<kErrorIndex, kErrorMask>() != 0;
}

void FujiStatusRegister::SetEconomy(bool economy) {
  SetBits<kEconomyIndex, kEconomyMask>(economy);
}

bool FujiStatusRegister::Economy() const {
  return GetBits<kEconomyIndex, kEconomyMask>() != 0;
}

void FujiStatusRegister::SetTemperature(uint8_t temp) {
  SetBits<kTemperatureIndex, kTemperatureMask>(temp);
}

uint8_t FujiStatusRegister::Temperature() const {
  return GetBits<kTemperatureIndex, kTemperatureMask>();
}

void FujiStatusRegister::SetSwing(bool swing) {
  SetBits<kSwingIndex, kSwingMask>(swing);
}

bool FujiStatusRegister::Swing() const {
  return GetBits<kSwingIndex, kSwingMask>() != 0;
}

void FujiStatusRegister::SetSwingStep(bool swing_step) {
  SetBits<kSwingStepIndex, kSwingStepMask>(swing_step);
}

bool FujiStatusRegister::SwingStep() const {
  return GetBits<kSwingStepIndex, kSwingStepMask>() != 0;
}

void FujiStatusRegister::SetControllerPresent(bool controller_present) {
  SetBits<kControllerPresentIndex, kControllerPresentMask>(controller_present);
}

bool FujiStatusRegister::ControllerPresent() const {
  return GetBits<kControllerPresentIndex, kControllerPresentMask>() != 0;
}

void FujiStatusRegister::SetUpdateMagic(uint8_t update_magic) {
  SetBits<kUpdateMagicIndex, kUpdateMagicMask>(update_magic);
}

uint8_t FujiStatusRegister::UpdateMagic() const {
  return GetBits<kUpdateMagicIndex, kUpdateMagicMask>();
}

std::string FujiStatusRegister::DebugInfo() const {
  std::string str;
  str.append(" Mode: ");
  str.append(ToString(Mode()));
  str.append(" Fan: ");
  str.append(ToString(Fan()));
  str.append(" Enabled: ");
  str.append(std::to_string(Enabled()));
  str.append(" Error: ");
  str.append(std::to_string(Error()));
  str.append(" Economy: ");
  str.append(std::to_string(Economy()));
  str.append(" Temperature: ");
  str.append(std::to_string(Temperature()));
  str.append(" Swing: ");
  str.append(std::to_string(Swing()));
  str.append(" Swing step: ");
  str.append(std::to_string(SwingStep()));
  str.append(" Controller present: ");
  str.append(std::to_string(ControllerPresent()));
  str.append(" Update magic: ");
  str.append(std::to_string(UpdateMagic()));
  return str;
}

}  // namespace fuji_iot