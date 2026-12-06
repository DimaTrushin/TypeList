#pragma once

#include "Tuple.h"

#include <cassert>
#include <type_traits>
#include <utility>

namespace ext {
namespace poly {
namespace impl {
//--------------------------------------------------------------------------------
// ThisInfo, cast_this
//--------------------------------------------------------------------------------

namespace detail {
enum class ThisPass { Pointer, LvalueRef, RvalueRef };

template<class R, bool Noexcept, class... Params>
struct FnSig;

template<class R, class... Params>
struct FnSig<R, false, Params...> {
  using type = R(Params...);
};

template<class R, class... Params>
struct FnSig<R, true, Params...> {
  using type = R(Params...) noexcept;
};

template<class R, class T, bool Const, bool Noexcept, class... Args>
struct MemberInfo {
  static constexpr bool is_member = true;
  static constexpr bool is_const = Const;
  static constexpr bool is_noexcept = Noexcept;
  static constexpr ThisPass pass = ThisPass::Pointer;
  using Return = R;
  using Class = T;
  using ThisPtr = std::conditional_t<Const, const T*, T*>;
  using ErasedThis = std::conditional_t<Const, const void*, void*>;
  using ArgList = TL::List<Args...>;
};

template<class R, class First, bool Noexcept, class... Rest>
struct FreeInfo {
  static_assert(
      Logic::False<First>,
      "The first argument of a free function of MethodWrapper MUST be a "
      "pointer or a reference!");
};

template<class R, class A, bool Noexcept, class... Rest>
struct FreeInfo<R, A*, Noexcept, Rest...> {
  static constexpr bool is_member = false;
  static constexpr bool is_const = std::is_const_v<A>;
  static constexpr bool is_noexcept = Noexcept;
  static constexpr ThisPass pass = ThisPass::Pointer;
  using Return = R;
  using Class = std::remove_const_t<A>;
  using ThisPtr = A*;
  using ErasedThis = std::conditional_t<is_const, const void*, void*>;
  using ArgList = TL::List<Rest...>;
};

template<class R, class A, bool Noexcept, class... Rest>
struct FreeInfo<R, A&, Noexcept, Rest...> {
  static constexpr bool is_member = false;
  static constexpr bool is_const = std::is_const_v<A>;
  static constexpr bool is_noexcept = Noexcept;
  static constexpr ThisPass pass = ThisPass::LvalueRef;
  using Return = R;
  using Class = std::remove_const_t<A>;
  using ThisPtr = A*;
  using ErasedThis = std::conditional_t<is_const, const void*, void*>;
  using ArgList = TL::List<Rest...>;
};

template<class R, class A, bool Noexcept, class... Rest>
struct FreeInfo<R, A&&, Noexcept, Rest...> {
  static constexpr bool is_member = false;
  static constexpr bool is_const = std::is_const_v<A>;
  static constexpr bool is_noexcept = Noexcept;
  static constexpr ThisPass pass = ThisPass::RvalueRef;
  using Return = R;
  using Class = std::remove_const_t<A>;
  using ThisPtr = A*;
  using ErasedThis = std::conditional_t<is_const, const void*, void*>;
  using ArgList = TL::List<Rest...>;
};

template<class F>
struct ThisInfo {
  static_assert(
      Logic::False<F>,
      "The argument MUST be either a pointer to a member function or a "
      "pointer to a function whose first argument is a pointer or a "
      "reference!");
};

#define THIS_INFO_MEM(qual, isConst, isNoexcept)                               \
  template<class T, class R, class... Args>                                    \
  struct ThisInfo<R (T::*)(Args...) qual>                                      \
      : MemberInfo<R, T, isConst, isNoexcept, Args...> {}

THIS_INFO_MEM(, false, false);
THIS_INFO_MEM(noexcept, false, true);
THIS_INFO_MEM(const, true, false);
THIS_INFO_MEM(const noexcept, true, true);
THIS_INFO_MEM(&, false, false);
THIS_INFO_MEM(& noexcept, false, true);
THIS_INFO_MEM(const&, true, false);
THIS_INFO_MEM(const& noexcept, true, true);
#undef THIS_INFO_MEM

#define THIS_INFO_MEM_RVALUE(qual)                                             \
  template<class T, class R, class... Args>                                    \
  struct ThisInfo<R (T::*)(Args...) qual> {                                    \
    static_assert(Logic::False<T>,                                             \
                  "Members of the protocol MUST NOT be &&-qualified member "   \
                  "functions: AnyPtr accesses the object through a pointer, "  \
                  "i.e. as an lvalue!");                                       \
  }

THIS_INFO_MEM_RVALUE(&&);
THIS_INFO_MEM_RVALUE(&& noexcept);
THIS_INFO_MEM_RVALUE(const&&);
THIS_INFO_MEM_RVALUE(const&& noexcept);
#undef THIS_INFO_MEM_RVALUE

template<class R, class Arg1, class... Args>
struct ThisInfo<R (*)(Arg1, Args...)> : FreeInfo<R, Arg1, false, Args...> {};

template<class R, class Arg1, class... Args>
struct ThisInfo<R (*)(Arg1, Args...) noexcept>
    : FreeInfo<R, Arg1, true, Args...> {};
} // namespace detail

template<class F, class Concrete = typename detail::ThisInfo<F>::Class>
constexpr decltype(auto) cast_this(auto* This) noexcept {
  using I = detail::ThisInfo<F>;
  static_assert(std::is_convertible_v<Concrete*, typename I::Class*>,
                "The class of a member of Members<T> MUST be T or an "
                "accessible unambiguous base of T!");
  using ConcretePtr =
      std::conditional_t<I::is_const, const Concrete*, Concrete*>;
  auto* obj = static_cast<typename I::ThisPtr>(static_cast<ConcretePtr>(This));
  if constexpr (I::pass == detail::ThisPass::Pointer) {
    return obj;
  } else if constexpr (I::pass == detail::ThisPass::LvalueRef) {
    return *obj;
  } else {
    return std::move(*obj);
  }
}

template<auto f,
         class Concrete = typename detail::ThisInfo<Values::TypeOf<f>>::Class>
constexpr decltype(auto) cast_this(auto* This) noexcept {
  return cast_this<Values::TypeOf<f>, Concrete>(This);
}
//--------------------------------------------------------------------------------
// MethodWrapper, MethodWrapperSignature, MethodWrapperPtrType
//--------------------------------------------------------------------------------

namespace detail {
template<class Info, class ArgList = typename Info::ArgList>
struct ErasedSig;

template<class Info, class... Args>
struct ErasedSig<Info, TL::List<Args...>> {
  using type = typename FnSig<typename Info::Return, Info::is_noexcept,
                              typename Info::ErasedThis, Args...>::type;
};

template<auto f, class Concrete, class Info,
         class ArgList = typename Info::ArgList>
struct Wrap;

template<auto f, class Concrete, class Info, class... Args>
struct Wrap<f, Concrete, Info, TL::List<Args...>> {
  using R = typename Info::Return;
  using ErasedThis = typename Info::ErasedThis;
  static R invoke(ErasedThis This, Args... args) noexcept(Info::is_noexcept) {
    if constexpr (Info::is_member) {
      return (cast_this<decltype(f), Concrete>(This)->*f)(
          std::forward<Args>(args)...);
    } else {
      return f(cast_this<decltype(f), Concrete>(This),
               std::forward<Args>(args)...);
    }
  }

