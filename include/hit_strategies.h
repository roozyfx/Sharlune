#ifndef INCLUDE_HIT_STRATEGIES_H_
#define INCLUDE_HIT_STRATEGIES_H_

class Sphere;
class Cube;
class Cylinder;
class Ray;
struct HitRecord;
struct Interval;

/**
 * @file hit_strategies.h
 * @brief Ray-intersection routines, one per supported geometry.
 *
 * Strategy pattern: intersection lives outside the geometry types, so a new
 * shape only needs a new free function here plus an overload in
 * @ref HitStrategy.
 */

/**
 * @brief Intersects a ray with a sphere.
 *
 * Solves the quadratic for the ray-sphere intersection and keeps the nearest
 * root inside @p t.
 *
 * @param s The sphere to intersect.
 * @param r The ray to intersect with.
 * @param t Range of ray parameters an intersection is accepted in.
 * @param[out] record Filled in with hit point, normal and ray parameter on
 *             success; left untouched otherwise.
 * @return true if the ray hits the sphere within @p t.
 */
bool hit_sphere(const Sphere& s, const Ray& r, const Interval& t,
                HitRecord& record);

/**
 * @brief Intersects a ray with an axis-aligned cube.
 *
 * Uses the slab method, then derives the face normal from the dominant axis of
 * the hit point relative to the centre.
 *
 * @param c The cube to intersect.
 * @param r The ray to intersect with.
 * @param t Range of ray parameters an intersection is accepted in.
 * @param[out] record Filled in with hit point, normal and ray parameter on
 *             success; left untouched otherwise.
 * @return true if the ray hits the cube within @p t.
 */
bool hit_cube(const Cube& c, const Ray& r, const Interval& t,
              HitRecord& record);

/**
 * @brief Intersects a ray with a cylinder.
 *
 * @param c The cylinder to intersect.
 * @param r The ray to intersect with.
 * @param t Range of ray parameters an intersection is accepted in.
 * @param[out] record Filled in with hit point, normal and ray parameter on
 *             success; left untouched otherwise.
 * @return true if the ray hits the cylinder within @p t.
 *
 * @warning Declared but not yet implemented; linking fails if the
 *          @ref HitStrategy overload for @ref Cylinder is instantiated.
 */
bool hit_cylinder(const Cylinder& c, const Ray& r, const Interval& t,
                  HitRecord& record);

/**
 * @brief Callable dispatching each geometry to its intersection routine.
 *
 * This is the strategy handed to @ref Hittable at construction; overload
 * resolution on the geometry type picks the right routine at compile time.
 */
class HitStrategy {
 public:
  /**
   * @brief Dispatches to hit_sphere().
   *
   * @param s The sphere to intersect.
   * @param r The ray to intersect with.
   * @param t Range of ray parameters an intersection is accepted in.
   * @param[out] record Filled in with the intersection on success.
   * @return true if the ray hits the sphere within @p t.
   */
  bool operator()(const Sphere& s, const Ray& r, const Interval& t,
                  HitRecord& record) const {
    return hit_sphere(s, r, t, record);
  }

  /**
   * @brief Dispatches to hit_cube().
   *
   * @param c The cube to intersect.
   * @param r The ray to intersect with.
   * @param t Range of ray parameters an intersection is accepted in.
   * @param[out] record Filled in with the intersection on success.
   * @return true if the ray hits the cube within @p t.
   */
  bool operator()(const Cube& c, const Ray& r, const Interval& t,
                  HitRecord& record) const {
    return hit_cube(c, r, t, record);
  }

  /**
   * @brief Dispatches to hit_cylinder().
   *
   * @param c The cylinder to intersect.
   * @param r The ray to intersect with.
   * @param t Range of ray parameters an intersection is accepted in.
   * @param[out] record Filled in with the intersection on success.
   * @return true if the ray hits the cylinder within @p t.
   */
  bool operator()(const Cylinder& c, const Ray& r, const Interval& t,
                  HitRecord& record) const {
    return hit_cylinder(c, r, t, record);
  }
};

#endif  // INCLUDE_HIT_STRATEGIES_H_
