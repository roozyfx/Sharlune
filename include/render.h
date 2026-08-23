#ifndef INCLUDE_RENDER_H_
#define INCLUDE_RENDER_H_

#include "camera.h"
#include "film.h"
#include "render_nodes.h"

/**
 * @file render.h
 * @brief Entry points that drive a full render.
 */

/**
 * @brief Renders the whole image on the calling thread.
 *
 * Walks the image row by row, reporting progress every 20 rows, and writes the
 * finished buffer to @p film. Kept as the simple reference against which the
 * multi-threaded render() can be compared.
 *
 * @param[in,out] camera Camera defining the view and accumulating the pixels.
 * @param[in,out] film Output target the finished image is written to.
 * @param world The scene to trace rays against.
 */
void render_single_thread(Camera& camera, Film& film,
                          const RenderNodes* const world);

/**
 * @brief Renders the image in parallel, then writes it out.
 *
 * Splits the image into one horizontal block per hardware thread, renders the
 * blocks concurrently, joins them and writes the result to @p film. Threads
 * never share a row, so no synchronization is needed beyond the join.
 *
 * @param[in,out] camera Camera defining the view; used to colour pixels.
 * @param[in,out] film Output target the finished image is written to.
 * @param world The scene to trace rays against.
 */
void render(Camera& camera, Film& film, const RenderNodes* const world);

#endif  // INCLUDE_RENDER_H_
