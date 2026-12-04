// Helpers to build JSON text (hardware independent)

#pragma once

#include <string>

namespace web {

// Quote the text as a JSON string (escapes '"', '\' and control characters)
std::string quoteJson(const char *text);

}  // namespace web
