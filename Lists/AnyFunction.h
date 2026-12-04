#pragma once

#include "AnyObject.h"
#include "AnyPtr.h"
#include "Callable.h"

#include <cstddef>

namespace ext {
namespace poly {
// Erased callables with the signature Sig, optionally const and/or noexcept.

template<class Sig, std::size_t Size = defaultObjectSize>
using Function = AnyObject<Callable<Sig>, Copyable, Size>;

template<class Sig, std::size_t Size = defaultObjectSize>
using MoveFunction = AnyObject<Callable<Sig>, Movable, Size>;

template<class Sig>
using FunctionRef = AnyRef<Callable<Sig>>;

template<class Sig>
using FunctionPtr = AnyPtr<Callable<Sig>>;
} // namespace poly
} // namespace ext
