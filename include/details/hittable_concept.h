#ifndef INCLUDE_DETAILS_HITTABLE_CONCEPT_H_
#define INCLUDE_DETAILS_HITTABLE_CONCEPT_H_
#include <memory>

class Ray;
struct HitRecord;
struct Interval;

/**
 * @file hittable_concept.h
 * @brief Implementation details of the @ref Hittable type erasure.
 */

/// Internals of the type erasure pattern; not part of the public interface.
namespace details {

/**
 * @brief The abstract interface every erased geometry is accessed through.
 *
 * @ref Hittable holds a pointer to this concept, which is what lets it store
 * any geometry type without knowing it.
 */
class HittableConcept {
 public:
  virtual ~HittableConcept() = default;

  /**
   * @brief Intersects a ray with the erased geometry.
   *
   * @param r The ray to intersect.
   * @param t Range of ray parameters an intersection is accepted in.
   * @param[out] record Filled in with the intersection on success.
   * @return true if the ray hits the geometry within @p t.
   */
  virtual bool hit(const Ray& r, const Interval& t,
                   HitRecord& record) const = 0;

  /**
   * @brief Copies the erased geometry, preserving its dynamic type.
   *
   * @return An owning pointer to the copy.
   */
  virtual std::unique_ptr<HittableConcept> clone() const = 0;
};

/**
 * @brief Concrete model owning one geometry and its intersection strategy.
 *
 * @tparam GeometryT The shape being erased, e.g. @ref Sphere.
 * @tparam HitStrategy Callable invoked as
 *         `hs(geometry, ray, interval, record)` to intersect that shape.
 */
template <typename GeometryT, typename HitStrategy>
class OwningHittableModel : public HittableConcept {
 public:
  /**
   * @brief Takes ownership of a geometry and the strategy that intersects it.
   *
   * @param geom The geometry to store.
   * @param hs The intersection strategy for @p geom.
   */
  explicit OwningHittableModel(GeometryT geom, HitStrategy hs)
      : geometry_(std::move(geom)), hit_strategy_(std::move(hs)) {}

  /**
   * @brief Intersects a ray by delegating to the stored strategy.
   *
   * @param r The ray to intersect.
   * @param t Range of ray parameters an intersection is accepted in.
   * @param[out] record Filled in with the intersection on success.
   * @return true if the ray hits the stored geometry within @p t.
   */
  bool hit(const Ray& r, const Interval& t, HitRecord& record) const override {
    return hit_strategy_(geometry_, r, t, record);
  }

  /**
   * @brief Copies this model, geometry and strategy included.
   *
   * @return An owning pointer to the copy.
   */
  std::unique_ptr<HittableConcept> clone() const override {
    return std::make_unique<OwningHittableModel>(*this);
  }

 private:
  GeometryT geometry_;        ///< The erased geometry.
  HitStrategy hit_strategy_;  ///< Strategy used to intersect it.
};
}  // namespace details

#endif  // INCLUDE_DETAILS_HITTABLE_CONCEPT_H_
