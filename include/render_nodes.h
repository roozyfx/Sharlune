#ifndef INCLUDE_HITTABLES_H_
#define INCLUDE_HITTABLES_H_
#include <vector>

#include "hit_record.h"
#include "interval.h"
#include "render_node.h"
#include "types.h"

/**
 * @file render_nodes.h
 * @brief The scene: a flat collection of renderable nodes.
 */

/**
 * @brief A utility class for a collection of hittable items.
 *
 * Owns the nodes making up the scene and answers the one question the renderer
 * asks of it: what does this ray hit first?
 */
class RenderNodes {
  using NodePtr = UPtr<RenderNode>;
  using RenderNodesCollection = std::vector<NodePtr>;

  RenderNodesCollection render_nodes_{};  ///< The nodes making up the scene.

 public:
  /// Constructs an empty scene.
  RenderNodes() : render_nodes_{} {}

  /**
   * @brief Adds a node to the scene, taking ownership of it.
   *
   * @param h The node to add.
   */
  inline void add(NodePtr&& h) { render_nodes_.push_back(std::move(h)); }

  /// Removes every node from the scene.
  inline void clear() { render_nodes_.clear(); }

  /**
   * @brief Finds the nearest intersection of a ray with the scene.
   *
   * Tests every node in turn, shrinking the accepted range to the closest hit
   * found so far, and reports the winner including its material.
   *
   * @param r The ray to trace.
   * @param tt Range of ray parameters an intersection is accepted in.
   * @param[out] record Filled in with the nearest intersection on success;
   *             left untouched otherwise.
   * @return true if the ray hits any node within @p tt.
   *
   * @note An extremely inefficient solution: it is a linear scan over the whole
   *       scene, with no acceleration structure.
   */
  // TODO Not a good name, find a better one.
  bool hit_all(const Ray& r, Interval tt, HitRecord& record) const;
};

#endif  // INCLUDE_HITTABLES_H_
