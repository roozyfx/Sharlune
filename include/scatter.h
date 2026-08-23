#ifndef INCLUDE_SCATTER_H_
#define INCLUDE_SCATTER_H_

#include "hit_record.h"
#include "material.h"
#include "ray.h"
#include "vectormath.h"

/**
 * @file scatter.h
 * @brief The scattering visitor over the @ref Material variant.
 */

/**
 * @brief Visitor computing the outgoing ray produced by a material.
 *
 * One overload per alternative of @ref Material, so that std::visit picks the
 * right scattering model for whichever material was hit. Adding a new
 * operation on materials means writing a new visitor like this one, without
 * touching the material types themselves.
 */
struct Scatter {
  /**
   * @brief Scatters a ray off a metallic surface by reflecting it.
   *
   * The reflected direction is perturbed by Metal::fuzz, which can push it
   * below the surface; the return value reports whether that happened.
   *
   * @param material The metal that was hit.
   * @param in_ray The incoming ray.
   * @param rec Record of the intersection.
   * @param[out] attenuation Colour the scattered ray is attenuated by.
   * @param[out] out_ray The reflected ray.
   * @return true if the reflected ray leaves the surface, false if it was
   *         fuzzed into the surface and should be absorbed.
   */
  bool operator()(const Metal& material, const Ray& in_ray,
                  const HitRecord& rec, Color& attenuation, Ray& out_ray) const;

  /**
   * @brief Scatters a ray off a matte surface in a random diffuse direction.
   *
   * The incoming ray is unused: a Lambertian surface scatters independently of
   * the direction it was hit from.
   *
   * @param material The matte surface that was hit.
   * @param rec Record of the intersection.
   * @param[out] attenuation Colour the scattered ray is attenuated by.
   * @param[out] out_ray The diffusely scattered ray.
   * @return Always true; a Lambertian surface always scatters.
   */
  bool operator()(const Lambertian& material, const Ray&, const HitRecord& rec,
                  Color& attenuation, Ray& out_ray) const;

  /**
   * @brief Refracts or reflects a ray at a transparent surface.
   *
   * Refracts according to Snell's law, falling back to reflection on total
   * internal reflection or with the probability given by
   * Dielectric::reflectance().
   *
   * @param material The dielectric that was hit.
   * @param in_ray The incoming ray.
   * @param rec Record of the intersection.
   * @param[out] attenuation Colour the outgoing ray is attenuated by.
   * @param[out] out_ray The refracted or reflected ray.
   * @return Always true; a dielectric never absorbs the ray.
   */
  bool operator()(const Dielectric& material, const Ray& in_ray,
                  const HitRecord& rec, Color& attenuation, Ray& out_ray) const;
};

#endif  // INCLUDE_SCATTER_H_
