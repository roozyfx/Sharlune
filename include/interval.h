#ifndef INCLUDE_INTERVAL_H_
#define INCLUDE_INTERVAL_H_

#include "common.h"

/**
 * @file interval.h
 * @brief A closed scalar range, used to bound valid ray parameters.
 */

/**
 * @brief A one-dimensional range of scalar values [min, max].
 *
 * Default construction yields an empty interval (min > max), so that
 * Interval::contains() and Interval::surrounds() reject every value.
 */
struct Interval {
  Float min{INF};   ///< Lower bound of the range.
  Float max{-INF};  ///< Upper bound of the range.

  /// Constructs the empty interval [+inf, -inf].
  Interval() = default;

  /**
   * @brief Constructs an interval from explicit bounds.
   *
   * @param minimum Lower bound of the range.
   * @param maximum Upper bound of the range.
   */
  explicit Interval(Float minimum, const Float& maximum)
      : min{minimum}, max{maximum} {}

  /**
   * @brief Returns the width of the interval.
   *
   * @return max - min, which is negative for an empty interval.
   */
  inline constexpr Float size() const { return max - min; }

  /**
   * @brief Tests membership including the bounds.
   *
   * @param val Value to test.
   * @return true if min <= val <= max.
   */
  inline bool contains(const Float val) const {
    return val >= min and val <= max;
  }

  /**
   * @brief Tests membership excluding the bounds.
   *
   * @param val Value to test.
   * @return true if min < val < max.
   */
  inline bool surrounds(const Float val) const {
    return val > min and val < max;
  }

  /**
   * @brief The shared empty interval, which contains no value.
   *
   * @return Reference to a static [+inf, -inf] interval.
   */
  static const Interval& empty();

  /**
   * @brief The shared unbounded interval, which contains every value.
   *
   * @return Reference to a static [-inf, +inf] interval.
   */
  static const Interval& universe();
};

#endif  // INCLUDE_INTERVAL_H_
