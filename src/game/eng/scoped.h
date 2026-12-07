#pragma once

#include "eng/api.h"

// RAII for engine handles (docs/ARCHITECTURE.md 8), only for a create/free pair inside one block with no early exit
// in between, so that the destructor frees where the free call stood. Entities that belong to objects keep their
// explicit destroy functions: freeing a parent frees its children, and creation order is render and pick order.
namespace eng {
class ScopedPivot { // CreatePivot in the constructor, FreeEntity in the destructor
public:
	explicit ScopedPivot(Entity parent = {}) : pivot_(CreatePivot(parent)) {}
	~ScopedPivot() { FreeEntity(pivot_); }
	ScopedPivot(const ScopedPivot &) = delete;
	ScopedPivot &operator=(const ScopedPivot &) = delete;
	operator Entity() const { return pivot_; }

private:
	Entity pivot_;
};
} // namespace eng
