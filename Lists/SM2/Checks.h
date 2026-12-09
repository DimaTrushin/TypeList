#pragma once

#include "Table.h"

#include <type_traits>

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

enum class CheckResult { Passed, Failed };
//------------------------------------------------------------------------------
// The chain of checks: ReportFirstCheck, DeferEach, DeferUnless
//------------------------------------------------------------------------------

namespace detail {
using Logic::False;

// Deferred is a list of Type_t<Check> of the failed checks. Only the first
// Check is instantiated, so that several mistakes give one error.
template<class Deferred>
struct ReportFirstCheck : Type_t<TL::List<>> {};

template<template<class...> class List, class First, class... Rest>
struct ReportFirstCheck<List<First, Rest...>>
    : Type_t<TL::List<typename First::type::type>> {};

template<template<class> class Check>
struct Defer {
  template<class Candidate>
  using type = Type_t<Check<Candidate>>;
};

// The checks of the failed candidates, in their order.
template<template<class> class Check, class Failed>
using DeferEach = TL::fast::Map<Defer<Check>::template type, Failed>;

template<bool isValid, class Check>
using DeferUnless = IfElse<isValid, TL::List<>, TL::List<Type_t<Check>>>;
//------------------------------------------------------------------------------
// The checks of the options: OptionChecks
//------------------------------------------------------------------------------

enum class OptionKind { Data, Context, QueueCapacity, Unknown };

template<class Option>
constexpr OptionKind optionKind = OptionKind::Unknown;

template<class... Ts>
constexpr OptionKind optionKind<Data<Ts...>> = OptionKind::Data;

template<>
inline constexpr OptionKind optionKind<DeducedData> = OptionKind::Data;

template<class... Ts>
constexpr OptionKind optionKind<Context<Ts...>> = OptionKind::Context;

template<int capacity>
constexpr OptionKind optionKind<QueueCapacity<capacity>> =
    OptionKind::QueueCapacity;

template<class Option>
constexpr bool hasNoCapacity = false;

template<int capacity>
constexpr bool hasNoCapacity<QueueCapacity<capacity>> = capacity < 1;

template<class Option>
struct CheckOptionKind_t {
  static constexpr bool isKnownOption = False<Option>;
  static_assert(isKnownOption,
                "The arguments of State Machine template after the transition "
                "table MUST be SM2::Data<...>, SM2::DeducedData, "
                "SM2::Context<...> or SM2::QueueCapacity<N>!");
  using type = TL::List<>;
};

template<class Option>
struct CheckOneOption_t {
  static constexpr OptionKind kind = optionKind<Option>;
  static_assert(kind != OptionKind::Data,
                "State Machine template MUST get at most one data "
                "specification (SM2::Data<...> or SM2::DeducedData)!");
  static_assert(kind != OptionKind::Context,
                "State Machine template MUST get at most one "
                "SM2::Context<...>!");
  static_assert(kind != OptionKind::QueueCapacity,
                "State Machine template MUST get at most one "
                "SM2::QueueCapacity<N>!");
  using type = TL::List<>;
};

template<class Option>
struct CheckCapacity_t {
  static constexpr bool hasCapacity = False<Option>;
  static_assert(hasCapacity,
                "The capacity N of SM2::QueueCapacity<N> MUST be positive!");
  using type = TL::List<>;
};

template<class Spec>
struct ContextTypes_t : Type_t<TL::List<>> {};

template<class... Ts>
struct ContextTypes_t<Context<Ts...>> : Type_t<TL::List<Ts...>> {};

template<class... Options>
struct OptionChecks {
  template<OptionKind kind>
  struct isKind {
    template<class Option>
    using type = Bool_t<optionKind<Option> == kind>;
  };
  template<OptionKind kind>
  using OfKind =
      TL::fast::Filter<isKind<kind>::template type, TL::List<Options...>>;
  template<OptionKind kind>
  using Repeated =
      TL::fast::PopFront<OfKind<kind>, !TL::fast::isEmpty<OfKind<kind>>>;
  template<class Option>
  using hasNoCapacity_t = Bool_t<hasNoCapacity<Option>>;

  using type = TL::fast::Merge<
      DeferEach<CheckOptionKind_t, OfKind<OptionKind::Unknown>>,
      DeferEach<CheckOneOption_t, Repeated<OptionKind::Data>>,
      DeferEach<CheckOneOption_t, Repeated<OptionKind::Context>>,
      DeferEach<CheckOneOption_t, Repeated<OptionKind::QueueCapacity>>,
      DeferEach<CheckCapacity_t,
                TL::fast::Filter<hasNoCapacity_t,
                                 OfKind<OptionKind::QueueCapacity>>>>;

  using DataSpec =
      TL::fast::Front<TL::fast::Append<OfKind<OptionKind::Data>, DeducedData>>;
  using ContextTypes = typename ContextTypes_t<TL::fast::Front<
      TL::fast::Append<OfKind<OptionKind::Context>, Context<>>>>::type;
};

// A part rejected by a check of the DSL has been reported where it entered
// the table: the check only makes the machine inert.
template<class T>
struct CheckNoRejected_t {
  using type = TL::List<>;
};
} // namespace detail
//------------------------------------------------------------------------------
// Checks
//------------------------------------------------------------------------------

// The checks of the machine of the table T with the Options, in the order:
// a part rejected by the DSL (reported already), the options. Only the first
// failed check is reported, so that a machine gives one error.
template<class T, class... Options>
struct Checks {
  using Chain = TL::fast::Merge2<
      detail::DeferUnless<!Table<T>::hasRejected, detail::CheckNoRejected_t<T>>,
      typename detail::OptionChecks<Options...>::type>;
  static_assert(TL::isList<typename detail::ReportFirstCheck<Chain>::type>);
  static constexpr CheckResult result =
      TL::fast::isEmpty<Chain> ? CheckResult::Passed : CheckResult::Failed;
};
} // namespace SM2
} // namespace ext
