#pragma once

// Compile-time placeholders for a typical 28BYJ-48, NOT measured motor data.
// Replace both values using the actual motor specification/calibration.
constexpr double kRotorFullStepsPerRevolution = 32.0;
constexpr double kGearRatio = 64.0;
constexpr bool kGeometryVerified = false;
constexpr double kTargetDegrees = 360.0;
