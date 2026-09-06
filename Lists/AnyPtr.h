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

template<class First, class R, bool Noexcept, class... Rest>
struct FreeInfo {
  static_assert(
      Logic::False<First>,
      "The first argument of a free function of MethodWrapper MUST be a "
      "pointer or a reference!");
};

template<class A, class R, bool Noexcept, class... Rest>
struct FreeInfo<A*, R, Noexcept, Rest...> {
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

template<class A, class R, bool Noexcept, class... Rest>
struct FreeInfo<A&, R, Noexcept, Rest...> {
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

template<class A, class R, bool Noexcept, class... Rest>
struct FreeInfo<A&&, R, Noexcept, Rest...> {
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

template<class T, class R, class... Args>
struct ThisInfo<R (T::*)(Args...)> : MemberInfo<R, T, false, false, Args...> {};

template<class T, class R, class... Args>
struct ThisInfo<R (T::*)(Args...) const>
    : MemberInfo<R, T, true, false, Args...> {};

template<class T, class R, class... Args>
struct ThisInfo<R (T::*)(Args...) noexcept>
    : MemberInfo<R, T, false, true, Args...> {};

template<class T, class R, class... Args>
struct ThisInfo<R (T::*)(Args...) const noexcept>
    : MemberInfo<R, T, true, true, Args...> {};

template<class R, class Arg1, class... Args>
struct ThisInfo<R (*)(Arg1, Args...)> : FreeInfo<Arg1, R, false, Args...> {};

template<class R, class Arg1, class... Args>
struct ThisInfo<R (*)(Arg1, Args...) noexcept>
    : FreeInfo<Arg1, R, true, Args...> {};
} // namespace detail

template<class F>
constexpr auto cast_this(auto* This) noexcept {
  using I = detail::ThisInfo<F>;
  auto* obj = static_cast<typename I::ThisPtr>(This);
  if constexpr (I::pass == detail::ThisPass::Pointer) {
    return obj;
  } else if constexpr (I::pass == detail::ThisPass::LvalueRef) {
    return *obj;
  } else {
    return std::move(*obj);
  }
}

template<auto f>
constexpr auto cast_this(auto* This) noexcept {
  return cast_this<Values::TypeOf<f>>(This);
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

template<auto f, class Info, class ArgList = typename Info::ArgList>
struct Wrap;

template<auto f, class Info, class... Args>
struct Wrap<f, Info, TL::List<Args...>> {
  using R = typename Info::Return;
  using ErasedThis = typename Info::ErasedThis;
  static constexpr auto value =
      [](ErasedThis This, Args... args) noexcept(Info::is_noexcept) -> R {
    if constexpr (Info::is_member) {
      return (cast_this<f>(This)->*f)(std::forward<Args>(args)...);
    } else {
      return f(cast_this<f>(This), std::forward<Args>(args)...);
    }
  };
};

template<auto f>
struct MethodWrapperImpl {
  using Info = ThisInfo<Values::TypeOf<f>>;
  using signature = typename ErasedSig<Info>::type;
  using value_type = signature*;
  static constexpr value_type value = Wrap<f, Info>::value;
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
struct VTableImpl {
  static_assert(AL::isList<TList>,
                "The argument of VTable MUST be a list of pointers to member "
                "functions of a class!");
};

template<class TableType, class TList>
struct With;

template<class TList>
struct VTableImpl<TList, true> {
private:
  using List = std::remove_cv_t<TList>;
  using FuncList = AL::fast::MapT<MethodWrapper_t, List>;
  using SigList = TL::fast::MapFromAL<MethodWrapperPtrType, List>;
  using TableType = TL::fast::Convert<SigList, Values::Tuple>;

public:
  using value_type = TableType;
  static constexpr value_type value = With<TableType, FuncList>::init();
};

template<class TableType, template<auto...> class TList, auto... fs>
struct With<TableType, TList<fs...>> {
  static constexpr auto init() {
    return TableType{fs...};
  }
};
} // namespace detail

template<class TList>
using VTable = typename detail::VTableImpl<TList>::value_type;

template<class TList>
struct VTable_t : Values::Type_t<VTable<TList>> {};

template<class WList>
struct VTable_w : VTable_t<typename WList::type> {};

template<class WList>
using VTable_u = typename VTable_w<WList>::type;

template<class TList>
constexpr auto vTable = detail::VTableImpl<TList>::value;

template<class TList>
struct vTable_t
    : Values::Value_t<Values::TypeOf<vTable<TList>>, vTable<TList>> {};

template<class WList>
struct vTable_w : vTable_t<typename WList::type> {};

template<class WList>
constexpr auto vTable_u = vTable_w<WList>::value;
//--------------------------------------------------------------------------------
// hasMatchingVTable
//--------------------------------------------------------------------------------

namespace detail {
// Signature-capture base only. Do not use as a real object type.
struct SignatureCapture {};

template<class Data>
using InterfaceVTable = VTable<typename Data::template Members<
    typename Data::template Interface<SignatureCapture>>>;
} // namespace detail

template<class Data, class T>
struct hasMatchingVTable_t
    : Values::Bool_t<std::is_same_v<VTable<typename Data::template Members<T>>,
                                    detail::InterfaceVTable<Data>>> {};

template<class Data, class T>
constexpr bool hasMatchingVTable = hasMatchingVTable_t<Data, T>::value;

template<class WData, class WT>
struct hasMatchingVTable_w
    : hasMatchingVTable_t<typename WData::type, typename WT::type> {};

template<class WData, class WT>
constexpr bool hasMatchingVTable_u = hasMatchingVTable_w<WData, WT>::value;
//--------------------------------------------------------------------------------
// ProxyPtr
//--------------------------------------------------------------------------------

namespace detail {

template<class T, bool isCapture = std::is_base_of_v<SignatureCapture, T>>
class ProxyPtr {
public:
  ProxyPtr(T* ptr) noexcept : ptr_(ptr) {
  }

  template<int ind, class... Args>
  auto call(Args&&... args) const noexcept(
      std::is_nothrow_invocable_v<decltype(Values::Get<ind>(*ptr_->vtable_)),
                                  decltype(ptr_->ptr_), Args...>) {
    return Values::Get<ind>(*ptr_->vtable_)(ptr_->ptr_,
                                            std::forward<Args>(args)...);
  }

private:
  T* ptr_;
};

template<class T>
class ProxyPtr<T, true> {
public:
  // Used only while capturing Interface signatures. Never invoked.
  struct Convertible {
    template<class U>
    operator U&() const noexcept;
    template<class U>
    operator U&&() const noexcept;
  };

  ProxyPtr(T* ptr) noexcept : ptr_(ptr) {
  }

  template<int ind, class... Args>
  auto call(Args&&...) const noexcept {
    return Convertible{};
  }

private:
  T* ptr_;
};
} // namespace detail

template<int ind, class T, class... Args>
auto call(T* This, Args&&... args) noexcept(
    noexcept(detail::ProxyPtr<T>(This).template call<ind>(
        std::forward<Args>(args)...))) {
  return detail::ProxyPtr<T>(This).template call<ind>(
      std::forward<Args>(args)...);
}
//--------------------------------------------------------------------------------
// PtrBase
//--------------------------------------------------------------------------------

template<class Data>
class UserInterface;

template<class Data>
class PtrBase {
protected:
  template<class T>
  using Members = typename Data::template Members<T>;
  template<class B>
  using Interface = typename Data::template Interface<B>;

  using EPtr = Interface<detail::SignatureCapture>;

  using EMembers = Members<EPtr>;
  using SigList = TL::fast::MapFromAL<MethodWrapperPtrType, EMembers>;
  using TableType = TL::fast::Convert<SigList, Values::Tuple>;

  using VPtr = Logic::IfElse<isThisConstForAll<EMembers>, const void*, void*>;

  template<class T, bool>
  friend class detail::ProxyPtr;
  friend UserInterface<Data>;
  PtrBase(VPtr ptr, const TableType* vtable) noexcept
      : ptr_(ptr), vtable_(vtable) {
  }

public:
  PtrBase() noexcept = default;
  PtrBase(std::nullptr_t) noexcept {
  }

  template<class T>
    requires(!std::is_same_v<std::remove_cv_t<T>, void>)
  PtrBase(T* ptr) noexcept
      : ptr_(ptr), vtable_(ptr ? &vTable<Members<T>> : nullptr) {
    static_assert(hasMatchingVTable<Data, T>,
                  "Members<T> MUST produce the same vtable as the Interface!");
    assert(ptr != nullptr);
  }

  PtrBase(const PtrBase&) noexcept = default;
  PtrBase& operator=(const PtrBase&) noexcept = default;
  PtrBase(PtrBase&& other) noexcept
      : ptr_(std::exchange(other.ptr_, nullptr)),
        vtable_(std::exchange(other.vtable_, nullptr)) {
  }
  PtrBase& operator=(PtrBase&& other) noexcept {
    ptr_ = std::exchange(other.ptr_, nullptr);
    vtable_ = std::exchange(other.vtable_, nullptr);
    return *this;
  }
  ~PtrBase() noexcept = default;

protected:
  VPtr ptr_ = nullptr;
  const TableType* vtable_ = nullptr;
};
//--------------------------------------------------------------------------------
// UserInterface
//--------------------------------------------------------------------------------

template<class Data>
class UserInterface : Data::template Interface<PtrBase<Data>> {
private:
  using Base = Data::template Interface<PtrBase<Data>>;
  using Base0 = PtrBase<Data>;
  using VPtr = typename Base::VPtr;
  using TableType = typename Base::TableType;

public:
  UserInterface(VPtr ptr, const TableType* vtable) noexcept
      : Base{Base0(ptr, vtable)} {
  }
  Base* operator->() noexcept {
    return this;
  }
};
} // namespace impl
//--------------------------------------------------------------------------------
// AnyPtr
//--------------------------------------------------------------------------------

using impl::call;
using impl::hasMatchingVTable;
using impl::hasMatchingVTable_t;
using impl::hasMatchingVTable_u;
using impl::hasMatchingVTable_w;

template<class Data>
class AnyPtr : Data::template Interface<impl::PtrBase<Data>> {
private:
  using Base = Data::template Interface<impl::PtrBase<Data>>;
  using UInterface = impl::UserInterface<Data>;

public:
  AnyPtr() noexcept = default;
  AnyPtr(std::nullptr_t) noexcept {
  }

  template<class T>
    requires(!std::is_same_v<std::remove_cv_t<T>, void>)
  AnyPtr(T* ptr) noexcept : Base{ptr} {
  }

  explicit operator bool() const noexcept {
    return Base::ptr_ && Base::vtable_;
  }

  void reset() noexcept {
    Base::ptr_ = nullptr;
    Base::vtable_ = nullptr;
  }

  AnyPtr& operator=(std::nullptr_t) noexcept {
    reset();
    return *this;
  }

  bool operator==(std::nullptr_t) const noexcept {
    return !static_cast<bool>(*this);
  }

  bool operator!=(std::nullptr_t) const noexcept {
    return !(*this == nullptr);
  }

  UInterface operator->() noexcept {
    return UInterface(Base::ptr_, Base::vtable_);
  }

  UInterface operator->() const noexcept {
    return UInterface(Base::ptr_, Base::vtable_);
  }
};
} // namespace poly
} // namespace ext
