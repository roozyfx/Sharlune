#ifndef INCLUDE_RAY_H_
#define INCLUDE_RAY_H_

#include "common.h"
#include "vectormath.h"

/**
 * @file ray.h
 * @brief The parametric ray primitive traced through the scene.
 */

/**
 * @brief A half-line described by `P(t) = origin + t * direction`.
 *
 * The direction is not required to be normalized; intersection code accounts
 * for its length where it matters.
 */
class Ray {
  Point3 origin_;  ///< Point the ray starts from.
  Vec3 dir_;       ///< Direction the ray travels in.

 public:
  /// Constructs a ray at the origin with a zero direction.
  Ray() : origin_{Point3{}}, dir_{Vec3{}} {}

  /**
   * @brief Constructs a ray from an origin and a direction.
   *
   * @param origin Point the ray starts from.
   * @param direction Direction the ray travels in, not necessarily normalized.
   */
  explicit Ray(const Point3& origin, const Vec3& direction)
      : origin_{origin}, dir_{direction} {}

  Ray(const Ray&) = default;
  Ray& operator=(const Ray&) = default;
  ~Ray() = default;

  /**
   * @brief Evaluates the ray at a given parameter.
   *
   * @param time Ray parameter `t`.
   * @return The point origin + time * direction.
   */
  inline Point3 at(const Float time) const { return origin_ + time * dir_; }

  /**
   * @brief Returns the direction of the ray.
   *
   * @return Const reference to the direction vector.
   */
  inline const Vec3& direction() const { return dir_; }

  /**
   * @brief Sets the direction of the ray.
   *
   * @param d New direction vector.
   */
  inline void direction(const Vec3& d) { dir_ = d; }

  /**
   * @brief Returns the origin of the ray.
   *
   * @return Const reference to the origin point.
   */
  inline const Point3& origin() const { return origin_; }

  /**
   * @brief Sets the origin of the ray.
   *
   * @param o New origin point.
   */
  inline void origin(const Point3& o) { origin_ = o; }
};

#endif
