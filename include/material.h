#ifndef INCLUDE_MATERIAL_H_
#define INCLUDE_MATERIAL_H_
#include <variant>

#include "vectormath.h"

/**
 * @file material.h
 * @brief The closed set of surface materials the renderer understands.
 *
 * Materials are a closed set of types with an open set of operations, so they
 * are modelled as a std::variant visited by operations such as Scatter.
 */

// TODO
/// A reflective surface, optionally roughened by @ref Metal::fuzz.
struct Metal {
  Color albedo;  ///< Colour the reflected ray is attenuated by.
  Float fuzz;    ///< Radius of the random perturbation added to reflections.
};

/// A matte surface that scatters incoming rays diffusely.
struct Lambertian {
  Color albedo;  ///< Colour the scattered ray is attenuated by.
};

/// A transparent surface that both refracts and reflects.
struct Dielectric {
  Color albedo;            ///< Colour the transmitted ray is attenuated by.
  Float refraction_index;  ///< Index of refraction relative to the outside.

  /**
   * @brief Fresnel reflectance via Schlick's approximation.
   *
   * @param cosine Cosine of the angle between the incident ray and the normal.
   * @param refraction_index Ratio of refractive indices across the boundary.
   * @return Probability in [0, 1] that the ray is reflected rather than
   *         refracted.
   */
  static Float reflectance(Float cosine, Float refraction_index);
};

/// Any material a @ref RenderNode can carry.
using Material = std::variant<Metal, Lambertian, Dielectric>;

#endif  // INCLUDE_COLOR_FUNCTIONS_H_
