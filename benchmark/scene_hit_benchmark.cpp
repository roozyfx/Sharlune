/**
 * @file scene_hit_benchmark.cpp
 * @brief Benchmarks for the ray-scene intersection path, the renderer's hottest
 *        loop.
 *
 * Three layers, from the bottom up, so a regression or a win can be pinned to
 * the layer that caused it:
 *
 *  - BM_SphereHit_Direct:      hit_sphere() called directly; the arithmetic
 *                              floor.
 *  - BM_SphereHit_TypeErased:  the same sphere behind a @ref Hittable; adds the
 *                              pointer chase and virtual call of type erasure.
 *  - BM_SceneHitAll/N:         RenderNodes::hit_all() over a scene of N
 *                              spheres; the full nearest-hit search the
 *                              integrator performs for every bounce.
 *
 * Every benchmark traces the same fixed, seeded batch of rays and reports
 * throughput as rays per second (items_per_second).
 */

#include <benchmark/benchmark.h>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <random>
#include <vector>

#include "basic_geometries.h"
#include "hit_record.h"
#include "hit_strategies.h"
#include "hittable.h"
#include "interval.h"
#include "material.h"
#include "ray.h"
#include "render_node.h"
#include "render_nodes.h"
#include "vectormath.h"

namespace {

constexpr std::size_t kRayBatch = 1024;
constexpr unsigned kSeed = 20261213u;  // fixed, so runs are comparable

/// The same acceptance range the camera uses for primary and bounce rays.
const Interval kRange{Float(0.001), INF};

/**
 * Rays from the origin through a 2x2 window at z = -1. Against the scenes below
 * 10-20% of them hit something, so both the early-out miss path and the full
 * hit path are exercised (see the hit_ratio counter).
 */
std::vector<Ray> make_rays(std::size_t count) {
  std::mt19937 rng(kSeed);
  std::uniform_real_distribution<Float> xy(Float(-1), Float(1));
  std::vector<Ray> rays;
  rays.reserve(count);
  for (std::size_t i = 0; i < count; ++i) {
    rays.emplace_back(Point3(0, 0, 0), Vec3(xy(rng), xy(rng), Float(-1)));
  }
  return rays;
}

/**
 * A scene of @p count spheres laid out on a square grid facing the camera,
 * spread in depth so the nearest-hit search really has to shrink its interval.
 */
std::unique_ptr<RenderNodes> make_scene(std::size_t count) {
  auto world = std::make_unique<RenderNodes>();
  std::size_t side = 1;
  while (side * side < count) ++side;

  const Float spacing = Float(4) / static_cast<Float>(side);
  const Float radius = spacing * Float(0.35);
  for (std::size_t i = 0; i < count; ++i) {
    const auto gx = static_cast<Float>(i % side);
    const auto gy = static_cast<Float>(i / side);
    const Point3 center(-2 + spacing * (gx + Float(0.5)),
                        -2 + spacing * (gy + Float(0.5)),
                        Float(-3) - static_cast<Float>(i % 3));
    Hittable geom(Sphere(center, radius), HitStrategy());
    world->add(std::make_unique<RenderNode>(std::move(geom),
                                            Lambertian{Color(128, 128, 128)}));
  }
  return world;
}

const Sphere kSphere(Point3(0, 0, -3), Float(1));

void BM_SphereHit_Direct(benchmark::State& state) {
  const auto rays = make_rays(kRayBatch);
  HitRecord rec;
  for (auto _ : state) {
    for (const auto& r : rays) {
      benchmark::DoNotOptimize(hit_sphere(kSphere, r, kRange, rec));
    }
    benchmark::ClobberMemory();
  }
  state.SetItemsProcessed(state.iterations() *
                          static_cast<std::int64_t>(rays.size()));
}
BENCHMARK(BM_SphereHit_Direct);

void BM_SphereHit_TypeErased(benchmark::State& state) {
  const auto rays = make_rays(kRayBatch);
  const Hittable sphere(kSphere, HitStrategy());
  HitRecord rec;
  for (auto _ : state) {
    for (const auto& r : rays) {
      benchmark::DoNotOptimize(hit(sphere, r, kRange, rec));
    }
    benchmark::ClobberMemory();
  }
  state.SetItemsProcessed(state.iterations() *
                          static_cast<std::int64_t>(rays.size()));
}
BENCHMARK(BM_SphereHit_TypeErased);

void BM_SceneHitAll(benchmark::State& state) {
  const auto n = static_cast<std::size_t>(state.range(0));
  const auto world = make_scene(n);
  const auto rays = make_rays(kRayBatch);
  HitRecord rec;
  std::int64_t hits = 0;
  for (auto _ : state) {
    for (const auto& r : rays) {
      bool h = world->hit_all(r, kRange, rec);
      hits += h;
      benchmark::DoNotOptimize(h);
    }
    benchmark::ClobberMemory();
  }
  state.SetItemsProcessed(state.iterations() *
                          static_cast<std::int64_t>(rays.size()));
  state.counters["objects"] = static_cast<double>(n);
  // Sanity check that the scene is neither empty nor a wall: fraction of rays
  // that hit something.
  state.counters["hit_ratio"] = benchmark::Counter(
      static_cast<double>(hits) /
      static_cast<double>(state.iterations() *
                          static_cast<std::int64_t>(rays.size())));
}
BENCHMARK(BM_SceneHitAll)->RangeMultiplier(4)->Range(1, 256);

}  // namespace
