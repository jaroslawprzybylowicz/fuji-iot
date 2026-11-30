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

#ifndef FUJI_AC_SERIAL_INTERFACE_H_
#define FUJI_AC_SERIAL_INTERFACE_H_

#include "absl/types/optional.h"
#include "protocol/fuji_frame.h"

namespace fuji_iot
{
    // Virtual interface for reading and writing communication frames.
    class FujiAcSerialInterface
    {
    public:
        virtual ~FujiAcSerialInterface() = default;
        virtual void WriteControllerFrame(const FujiControllerFrame &frame) = 0;
        virtual absl::optional<FujiMasterFrame> ReadMasterFrame() = 0;
    };

} // namespace fuji_iot

#endif
