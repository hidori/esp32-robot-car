#include "../../src/web/json.h"

#include <gtest/gtest.h>

TEST(JsonTest, QuotesPlainText) {
  EXPECT_EQ("\"home-wifi\"", web::quoteJson("home-wifi"));
  EXPECT_EQ("\"\"", web::quoteJson(""));
  EXPECT_EQ("\"\"", web::quoteJson(nullptr));
}

TEST(JsonTest, EscapesQuoteAndBackslash) {
  EXPECT_EQ("\"a\\\"b\\\\c\"", web::quoteJson("a\"b\\c"));
}

TEST(JsonTest, EscapesControlCharacters) {
  EXPECT_EQ("\"\\n\\r\\t\\b\\f\"", web::quoteJson("\n\r\t\b\f"));
  EXPECT_EQ("\"\\u0001\\u001f\"", web::quoteJson("\x01\x1f"));
}

TEST(JsonTest, KeepsUtf8AsIs) {
  EXPECT_EQ("\"ロボット\"", web::quoteJson("ロボット"));
}
