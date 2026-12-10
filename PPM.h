// PPM.h - DONE (shared). Read-only for both of you.
#ifndef PPM_H
#define PPM_H

#include <string>
#include "FrameBuffer.h"

// Writes fb as ASCII PPM (P3) to `filename` in the current directory:
//   P3
//   # <filename>
//   <horRes> <verRes>
//   255
//   then rows from TOP (y = h-1) down to BOTTOM (y = 0),
//   each row left (x = 0) to right.
// Each channel: clamp to [0,255], then truncate to int (254.9 -> 254).
// Builds the whole file in memory and writes it in one call.
void writePPM(const FrameBuffer &fb, const std::string &filename);

#endif
