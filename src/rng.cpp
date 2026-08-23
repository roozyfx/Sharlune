#include "rng.h"

#include <random>

#include "vectormath.h"

/**
 * @file rng.cpp
 * @brief Thread-local random number generation.
 */

Float random_number() {
  static thread_local std::uniform_real_distribution<Float> distribution(
      Float(0), Float(1));
  static thread_local std::mt19937 generator(std::random_device{}());

  return distribution(generator);
}

Float random_number(const Float min, const Float max) {
  return min + (max - min) * random_number();
}

Vec3 random_vec3(const Float min, const Float max) {
  return Vec3(random_number(min, max), random_number(min, max),
              random_number(min, max));
}

Vec3 random_unit_vector() {
  // Rejection sampling: keep drawing inside the [-1, 1] cube until the sample
  // also falls inside the unit sphere, then project it onto the surface. The
  // lower bound rejects samples too short to normalize without overflowing.
  while (true) {
    // generate a random vector in [-1, -1] cube
    Vec3 v = random_vec3(-1, 1);
    if (length_squared(v) >= Float(1e-160) and length_squared(v) <= 1) {
      return normalize(v);
    }
  }
}

Vec3 random_on_half_sphere(const Vec3& normal) {
  auto u{random_unit_vector()};
  return dot(u, normal) > Float(0.) ? u : -u;
}
