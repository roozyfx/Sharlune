#ifndef INCLUDE_HIT_RECORD_H_
#define INCLUDE_HIT_RECORD_H_

#include "common.h"
#include "material.h"
#include "ray.h"
#include "vectormath.h"

/**
 * @file hit_record.h
 * @brief Description of a single ray-geometry intersection.
 */

/**
 * @brief Everything shading needs to know about one ray-surface intersection.
 *
 * Intersection routines fill in the hit point, normal and ray parameter;
 * RenderNodes::hit_all() additionally fills in the material of the node that
 * was hit.
 */
struct HitRecord {
  Point3 p{Point3{INF, INF, INF}};  ///< Point at which the ray hit the surface.
  Vec3 n{Vec3(INF, INF, INF)};      ///< Surface normal, always facing the ray.
  Float t{INF};                     ///< Ray parameter at the hit point.
  bool front_face;    ///< true if the ray hit the outer side of the surface.
  Material material;  ///< Material of the geometry that was hit.

  /// Constructs an empty record representing "no hit".
  HitRecord() = default;

  /**
   * @brief Constructs a record from the geometric part of an intersection.
   *
   * @param hit_point Point at which the ray hit the surface.
   * @param normal Surface normal at the hit point.
   * @param time Ray parameter at the hit point.
   */
  explicit HitRecord(Point3 hit_point, Vec3 normal, Float time)
      : p(hit_point), n(normal), t(time) {}

  /**
   * @brief Orients the stored normal against the incoming ray.
   *
   * Sets @ref front_face from the side the ray arrives on and flips
   * @p outward_normal when the surface was hit from the inside, so that
   * @ref n always points back towards the ray.
   *
   * @param r The ray that produced the hit.
   * @param outward_normal Geometric normal pointing out of the surface.
   */
  void setFaceNormal(const Ray& r, Vec3 outward_normal) {
    front_face = dot(r.direction(), outward_normal) < 0;
    n = front_face ? outward_normal : -outward_normal;
  }
};

#endif  // INCLUDE_HIT_RECORDE_H_
