#ifndef INCLUDE_COMMON_GEOMETRIES_H_
#define INCLUDE_COMMON_GEOMETRIES_H_
#include <limits>
#include <numbers>
#include <vector>

/**
 * @file common.h
 * @brief Project-wide scalar type, storage aliases and math constants.
 */

/// Scalar type used for every floating-point computation in the renderer.
using Float = float;
/// One row of image data, stored as interleaved channel values.
using DataRow = std::vector<Float>;
/// A full image buffer, stored as a collection of rows.
using DataStorage = std::vector<DataRow>;

/// Positive infinity, used as the open end of unbounded intervals.
constexpr const Float INF = std::numeric_limits<Float>::infinity();
/// The mathematical constant pi in the project's scalar type.
constexpr const Float PI = static_cast<Float>(std::numbers::pi);
/// Tolerance below which a quantity is treated as zero.
constexpr const Float VERY_SMALL = Float(1E-8);

/**
 * @brief Converts an angle from degrees to radians.
 *
 * @param degrees Angle in degrees.
 * @return The same angle expressed in radians.
 */
constexpr Float degrees_to_radians(const Float degrees) {
  return static_cast<Float>(degrees * PI / Float(180));
}

#endif  // INCLUDE_COMMON_GEOMETRIES_H_
