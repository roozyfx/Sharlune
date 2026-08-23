#ifndef INCLUDE_RNG_H_
#define INCLUDE_RNG_H_

#include "common.h"
#include "vectormath.h"

/**
 * @file rng.h
 * @brief Random sampling helpers used by anti-aliasing and scattering.
 *
 * Every generator here draws from a thread-local engine, so they are safe to
 * call from the worker threads spawned by render().
 */

/**
 * @brief Draws a uniform random scalar in [0, 1].
 *
 * @return A random value in [0, 1].
 */
Float random_number();

/**
 * @brief Draws a uniform random scalar in a given range.
 *
 * @param min Lower bound of the range.
 * @param max Upper bound of the range.
 * @return A random value in [min, max].
 */
Float random_number(const Float min, const Float max);

/**
 * @brief Draws a vector whose components are each uniform in a given range.
 *
 * @param min Lower bound for every component.
 * @param max Upper bound for every component.
 * @return A random vector in the cube [min, max]^3.
 */
Vec3 random_vec3(const Float min, const Float max);

/**
 * @brief Draws a direction uniformly distributed over the unit sphere.
 *
 * @return A random unit vector.
 */
Vec3 random_unit_vector();

/**
 * @brief Draws a direction on the hemisphere around a surface normal.
 *
 * @param normal Surface normal defining the hemisphere.
 * @return A random unit vector in the same hemisphere as @p normal.
 */
Vec3 random_on_half_sphere(const Vec3& normal);

#endif  // INCLUDE_RNG_H_
