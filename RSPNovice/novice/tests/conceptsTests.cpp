#include <gtest/gtest.h>

#include <vector>
#include <string>
#include <cstddef>
#include <unordered_map>
#include <list>

#include "rsp/novice/concepts.hpp"

using namespace rsp::novice;

// MARK: - Hashable

struct NotHashable {};

static_assert(Hashable<int>);
static_assert(Hashable<std::size_t>);
static_assert(Hashable<std::string>);

static_assert(!Hashable<NotHashable>);

// MARK: - Sequence

static_assert(Sequence<std::vector<int>, int>);
static_assert(Sequence<std::string, char>);
static_assert(Sequence<std::list<bool>, bool>);

static_assert(!Sequence<bool, bool>);
static_assert(!Sequence<std::unordered_map<int, int>, int>);
