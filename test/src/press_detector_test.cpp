#include "../../src/button/press_detector.h"

#include <gtest/gtest.h>

using button::Press;
using button::PressDetector;

namespace {

constexpr uint32_t kDebounce = PressDetector::kDebounceMs;
constexpr uint32_t kLong = PressDetector::kLongPressMs;

}  // namespace

TEST(PressDetectorTest, NothingWhileReleased) {
  PressDetector detector;
  EXPECT_EQ(Press::None, detector.update(false, 0));
  EXPECT_EQ(Press::None, detector.update(false, 5000));
}

TEST(PressDetectorTest, ShortPressIsReportedOnRelease) {
  PressDetector detector;
  EXPECT_EQ(Press::None, detector.update(true, 1000));
  EXPECT_EQ(Press::None, detector.update(true, 1000 + kDebounce));  // Accepted as pressed
  EXPECT_EQ(Press::None, detector.update(false, 1500));
  EXPECT_EQ(Press::Short, detector.update(false, 1500 + kDebounce));  // Accepted as released
  EXPECT_EQ(Press::None, detector.update(false, 3000));
}

TEST(PressDetectorTest, LongPressIsReportedOnceWhileHeld) {
  PressDetector detector;
  detector.update(true, 1000);
  detector.update(true, 1000 + kDebounce);
  EXPECT_EQ(Press::None, detector.update(true, 1000 + kDebounce + kLong - 1));
  EXPECT_EQ(Press::Long, detector.update(true, 1000 + kDebounce + kLong));
  EXPECT_EQ(Press::None, detector.update(true, 1000 + kDebounce + kLong + 1000));
}

TEST(PressDetectorTest, NoShortPressAfterLongPress) {
  PressDetector detector;
  detector.update(true, 0);
  detector.update(true, kDebounce);
  ASSERT_EQ(Press::Long, detector.update(true, kDebounce + kLong));
  detector.update(false, 4000);
  EXPECT_EQ(Press::None, detector.update(false, 4000 + kDebounce));
}

TEST(PressDetectorTest, BounceShorterThanDebounceIsIgnored) {
  PressDetector detector;
  detector.update(true, 1000);
  detector.update(false, 1010);  // Bounce while pressing
  detector.update(true, 1020);
  EXPECT_EQ(Press::None, detector.update(true, 1020 + kDebounce - 1));
  const uint32_t pressed_at = 1020 + kDebounce;
  EXPECT_EQ(Press::None, detector.update(true, pressed_at));  // Accepted as pressed

  EXPECT_EQ(Press::None, detector.update(false, 1100));  // Bounce while held
  EXPECT_EQ(Press::None, detector.update(true, 1110));
  EXPECT_EQ(Press::None, detector.update(true, 1200));
  EXPECT_EQ(Press::None, detector.update(true, pressed_at + kLong - 1));
  EXPECT_EQ(Press::Long, detector.update(true, pressed_at + kLong));
}

TEST(PressDetectorTest, WorksAcrossMillisWraparound) {
  PressDetector detector;
  const uint32_t start = 0xFFFFFF00u;
  detector.update(true, start);
  detector.update(true, start + kDebounce);
  EXPECT_EQ(Press::Long, detector.update(true, start + kDebounce + kLong));
}