  static constexpr auto value = &invoke;
};

template<auto f, class Concrete = typename ThisInfo<Values::TypeOf<f>>::Class>
struct MethodWrapperImpl {
  using Info = ThisInfo<Values::TypeOf<f>>;
  using signature = typename ErasedSig<Info>::type;
  using value_type = signature*;
  static constexpr value_type value = Wrap<f, Concrete, Info>::value;
};
} // namespace detail

template<auto f>
struct MethodWrapper_t : detail::MethodWrapperImpl<f> {};

template<auto f>
constexpr auto MethodWrapper = MethodWrapper_t<f>::value;

template<class WF>
struct MethodWrapper_w : MethodWrapper_t<WF::value> {};

template<class WF>
constexpr auto MethodWrapper_u = MethodWrapper_w<WF>::value;

template<auto f>
using MethodWrapperSignature = typename detail::MethodWrapperImpl<f>::signature;

template<auto f>
struct MethodWrapperSignature_t : Values::Type_t<MethodWrapperSignature<f>> {};

template<class WF>
struct MethodWrapperSignature_w : MethodWrapperSignature_t<WF::value> {};

template<class WF>
using MethodWrapperSignature_u = typename MethodWrapperSignature_w<WF>::type;

template<auto f>
using MethodWrapperPtrType = typename detail::MethodWrapperImpl<f>::value_type;

template<auto f>
struct MethodWrapperPtrType_t : Values::Type_t<MethodWrapperPtrType<f>> {};

template<class WF>
struct MethodWrapperPtrType_w : MethodWrapperPtrType_t<WF::value> {};

template<class WF>
using MethodWrapperPtrType_u = typename MethodWrapperPtrType_w<WF>::type;
//--------------------------------------------------------------------------------
// isThisConst
//--------------------------------------------------------------------------------

template<class F>
struct isThisConst_t : Values::Bool_t<detail::ThisInfo<F>::is_const> {};

template<class F>
constexpr bool isThisConst = isThisConst_t<F>::value;

template<class WF>
struct isThisConst_w : isThisConst_t<typename WF::type> {};

template<class WF>
constexpr bool isThisConst_u = isThisConst_w<WF>::value;

template<auto f>
struct isThisConstF_t : isThisConst_t<Values::TypeOf<f>> {};

template<auto f>
constexpr bool isThisConstF = isThisConstF_t<f>::value;

template<class WF>
struct isThisConstF_w : isThisConstF_t<WF::value> {};

template<class WF>
constexpr bool isThisConstF_u = isThisConstF_w<WF>::value;
//--------------------------------------------------------------------------------
// isThisConstForAll
//--------------------------------------------------------------------------------

namespace detail {
template<class TList, bool isCorrect = AL::isList<TList>>
struct isThisConstForAllImpl {
  static_assert(AL::isList<TList>,
                "The argument of isThisConstForAll MUST be an element list!");
};

template<class TList>
struct isThisConstForAllImpl<TList, true>
    : AL::fast::ifAllT_t<isThisConstF_t, std::remove_cv_t<TList>> {};
} // namespace detail

template<class TList>
struct isThisConstForAll_t : detail::isThisConstForAllImpl<TList> {};

template<class TList>
constexpr bool isThisConstForAll = isThisConstForAll_t<TList>::value;

template<class WList>
struct isThisConstForAll_w : isThisConstForAll_t<typename WList::type> {};

template<class WList>
constexpr bool isThisConstForAll_u = isThisConstForAll_w<WList>::value;
//--------------------------------------------------------------------------------
// VTable, vTable
//--------------------------------------------------------------------------------

namespace detail {

template<class TList, bool isCorrect = AL::isList<TList>>
struct VTableTypeImpl {
  static_assert(AL::isList<TList>,
                "The argument of VTable MUST be a list of pointers to member "
                "functions of a class!");
  using type = void;
};

template<class TList>
struct VTableTypeImpl<TList, true> {
  using type = TL::fast::Convert<
      TL::fast::MapFromAL<MethodWrapperPtrType, std::remove_cv_t<TList>>,
      Values::Tuple>;
};
} // namespace detail

template<class TList>
struct VTable_t : detail::VTableTypeImpl<TList> {};

template<class TList>
using VTable = typename VTable_t<TList>::type;

template<class WList>
struct VTable_w : VTable_t<typename WList::type> {};

template<class WList>
using VTable_u = typename VTable_w<WList>::type;

namespace detail {

template<class TList, class Concrete, bool isCorrect = AL::isList<TList>>
struct VTableImpl {
  static_assert(AL::isList<TList>,
                "The first argument of vTable MUST be a list of pointers to "
                "member functions of a class!");
};

template<class TableType, class TList>
struct With;

template<class TList, class Concrete>
struct VTableImpl<TList, Concrete, true> {
private:
  template<auto f>
  struct Wrapper : MethodWrapperImpl<f, Concrete> {};

