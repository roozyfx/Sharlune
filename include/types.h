#ifndef INCLUDE_TYPES_H_
#define INCLUDE_TYPES_H_

#include <memory>

/**
 * @file types.h
 * @brief Short aliases for the smart pointer types used across the project.
 */

/// Convenience alias for std::unique_ptr.
template <typename T>
using UPtr = std::unique_ptr<T>;

#endif  // INCLUDE_TYPES_H_
