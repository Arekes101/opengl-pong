#pragma once

#include <array>

// Seven rows of five pixels. The lowest bit is the pixel on the right.
using Glyph = std::array<unsigned char, 7>;

// Returns an empty glyph for characters the font does not have.
const Glyph& glyphFor(char character);