  using FuncList = AL::fast::MapT<Wrapper, std::remove_cv_t<TList>>;

public:
  using value_type = VTable<TList>;
  static constexpr value_type value = With<value_type, FuncList>::init();
};

template<class TableType, template<auto...> class TList, auto... fs>
struct With<TableType, TList<fs...>> {
  static constexpr auto init() {
    return TableType{fs...};
  }
};
} // namespace detail

template<class TList, class Concrete>
struct vTable_t : detail::VTableImpl<TList, Concrete> {};

template<class TList, class Concrete>
constexpr auto vTable = vTable_t<TList, Concrete>::value;

template<class WList, class WConcrete>
struct vTable_w : vTable_t<typename WList::type, typename WConcrete::type> {};

template<class WList, class WConcrete>
constexpr auto vTable_u = vTable_w<WList, WConcrete>::value;
//--------------------------------------------------------------------------------
// hasMatchingVTable
//--------------------------------------------------------------------------------

namespace detail {
// Signature-capture base only. Do not use as a real object type.
struct SignatureCapture {};

template<class Data>
using RawProtocol = std::remove_const_t<Data>;

struct ExtendsTag {};

template<template<class> class>
struct TemplateTag {};

template<class P>
concept HasInterface =
    requires { typename TemplateTag<P::template Interface>; };

template<class P>
concept HasMembers = requires { typename TemplateTag<P::template Members>; };

template<class P>
struct OwnPartCheck {
  static_assert(HasInterface<P> == HasMembers<P>,
                "A protocol MUST declare both Interface and Members or neither "
                "of them!");
  static_assert(HasInterface<P> || HasMembers<P> ||
                    std::is_base_of_v<ExtendsTag, P>,
                "A protocol without Interface and Members MUST extend other "
                "protocols!");
  static constexpr bool hasOwnPart = HasInterface<P> && HasMembers<P>;
};

template<class P, class T, bool = OwnPartCheck<P>::hasOwnPart>
struct MembersOfImpl {
  using type = AL::List<>;
};

template<class P, class T>
struct MembersOfImpl<P, T, true> {
  using type = typename P::template Members<T>;
};

template<class Data, class T>
using MembersOf = typename MembersOfImpl<RawProtocol<Data>, T>::type;

template<class P, class B, bool = OwnPartCheck<P>::hasOwnPart>
struct InterfaceOfImpl {
  using type = B;
};

template<class P, class B>
struct InterfaceOfImpl<P, B, true> {
  using type = typename P::template Interface<B>;
};

template<class Data, class B>
using InterfaceOf = typename InterfaceOfImpl<RawProtocol<Data>, B>::type;

template<class Data>
using CaptureInterface = InterfaceOf<Data, SignatureCapture>;

template<class Data>
using InterfaceMembers = MembersOf<Data, CaptureInterface<Data>>;

template<class TList>
using SignatureList = TL::MapFromAL<MethodWrapperPtrType, TList>;

template<class Data>
using InterfaceVTable = VTable<InterfaceMembers<Data>>;
} // namespace detail

// A (possibly const) class or struct. is_class excludes unions, arrays,
// pointers, references, enums, and built-ins.
template<class Data>
concept Protocol = std::is_class_v<Data> && !std::is_volatile_v<Data>;

template<class To, class From>
concept ProtocolConstFrom =
    Protocol<To> && Protocol<From> &&
    std::is_same_v<std::remove_const_t<To>, std::remove_const_t<From>> &&
    std::is_const_v<To> && !std::is_const_v<From>;
//--------------------------------------------------------------------------------
// Extends
//--------------------------------------------------------------------------------

// struct IBar : Extends<IFoo> { ... };
// It MUST NOT derive from Ps: the bases are deduced from the only Extends base
// of a protocol.
template<class... Ps>
struct Extends : detail::ExtendsTag {
  static_assert(sizeof...(Ps) > 0,
                "Extends MUST have at least one base protocol!");
  static_assert((Protocol<Ps> && ...),
                "The arguments of Extends MUST be protocols!");
  static_assert((!std::is_const_v<Ps> && ...),
                "The arguments of Extends MUST NOT be const!");
  static_assert(TL::hasNoDuplicates<TL::List<Ps...>>,
                "The arguments of Extends MUST NOT repeat!");
};

namespace detail {
template<class... Ps>
TL::List<Ps...> directBasesOf(const Extends<Ps...>*);

template<class P, bool isExtended = std::is_base_of_v<ExtendsTag, P>,
         bool isReachable = std::is_convertible_v<const P*, const ExtendsTag*>>
struct DirectBasesImpl {
  using type = TL::List<>;
};

template<class P>
struct DirectBasesImpl<P, true, true> {
  using type = decltype(directBasesOf(static_cast<const P*>(nullptr)));
};

template<class P>
struct DirectBasesImpl<P, true, false> {
  static_assert(Logic::False<P>, "A protocol MUST derive publicly from a "
                                 "single Extends listing all its bases!");
  using type = TL::List<>;
};

template<class P>
using DirectBases = typename DirectBasesImpl<RawProtocol<P>>::type;

// Depth-first, left to right, the protocol itself first, the first occurrence
// of every protocol kept.
template<class P, class Bases = DirectBases<P>>
struct LinearImpl;

template<class P, class... Bs>
struct LinearImpl<P, TL::List<Bs...>> {
  using type = TL::fast::NoDuplicates<
      TL::fast::Join<TL::List<TL::List<P>, typename LinearImpl<Bs>::type...>>>;
};

template<class P, class Rest>
struct PrependProtocol;

template<class P, class... Qs>
struct PrependProtocol<P, TL::List<Qs...>> {
  using type = TL::List<P, Qs...>;
};

// A protocol is never among its own bases, so one base adds no repeats.
template<class P, class B>
struct LinearImpl<P, TL::List<B>>
    : PrependProtocol<P, typename LinearImpl<B>::type> {};

template<class P>
struct LinearImpl<P, TL::List<>> {
  using type = TL::List<P>;
};

template<class P>
using Linear = typename LinearImpl<RawProtocol<P>>::type;

// using Hides = TL::List<Qs...>; (or any other type list) in a protocol takes
// the Interfaces of its bases Qs out of View. Their slots stay in the table:
// the conversions to Qs and call<Q, N> are unaffected.
template<class P>
concept HasHides = requires { typename P::Hides; };

// Not a type list is kept as is for HidesCheck to report it.
template<class Hidden, bool = TL::fast::isList<Hidden>>
struct AsTypeList {
  using type = Hidden;
};

template<class Hidden>
struct AsTypeList<Hidden, true> {
  using type = TL::fast::ConvertToList<Hidden>;
};

// The check is a separate class: a failed static_assert spoils the class it is
// in, and errors would follow from every use of its type.
template<class P, class Hidden>
struct HidesCheck : Values::Bool_t<false> {
  static_assert(Logic::False<P>, "Hides of a protocol MUST be a type list!");
};

template<class P, class... Qs>
struct HidesCheck<P, TL::List<Qs...>>
    : Values::Bool_t<((TL::fast::Contains<Linear<P>, Qs> &&
                       !std::is_same_v<Qs, P>) &&
                      ...)> {
  static_assert(((TL::fast::Contains<Linear<P>, Qs> &&
                  !std::is_same_v<Qs, P>) &&
                 ...),
                "Hides of a protocol MUST list only its bases!");
};

template<class P, bool = HasHides<P>>
struct HiddenByImpl {
  using type = TL::List<>;
};

template<class P>
struct HiddenByImpl<P, true> {
private:
  using Hidden = typename AsTypeList<typename P::Hides>::type;

public:
  using type =
      Logic::IfElse<HidesCheck<P, Hidden>::value, Hidden, TL::List<>>;
};

template<class P>
using HiddenBy = typename HiddenByImpl<P>::type;

template<class HiddenLists, bool hidesNone>
struct HiddenInImpl {
  using type = TL::fast::NoDuplicates<TL::fast::Join<HiddenLists>>;
};

template<class HiddenLists>
struct HiddenInImpl<HiddenLists, true> {
  using type = TL::List<>;
};

template<class Protocols>
struct HiddenInOf;

template<class... Qs>
struct HiddenInOf<TL::List<Qs...>> {
  using type = typename HiddenInImpl<
      TL::List<HiddenBy<Qs>...>,
      (EXT_IS_SAME(HiddenBy<Qs>, TL::List<>) && ...)>::type;
};

// The protocols hidden by any protocol of Linear<P>.
template<class P>
using HiddenIn = typename HiddenInOf<Linear<P>>::type;

template<class Protocols, class Hidden>
struct VisibleImpl {
  using type = TL::fast::Diff<Protocols, Hidden>;
};

template<class Protocols>
struct VisibleImpl<Protocols, TL::List<>> {
  using type = Protocols;
};

// Both lists have no duplicates, and the hidden ones are in Linear<P>.
template<class P>
using VisibleProtocols = typename VisibleImpl<Linear<P>, HiddenIn<P>>::type;

template<class Protocols, class T>
struct AllVTablesMatchImpl;

template<class... Qs, class T>
struct AllVTablesMatchImpl<TL::List<Qs...>, T>
    : Values::Bool_t<(
          std::is_same_v<VTable<MembersOf<Qs, T>>, InterfaceVTable<Qs>> &&
          ...)> {};
} // namespace detail

template<class To, class From>
concept ProtocolConvertibleFrom =
    Protocol<To> && Protocol<From> && !std::is_same_v<To, From> &&
    TL::fast::Contains<detail::Linear<From>, detail::RawProtocol<To>> &&
    (std::is_const_v<To> || !std::is_const_v<From>);

template<class Data, class T>
struct hasMatchingVTable_t
    : detail::AllVTablesMatchImpl<detail::Linear<Data>, T> {};

template<class Data, class T>
constexpr bool hasMatchingVTable = hasMatchingVTable_t<Data, T>::value;

template<class WData, class WT>
struct hasMatchingVTable_w
    : hasMatchingVTable_t<typename WData::type, typename WT::type> {};

template<class WData, class WT>
constexpr bool hasMatchingVTable_u = hasMatchingVTable_w<WData, WT>::value;
//--------------------------------------------------------------------------------
// MembersReport
//--------------------------------------------------------------------------------

namespace detail {
// index, Expected and Actual are reported in the instantiation of this check.
template<int index, class Expected, class Actual>
struct MemberSignatureCheck : Logic::areSame2_t<Expected, Actual> {
  static_assert(Logic::areSame2<Expected, Actual>,
                "The member of Members<T> at this index MUST have the same "
                "signature as the corresponding member of the Interface!");
};

template<class Enumerated>
struct EnumeratedSignatureCheck
    : MemberSignatureCheck<TL::fast::First<Enumerated>::value,
                           TL::fast::First<TL::fast::Second<Enumerated>>,
                           TL::fast::Second<TL::fast::Second<Enumerated>>> {};

// Whether Members<T> match is hasMatchingVTable; this only explains why not.
template<class Data, class T>
struct MembersReport {
private:
  using Expected = SignatureList<InterfaceMembers<Data>>;
  using Actual = SignatureList<MembersOf<Data, T>>;

