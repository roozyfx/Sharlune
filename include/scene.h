#ifndef INCLUDE_SCENE_H_
#define INCLUDE_SCENE_H_

#include "render_nodes.h"
#include "types.h"

/**
 * @file scene.h
 * @brief Construction of the scene to be rendered.
 */

/**
 * @brief Builds the hard-coded demo scene.
 *
 * @return An owning pointer to a scene of spheres with assorted materials.
 */
UPtr<RenderNodes> create_world();

#endif  // INCLUDE_SCENE_H_
