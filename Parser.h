// Parser.h - DONE (shared). Read-only for both of you.
#ifndef PARSER_H
#define PARSER_H

#include <string>
#include "Scene.h"

// Reads the JSON file at `path` and fills a Scene.
// Behavior (spec section 3.1):
//  - Whitespace/line breaks are meaningless; key order inside objects is NOT
//    fixed. Nothing depends on the sample files' layout.
//  - Fast: reads the file once and parses it with a recursive-descent
//    reader (a 2.3 MB file parses in well under a second).
//  - All keys are always present; any list may be empty.
//  - Ids start at 1 and increase by one in list order. 0-based
//    indices are stored in Triangle / TransformRef / Instance::meshIndex.
// On error, prints a message to std::cerr and exits with status 1.
Scene parseScene(const std::string &path);

#endif