  static constexpr bool sameSize =
      TL::fast::Size<Expected> == TL::fast::Size<Actual>;

public:
  // Instantiates the per-member checks; their static_asserts name the index.
  static constexpr void report() noexcept {
    static_assert(sameSize, "Members<T> MUST have the same number of members "
                            "as the Interface!");
    if constexpr (sameSize) {
      (void)
          TL::fast::ifAll<EnumeratedSignatureCheck,
                          TL::fast::Enum<TL::fast::ZipSame<Expected, Actual>>>;
    }
  }
};

template<class Protocols, class T>
struct AllMembersReport;

template<class... Qs, class T>
struct AllMembersReport<TL::List<Qs...>, T> {
  static constexpr void report() noexcept {
    (MembersReport<Qs, T>::report(), ...);
  }
};

template<class Protocols>
struct AllThisConstImpl;

template<class... Qs>
struct AllThisConstImpl<TL::List<Qs...>>
    : Values::Bool_t<(isThisConstForAll<InterfaceMembers<Qs>> && ...)> {};
} // namespace detail
//--------------------------------------------------------------------------------
// Layout
//--------------------------------------------------------------------------------

namespace detail {
template<class Own, class... Subtables>
struct NestedTableImpl;

template<class... Slots, class... Subtables>
struct NestedTableImpl<Values::Tuple<Slots...>, Subtables...> {
  using type = Values::Tuple<Subtables..., Slots...>;
};

template<class Q>
struct Reaches {
  template<class P>
  struct From : Values::Bool_t<TL::fast::Contains<Linear<P>, Q>> {};
};

template<class P, class Bases = DirectBases<P>>
struct Layout;

// The table of P is [tables of the direct bases of P..., own slots of P...].
template<class P, class... Bs>
struct Layout<P, TL::List<Bs...>> {
  using Table = typename NestedTableImpl<InterfaceVTable<P>,
                                         typename Layout<Bs>::Table...>::type;

