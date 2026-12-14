#pragma once

#include "Node.h"

namespace ext {
namespace SM2 {
//------------------------------------------------------------------------------
// Options of a machine: Data, DeducedData, Context, QueueCapacity
//------------------------------------------------------------------------------

template<class... Ts>
struct Data {};

struct DeducedData {};

template<class... Ts>
struct Context {};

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

template<int capacity>
constexpr int optionCapacity<QueueCapacity<capacity>> = capacity;

template<class... Ts>
struct ListedTypes_t<Data<Ts...>> : Type_t<TL::List<Ts...>> {};

template<class... Ts>
struct ListedTypes_t<Context<Ts...>> : Type_t<TL::List<Ts...>> {};
} // namespace detail
//------------------------------------------------------------------------------
// StateMachine
//------------------------------------------------------------------------------

template<class T, class... Options>
struct StateMachine {
  using MachineSpec = StateMachine;

  StateMachine() = delete;
  StateMachine(const StateMachine&) = delete;
  StateMachine& operator=(const StateMachine&) = delete;
};
} // namespace SM2
} // namespace ext
