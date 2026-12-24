// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Kristijonas Adomaitis and OnAir contributors

// The audio units of a CDR service as files hold them. "Save stream" writes the units of a service one after the other with nothing between
// them; the splitter finds the boundaries again, so that a saved file can be sent by the signal generator. No audio is decoded or encoded here.
#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>

namespace dect2::cdr {

// The DRA frame at the start of `p` (0x7FFF sync, then the header's frame size in 32-bit words), its length in bytes; 0 if there is none or
// if it does not end within the `n` bytes.
size_t draFrameBytes(const uint8_t* p, size_t n);

// The units of a saved DRA+ stream. A unit is one frame and the extension bytes behind it, which can hold a false 0x7FFF. A unit that is cut
// off at the end is dropped, and so are bytes before the first unit. Empty: no DRA+ frames in it.
std::vector<std::vector<uint8_t>> splitDraUnits(const std::vector<uint8_t>& bytes);

} // namespace dect2::cdr