  template<class Q>
  static constexpr bool hasProtocol = Reaches<Q>::template From<P>::value;

private:
  static constexpr int ownOffset = sizeof...(Bs);

  // A protocol reachable through several bases is taken from the first one.
  template<class Q>
  static constexpr int baseIndex =
      TL::fast::IndexOfFirstIf<Reaches<Q>::template From, TL::List<Bs...>>;

  template<class Q>
  using BaseTo = TL::fast::At<TL::List<Bs...>, baseIndex<Q>>;

  // The own slots are the values of vTable<MembersOf<P, T>, T>.
  template<class T, template<auto...> class TList, auto... fs>
  static constexpr Table make(const TList<fs...>*) noexcept {
    return Table(*Layout<Bs>::template table<T>...,
                 MethodWrapperImpl<fs, T>::value...);
  }

public:
  template<class T>
  static constexpr Table value = make<T>(
      static_cast<const std::remove_cv_t<MembersOf<P, T>>*>(nullptr));

  template<class T>
  static constexpr const Table* table = &value<T>;

  template<class Q, int N>
  static constexpr decltype(auto) slot(const Table& t) noexcept {
    static_assert(hasProtocol<Q>,
                  "The protocol MUST be P or one of the bases of P!");
    if constexpr (std::is_same_v<Q, P>) {
      return Values::Get<ownOffset + N>(t);
    } else if constexpr (hasProtocol<Q>) {
      return Layout<BaseTo<Q>>::template slot<Q, N>(
          Values::Get<baseIndex<Q>>(t));
    }
  }

