#include <gtest/gtest.h>

#include <vector>
#include <string>
#include <cstddef>

#include "rsp/novice/concepts.hpp"

using namespace rsp::novice;

// MARK: - Hashable

struct NotHashable {};

static_assert(Hashable<int>);
static_assert(Hashable<std::size_t>);
static_assert(Hashable<std::string>);
static_assert(!Hashable<NotHashable>);

