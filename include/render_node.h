#ifndef INCLUDE_RENDER_NODE_H_
#define INCLUDE_RENDER_NODE_H_

#include "hittable.h"
#include "material.h"

/**
 * @file render_node.h
 * @brief One renderable entity: a geometry paired with a material.
 */

/**
 * @brief A shape in the scene together with the material it is made of.
 *
 * Geometry and material are kept apart everywhere else in the renderer — the
 * open set of shapes behind @ref Hittable, the closed set of materials in
 * @ref Material — and this is where the two are joined.
 */
class RenderNode {
  Hittable geometry_;  ///< The shape of this node.
  Material material_;  ///< The material the shape is made of.

 public:
  /**
   * @brief Builds a node from a geometry and a material.
   *
   * @param geom The (type-erased) geometry, consumed by the node.
   * @param mat The material to shade the geometry with.
   */
  explicit RenderNode(Hittable&& geom, Material mat)
      : geometry_(std::move(geom)),
        material_(mat) {}

  /**
   * @brief Returns the geometry of this node.
   *
   * @return A const reference of the geometry handle;
   */
  inline const Hittable& geometry() const { return geometry_; }

  /**
   * @brief Returns the material of this node.
   *
   * @return A const reference of the material.
   */
  inline const Material& material() const { return material_; }
};

#endif  // INCLUDE_RENDER_NODE_H_