  template<class Q>
  static constexpr const typename Layout<Q>::Table*
  base(const Table* t) noexcept {
    static_assert(hasProtocol<Q>,
                  "The protocol MUST be P or one of the bases of P!");
    if constexpr (std::is_same_v<Q, P>) {
      return t;
    } else if constexpr (hasProtocol<Q>) {
      return t ? Layout<BaseTo<Q>>::template base<Q>(
                     &Values::Get<baseIndex<Q>>(*t))
               : nullptr;
    } else {
      return nullptr;
    }
  }
};

// The table of P for T, or nullptr after reporting why Members<T> mismatch.
template<class P, class T>
constexpr const typename Layout<RawProtocol<P>>::Table*
checkedTable() noexcept {
  if constexpr (hasMatchingVTable<P, T>) {
    return Layout<RawProtocol<P>>::template table<T>;
  } else {
    AllMembersReport<Linear<P>, T>::report();
    return nullptr;
  }
}
} // namespace detail
//--------------------------------------------------------------------------------
// call
//--------------------------------------------------------------------------------

namespace detail {
template<class Holder, class P>
struct Layer {};

template<class Holder, class P>
Layer<Holder, P> layerOf(const Layer<Holder, P>*);

template<class T>
using LayerOf = decltype(layerOf(static_cast<const T*>(nullptr)));

template<class L>
struct LayerTraits;

template<class H, class P>
struct LayerTraits<Layer<H, P>> {
  using Holder = H;
  using Protocol = P;
};

// Returned where no slot is called: while capturing Interface signatures and
// after a failed static_assert, so that no other error follows. Never invoked,
// but defined: a type with internal linkage needs the definition in this TU. A
// class returned by value is made by its copy, move, or no constructor at all,
// so exactly one conversion MUST be viable for it.
struct Convertible {
  template<class U>
    requires(!std::is_class_v<U> || std::is_const_v<U> ||
             std::is_copy_constructible_v<U>)
  operator U&() const noexcept {
    std::unreachable();
  }

  template<class U>
    requires(!std::is_class_v<U> || std::is_move_constructible_v<U>)
  operator U&&() const noexcept {
    std::unreachable();
  }

  template<class U>
    requires(std::is_class_v<U> && !std::is_move_constructible_v<U>)
  operator U() const noexcept {
    std::unreachable();
  }
};

template<class T>
class ProxyPtr {
  using Traits = LayerTraits<LayerOf<T>>;
  using Holder = typename Traits::Holder;
  using P = typename Traits::Protocol;

public:
  ProxyPtr(T* ptr) noexcept : holder_(static_cast<const Holder*>(ptr)) {
  }

  template<int ind, class... Args>
  decltype(auto) call(Args&&... args) const
      noexcept(isNothrow<P, ind, Args...>()) {
    return call<P, ind>(std::forward<Args>(args)...);
  }

  template<class Q, int ind, class... Args>
  decltype(auto) call(Args&&... args) const
      noexcept(isNothrow<Q, ind, Args...>()) {
    static_assert(TL::fast::Contains<Linear<P>, Q>,
                  "The protocol of call<Q, N> MUST be the calling protocol or "
                  "one of its bases!");
    if constexpr (TL::fast::Contains<Linear<P>, Q>) {
      using Slot = decltype(slot<Q, ind>());
      constexpr bool needsMutableObject =
          !std::is_invocable_v<Slot, decltype(holder_->ptr_), Args...> &&
          std::is_invocable_v<Slot, void*, Args...>;
      if constexpr (needsMutableObject) {
        static_assert(!needsMutableObject,
                      "A non-const member of the protocol MUST NOT be called "
                      "through a const object!");
        return Convertible{};
      } else {
        return slot<Q, ind>()(holder_->ptr_, std::forward<Args>(args)...);
      }
    } else {
      return Convertible{};
    }
  }

private:
  template<class Q, int ind, class... Args>
  static constexpr bool isNothrow() noexcept {
    if constexpr (TL::fast::Contains<Linear<P>, Q>) {
      return std::is_nothrow_invocable_v<
          decltype(std::declval<const ProxyPtr&>().template slot<Q, ind>()),
          decltype(holder_->ptr_), Args...>;
    } else {
      return false;
    }
  }

  template<class Q, int ind>
  decltype(auto) slot() const noexcept {
    using Root = typename Holder::Root;
    return Layout<Root>::template slot<Q, ind>(*holder_->vtable_);
  }

  const Holder* holder_;
};

template<class T>
concept CapturesSignatures = EXT_IS_BASE_OF(SignatureCapture, T);
} // namespace detail

template<int ind, class T, class... Args>
  requires detail::CapturesSignatures<T>
detail::Convertible call(T*, Args&&...) noexcept {
  return {};
}

template<class Q, int ind, class T, class... Args>
  requires detail::CapturesSignatures<T>
detail::Convertible call(T*, Args&&...) noexcept {
  return {};
}

template<int ind, class T, class... Args>
decltype(auto) call(T* This, Args&&... args) noexcept(
    noexcept(detail::ProxyPtr<T>(This).template call<ind>(
        std::forward<Args>(args)...))) {
  return detail::ProxyPtr<T>(This).template call<ind>(
      std::forward<Args>(args)...);
}

// Calls the slot N of the protocol Q: the calling protocol or one of its bases,
// e.g. a base whose Interface is hidden.
template<class Q, int ind, class T, class... Args>
decltype(auto) call(T* This, Args&&... args) noexcept(
    noexcept(detail::ProxyPtr<T>(This).template call<Q, ind>(
        std::forward<Args>(args)...))) {
  return detail::ProxyPtr<T>(This).template call<Q, ind>(
      std::forward<Args>(args)...);
}
} // namespace impl

template<class Data>
  requires impl::Protocol<Data>
class AnyPtr;

template<class Data>
  requires impl::Protocol<Data>
class AnyRef;

namespace impl {
//--------------------------------------------------------------------------------
// PtrBase
//--------------------------------------------------------------------------------

template<class Data, class Protocols = detail::VisibleProtocols<Data>>
  requires Protocol<Data>
class View;

template<class Data>
  requires Protocol<Data>
class PtrBase {
protected:
  static constexpr bool isConstProtocol = std::is_const_v<Data>;

