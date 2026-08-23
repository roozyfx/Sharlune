#ifndef INCLUDE_BASIC_GEOMETRIES_H_
#define INCLUDE_BASIC_GEOMETRIES_H_

#include "common.h"
#include "vectormath.h"

/**
 * @file basic_geometries.h
 * @brief The concrete shapes the renderer ships with.
 *
 * These are plain value types holding nothing but their dimensions. They know
 * nothing about rays: intersection lives in the strategies of
 * hit_strategies.h, and @ref Hittable erases the type so new shapes can be
 * added without touching any other class.
 */

/// A sphere defined by its centre and radius.
class Sphere {
  Point3 center_;  ///< Centre of the sphere in world space.
  Float radius_;   ///< Radius of the sphere, clamped to be non-negative.

 public:
  /**
   * @brief Constructs a sphere.
   *
   * @param center Centre of the sphere in world space.
   * @param radius Radius of the sphere; negative values are clamped to 0.
   */
  explicit Sphere(Point3 center, Float radius)
      : center_{center}, radius_{std::max<Float>(radius, Float(0))} {}

  /// @return Centre of the sphere.
  constexpr Point3 center() const { return center_; }
  /// @return Radius of the sphere.
  constexpr Float radius() const { return radius_; }
};

/// An axis-aligned cube defined by its centre and edge length.
class Cube {
  Point3 center_;  ///< Centre of the cube in world space.
  Float side_;     ///< Edge length, clamped to be non-negative.

 public:
  /**
   * @brief Constructs an axis-aligned cube.
   *
   * @param center Centre of the cube in world space.
   * @param side Edge length; negative values are clamped to 0.
   */
  explicit Cube(const Point3 center, const Float side)
      : center_{center}, side_{std::max<Float>(side, Float(0))} {}

  /// @return Centre of the cube.
  constexpr Point3 center() const { return center_; }
  /// @return Edge length of the cube.
  constexpr Float side() const { return side_; }
};

/// A cylinder defined by its centre, height and radius.
class Cylinder {
  Point3 center_;  ///< Centre of the cylinder in world space.
  Float height_;   ///< Height, clamped to be non-negative.
  Float radius_;   ///< Radius, clamped to be non-negative.

 public:
  /**
   * @brief Constructs a cylinder.
   *
   * @param c Centre of the cylinder in world space.
   * @param h Height; negative values are clamped to 0.
   * @param r Radius; negative values are clamped to 0.
   */
  explicit Cylinder(const Point3 c, const Float h, const Float r)
      : center_{c},
        height_{std::max<Float>(h, Float(0))},
        radius_{std::max<Float>(r, Float(0))} {}

  /// @return Centre of the cylinder.
  constexpr Point3 center() const { return center_; }
  /// @return Height of the cylinder.
  constexpr Float height() const { return height_; }
  /// @return Radius of the cylinder.
  constexpr Float radius() const { return radius_; }
};
#endif  // INCLUDE_BASIC_GEOMETRIES_H_
