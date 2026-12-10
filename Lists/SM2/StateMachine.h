#pragma once

#include "Node.h"

namespace ext {
namespace SM2 {
//------------------------------------------------------------------------------
// Options of a machine: Data, DeducedData, Context, QueueCapacity
//------------------------------------------------------------------------------

// The internal data of a machine: the types listed, or, by DeducedData (the
// default), the types that its functions take and that are not states,
// events or context, and the result of its init(f).
template<class... Ts>
struct Data {};

struct DeducedData {};

// The types that the parent of a machine gives by reference at every call.
template<class... Ts>
struct Context {};

// The number of events that the queue of a level holds.
template<int capacity>
struct QueueCapacity {};

namespace detail {
template<class... Ts>
constexpr OptionKind optionKind<Data<Ts...>> = OptionKind::Data;

template<>
inline constexpr OptionKind optionKind<DeducedData> = OptionKind::Data;

template<class... Ts>
constexpr OptionKind optionKind<Context<Ts...>> = OptionKind::Context;

template<int capacity>
constexpr OptionKind optionKind<QueueCapacity<capacity>> =
    OptionKind::QueueCapacity;

template<int capacity>
constexpr bool hasNoCapacity<QueueCapacity<capacity>> = capacity < 1;

template<class... Ts>
struct ListedTypes_t<Data<Ts...>> : Type_t<TL::List<Ts...>> {};

template<class... Ts>
struct ListedTypes_t<Context<Ts...>> : Type_t<TL::List<Ts...>> {};
} // namespace detail
//------------------------------------------------------------------------------
// StateMachine
//------------------------------------------------------------------------------

// The description of a machine: the transition table T and the Options. It
// is a tag: the object of the machine is made by Create<StateMachine<...>>.
// A class derived from it describes the same machine.
template<class T, class... Options>
struct StateMachine {
  using MachineSpec = StateMachine;

  StateMachine() = delete;
  StateMachine(const StateMachine&) = delete;
  StateMachine& operator=(const StateMachine&) = delete;
};
} // namespace SM2
} // namespace ext