  using Protocols = detail::Linear<Data>;
  using TableLayout = detail::Layout<detail::RawProtocol<Data>>;
  using TableType = typename TableLayout::Table;

  using VPtr = Logic::IfElse<isConstProtocol ||
                                 detail::AllThisConstImpl<Protocols>::value,
                             const void*, void*>;

  template<class D>
    requires Protocol<D>
  friend class PtrBase;
  template<class D>
    requires Protocol<D>
  friend class ::ext::poly::AnyPtr;
  template<class T>
  friend class detail::ProxyPtr;
  friend View<Data>;
  PtrBase(const TableType* vtable, VPtr ptr) noexcept
      : vtable_(vtable), ptr_(ptr) {
  }

  template<class Other>
  static constexpr const TableType*
  baseTable(const PtrBase<Other>& other) noexcept {
    using OtherLayout = typename PtrBase<Other>::TableLayout;
    return OtherLayout::template base<detail::RawProtocol<Data>>(other.vtable_);
  }

public:
  PtrBase() noexcept = default;
  PtrBase(std::nullptr_t) noexcept {
  }

  template<class T>
    requires(!std::is_same_v<std::remove_cv_t<T>, void>) &&
                std::is_convertible_v<T*, VPtr>
  PtrBase(T* ptr) noexcept
      : vtable_(ptr ? detail::checkedTable<Data, std::remove_const_t<T>>()
                    : nullptr),
        ptr_(ptr) {
  }

  template<class Other>
    requires ProtocolConvertibleFrom<Data, Other>
  PtrBase(const PtrBase<Other>& other) noexcept
      : vtable_(baseTable(other)), ptr_(other.ptr_) {
  }

  PtrBase(const PtrBase&) noexcept = default;
  PtrBase& operator=(const PtrBase&) noexcept = default;
  PtrBase(PtrBase&&) noexcept = default;
  PtrBase& operator=(PtrBase&&) noexcept = default;

  template<class Other>
    requires ProtocolConvertibleFrom<Data, Other>
  PtrBase& operator=(const PtrBase<Other>& other) noexcept {
    vtable_ = baseTable(other);
    ptr_ = other.ptr_;
    return *this;
  }

  ~PtrBase() noexcept = default;

protected:
  const TableType* vtable_ = nullptr;
  VPtr ptr_ = nullptr;
};
//--------------------------------------------------------------------------------
// View
//--------------------------------------------------------------------------------

// Every visible protocol of Data is a separate base, so a name declared in two
// protocols is ambiguous instead of being silently hidden.
template<class Data, class... Qs>
  requires Protocol<Data>
class View<Data, TL::List<Qs...>>
    : PtrBase<Data>,
      public detail::InterfaceOf<Qs, detail::Layer<View<Data>, Qs>>... {
private:
  using Base = PtrBase<Data>;
  using VPtr = typename Base::VPtr;
  using TableType = typename Base::TableType;
  using Root = detail::RawProtocol<Data>;

  template<class T>
  friend class detail::ProxyPtr;

public:
  View(const TableType* vtable, VPtr ptr) noexcept : Base(vtable, ptr) {
  }

  View* operator->() noexcept
    requires(!std::is_const_v<Data>)
  {
    return this;
  }

  const View* operator->() const noexcept {
    return this;
  }
};
} // namespace impl
//--------------------------------------------------------------------------------
// AnyPtr
//--------------------------------------------------------------------------------

using impl::call;
using impl::Extends;
using impl::hasMatchingVTable;
using impl::hasMatchingVTable_t;
using impl::hasMatchingVTable_u;
using impl::hasMatchingVTable_w;
using impl::Protocol;
using impl::ProtocolConstFrom;
using impl::ProtocolConvertibleFrom;

namespace impl::detail {
struct AnyPtrAccess;

// Handles of erased objects are converted by their own rules and are never
// erased as objects themselves.
template<class T>
constexpr bool isPolyHandle = false;

template<class D>
constexpr bool isPolyHandle<AnyPtr<D>> = true;

template<class D>
constexpr bool isPolyHandle<AnyRef<D>> = true;
} // namespace impl::detail

template<class Data>
  requires Protocol<Data>
class AnyPtr : impl::PtrBase<Data> {
private:
  using Base = impl::PtrBase<Data>;
  using ViewType = impl::View<Data>;

  template<class D>
    requires Protocol<D>
  friend class AnyPtr;
  template<class D>
    requires Protocol<D>
  friend class AnyRef;
  friend impl::detail::AnyPtrAccess;

  AnyPtr(const typename Base::TableType* vtable,
         typename Base::VPtr ptr) noexcept
      : Base(vtable, ptr) {
  }

public:
  AnyPtr() noexcept = default;
  AnyPtr(std::nullptr_t) noexcept {
  }

