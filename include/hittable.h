#ifndef INCLUDE_HITTABLE_H_
#define INCLUDE_HITTABLE_H_
#include "details/hittable_concept.h"
#include "hit_record.h"

/**
 * @file hittable.h
 * @brief Type-erased handle to any intersectable geometry.
 */

/**
 * @brief A value-semantic handle holding any shape that a ray can hit.
 *
 * Type Erasure pattern: the geometry and the strategy used to intersect it are
 * stored behind details::HittableConcept, so adding a new shape requires no
 * change to this class or to any other. Hittable copies deeply, so two handles
 * never share a geometry.
 *
 * @see hit()
 */
class Hittable {
 public:
  /**
   * @brief Erases a geometry together with its intersection strategy.
   *
   * @tparam GeometryT The shape being stored, e.g. @ref Sphere.
   * @tparam HitStrategy Callable invoked as
   *         `hs(geometry, ray, interval, record)`.
   * @param geom The geometry to take ownership of.
   * @param hs The intersection strategy for @p geom.
   */
  template <typename GeometryT, typename HitStrategy>
  explicit Hittable(GeometryT geom, HitStrategy hs) {
    using Model = details::OwningHittableModel<GeometryT, HitStrategy>;
    pimpl_ = std::make_unique<Model>(std::move(geom), std::move(hs));
  }

  /**
   * @brief Deep-copies the erased geometry of @p other.
   *
   * @param other The handle to copy.
   */
  Hittable(const Hittable& other) : pimpl_{other.pimpl_->clone()} {}

  /**
   * @brief Deep-copies the erased geometry of @p rhs, via copy-and-swap.
   *
   * @param rhs The handle to copy from.
   * @return Reference to this handle.
   */
  Hittable& operator=(const Hittable& rhs) {
    Hittable copy(rhs);
    pimpl_.swap(copy.pimpl_);
    return *this;
  }

  Hittable(Hittable&&) = default;
  Hittable& operator=(Hittable&&) = default;
  ~Hittable() = default;

 private:
  std::unique_ptr<details::HittableConcept> pimpl_;  ///< The erased geometry.

  /**
   * @brief Intersects a ray with the geometry held by a handle.
   *
   * The free-function entry point into the erased geometry, found via
   * argument-dependent lookup.
   *
   * @param geom Handle holding the geometry to intersect.
   * @param r The ray to intersect.
   * @param t Range of ray parameters an intersection is accepted in.
   * @param[out] record Filled in with the intersection on success.
   * @return true if the ray hits the geometry within @p t.
   */
  friend bool hit(const Hittable& geom, const Ray& r, const Interval& t,
                  HitRecord& record) {
    return geom.pimpl_->hit(r, t, record);
  }
};

#endif  // INCLUDE_HITTABLE_H_
