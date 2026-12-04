#include "../../src/led/led_pattern.h"

#include <gtest/gtest.h>

using led::Indication;
using led::Rgb;

namespace {

constexpr Rgb kOff = {0, 0, 0};
constexpr Rgb kBlue = {0, 0, led::kLevel};
constexpr Rgb kGreen = {0, led::kLevel, 0};
constexpr Rgb kYellow = {led::kLevel, led::kLevel, 0};
constexpr Rgb kRed = {led::kLevel, 0, 0};

// Expect the indication to blink with the color: on for 0.5 s, then off for 0.5 s
void expectBlink(Indication indication, const Rgb &color) {
  EXPECT_EQ(color, led::colorAt(indication, 0));
  EXPECT_EQ(color, led::colorAt(indication, 499));
  EXPECT_EQ(kOff, led::colorAt(indication, 500));
  EXPECT_EQ(kOff, led::colorAt(indication, 999));
  EXPECT_EQ(color, led::colorAt(indication, 1000));
}

// Expect the indication to stay on with the color
void expectSteady(Indication indication, const Rgb &color) {
  for (uint32_t t : {0u, 499u, 500u, 999u, 1000u}) {
    EXPECT_EQ(color, led::colorAt(indication, t));
  }
}

}  // namespace

TEST(LedPatternTest, SetupIsSteadyBlue) {
  expectSteady(Indication::Setup, kBlue);
}

TEST(LedPatternTest, ConnectingBlinksBlue) {
  expectBlink(Indication::Connecting, kBlue);
}

TEST(LedPatternTest, ConnectedIsSteadyGreen) {
  expectSteady(Indication::Connected, kGreen);
}

TEST(LedPatternTest, WifiUnavailableBlinksYellow) {
  expectBlink(Indication::WifiUnavailable, kYellow);
}

TEST(LedPatternTest, ErrorBlinksRed) {
  expectBlink(Indication::Error, kRed);
}