  template<class T>
    requires(!std::is_same_v<std::remove_cv_t<T>, void>) &&
            std::is_convertible_v<T*, typename Base::VPtr>
  AnyPtr(T* ptr) noexcept : Base{ptr} {
  }

  template<class Other>
    requires ProtocolConvertibleFrom<Data, Other>
  AnyPtr(const AnyPtr<Other>& src) noexcept
      : Base(static_cast<const impl::PtrBase<Other>&>(src)) {
  }

  template<class Other>
    requires std::is_same_v<Data, Other> || ProtocolConvertibleFrom<Data, Other>
  AnyPtr(const AnyRef<Other>& ref) noexcept
      : Base(static_cast<const impl::PtrBase<Other>&>(ref)) {
  }

  explicit operator bool() const noexcept {
    return Base::ptr_ && Base::vtable_;
  }

  void reset() noexcept {
    Base::vtable_ = nullptr;
    Base::ptr_ = nullptr;
  }

  AnyPtr& operator=(std::nullptr_t) noexcept {
    reset();
    return *this;
  }

  template<class Other>
    requires ProtocolConvertibleFrom<Data, Other>
  AnyPtr& operator=(const AnyPtr<Other>& src) noexcept {
    Base::operator=(static_cast<const impl::PtrBase<Other>&>(src));
    return *this;
  }

  bool operator==(std::nullptr_t) const noexcept {
    return !static_cast<bool>(*this);
  }

  ViewType operator->() noexcept {
    assert(Base::vtable_ != nullptr && "call through an empty AnyPtr");
    return ViewType(Base::vtable_, Base::ptr_);
  }

  ViewType operator->() const noexcept {
    assert(Base::vtable_ != nullptr && "call through an empty AnyPtr");
    return ViewType(Base::vtable_, Base::ptr_);
  }

  AnyRef<Data> operator*() const noexcept {
    assert(Base::vtable_ != nullptr && "dereference of an empty AnyPtr");
    return AnyRef<Data>(Base::vtable_, Base::ptr_);
  }
};
//--------------------------------------------------------------------------------
// AnyRef
//--------------------------------------------------------------------------------

// An AnyPtr that is never null. Assignment rebinds it to another object.
template<class Data>
  requires Protocol<Data>
class AnyRef : impl::PtrBase<Data> {
private:
  using Base = impl::PtrBase<Data>;
  using ViewType = impl::View<Data>;
  // The non-const members of a const protocol are callable only on a
  // non-const View.
  using CallTarget = Logic::IfElse<std::is_const_v<Data>, const ViewType,
                                   ViewType>;

  template<class D>
    requires Protocol<D>
  friend class AnyPtr;
  template<class D>
    requires Protocol<D>
  friend class AnyRef;
  friend impl::detail::AnyPtrAccess;

  AnyRef(const typename Base::TableType* vtable,
         typename Base::VPtr ptr) noexcept
      : Base(vtable, ptr) {
  }

public:
  template<class T>
    requires(!impl::detail::isPolyHandle<std::remove_cv_t<T>>) &&
            std::is_convertible_v<T*, typename Base::VPtr>
  AnyRef(T& object) noexcept
      : Base(impl::detail::checkedTable<Data, std::remove_const_t<T>>(),
             EXT_ADDRESSOF(object)) {
  }

  // A reference to a temporary would dangle at the end of the expression.
  template<class T>
    requires(!std::is_lvalue_reference_v<T>) &&
            (!impl::detail::isPolyHandle<std::remove_cvref_t<T>>)
  AnyRef(T&&) = delete;

  // A function is not an object: AnyRef has nowhere to keep its address.
  template<class F>
    requires std::is_function_v<F>
  AnyRef(F&) noexcept {
    static_assert(Logic::False<F>, "A function MUST be bound to AnyRef "
                                   "through fn<f> or fnAs<Sig, f> of "
                                   "Callable.h!");
  }

  template<class Other>
    requires ProtocolConvertibleFrom<Data, Other>
  AnyRef(const AnyRef<Other>& src) noexcept
      : Base(static_cast<const impl::PtrBase<Other>&>(src)) {
  }

  template<class Other>
    requires ProtocolConvertibleFrom<Data, Other>
  AnyRef& operator=(const AnyRef<Other>& src) noexcept {
    Base::operator=(static_cast<const impl::PtrBase<Other>&>(src));
    return *this;
  }

  ViewType operator->() const noexcept {
    return ViewType(Base::vtable_, Base::ptr_);
  }

  // Exists only if the protocol declares a matching operator().
  template<class... Args>
    requires std::is_invocable_v<CallTarget&, Args...>
  decltype(auto) operator()(Args&&... args) const
      noexcept(std::is_nothrow_invocable_v<CallTarget&, Args...>) {
    CallTarget view(Base::vtable_, Base::ptr_);
    return view(std::forward<Args>(args)...);
  }
};

namespace impl::detail {
// For owners that already hold the table of Data for their object.
// Handle is AnyPtr<Data> or AnyRef<Data>; the ptr of AnyRef MUST NOT be null.
struct AnyPtrAccess {
  template<class Handle, class Table, class Ptr>
  static Handle make(const Table* vtable, Ptr ptr) noexcept {
    return Handle(vtable, ptr);
  }
};
} // namespace impl::detail
} // namespace poly
} // namespace ext
