#pragma once

#include "Lists.h"

#include <tuple>
#include <utility>

namespace ext {
namespace poly {
namespace impl {
//--------------------------------------------------------------------------------
// cast_this
//--------------------------------------------------------------------------------

namespace detail {
template<class F>
struct CasterImpl {
  static_assert(
      Logic::False<F>,
      "The argument of CasterImpl MUST be either a type of a pointer "
      "to a member function or a type of a pointer to a function where the "
      "first argument is either a pointer or a reference!");
};

template<class T, class R, class... Args>
struct CasterImpl<R (T::*)(Args...) const> {
  static constexpr const T* cast(const void* This) noexcept {
    return static_cast<const T*>(This);
  }
};

template<class T, class R, class... Args>
struct CasterImpl<R (T::*)(Args...) const noexcept> {
  static constexpr const T* cast(const void* This) noexcept {
    return static_cast<const T*>(This);
  }
};

template<class T, class R, class... Args>
struct CasterImpl<R (T::*)(Args...)> {
  static constexpr T* cast(void* This) noexcept {
    return static_cast<T*>(This);
  }
};

template<class T, class R, class... Args>
struct CasterImpl<R (T::*)(Args...) noexcept> {
  static constexpr T* cast(void* This) noexcept {
    return static_cast<T*>(This);
  }
};

template<class R, class Arg1, class... Args>
struct CasterImpl<R (*)(const Arg1*, Args...)> {
  static constexpr const Arg1* cast(const void* This) noexcept {
    return static_cast<const Arg1*>(This);
  }
};

template<class R, class Arg1, class... Args>
struct CasterImpl<R (*)(const Arg1*, Args...) noexcept> {
  static constexpr const Arg1* cast(const void* This) noexcept {
    return static_cast<const Arg1*>(This);
  }
};

template<class R, class Arg1, class... Args>
struct CasterImpl<R (*)(Arg1*, Args...)> {
  static constexpr Arg1* cast(void* This) noexcept {
    return static_cast<Arg1*>(This);
  }
};

template<class R, class Arg1, class... Args>
struct CasterImpl<R (*)(Arg1*, Args...) noexcept> {
  static constexpr Arg1* cast(void* This) noexcept {
    return static_cast<Arg1*>(This);
  }
};

template<class R, class Arg1, class... Args>
struct CasterImpl<R (*)(const Arg1&, Args...)> {
  static constexpr const Arg1& cast(const void* This) noexcept {
    return static_cast<const Arg1&>(*static_cast<const Arg1*>(This));
  }
};

template<class R, class Arg1, class... Args>
struct CasterImpl<R (*)(const Arg1&, Args...) noexcept> {
  static constexpr const Arg1& cast(const void* This) noexcept {
    return static_cast<const Arg1&>(*static_cast<const Arg1*>(This));
  }
};

template<class R, class Arg1, class... Args>
struct CasterImpl<R (*)(Arg1&, Args...)> {
  static constexpr Arg1& cast(void* This) noexcept {
    return static_cast<Arg1&>(*static_cast<Arg1*>(This));
  }
};

template<class R, class Arg1, class... Args>
struct CasterImpl<R (*)(Arg1&, Args...) noexcept> {
  static constexpr Arg1& cast(void* This) noexcept {
    return static_cast<Arg1&>(*static_cast<Arg1*>(This));
  }
};

template<class R, class Arg1, class... Args>
struct CasterImpl<R (*)(Arg1&&, Args...)> {
  static constexpr Arg1&& cast(const void* This) noexcept {
    return static_cast<Arg1&&>(*static_cast<const Arg1*>(This));
  }
};

template<class R, class Arg1, class... Args>
struct CasterImpl<R (*)(Arg1&&, Args...) noexcept> {
  static constexpr Arg1&& cast(const void* This) noexcept {
    return static_cast<Arg1&&>(*static_cast<const Arg1*>(This));
  }
};
} // namespace detail

template<class F>
constexpr auto cast_this(auto* This) noexcept {
  return detail::CasterImpl<F>::cast(This);
}

template<auto f>
constexpr auto cast_this(auto* This) noexcept {
  return cast_this<Values::TypeOf<f>>(This);
}
//--------------------------------------------------------------------------------
// MethodWrapper, MethodWrapperSignature MethodWrapperPtrType
//--------------------------------------------------------------------------------

namespace detail {
template<auto f, class T = Values::TypeOf<f>>
struct MethodWrapperImpl {
  static_assert(Logic::False<T>, "The artument of MethodWrapper MUST be a "
                                 "pointer to a member function of a class!");
};

template<auto f, class T, class R, class... Args>
struct MethodWrapperImpl<f, R (T::*)(Args...) const> {
  using signature = R(const void*, Args...);
  using value_type = signature*;
  static constexpr value_type value = [](const void* This, Args... args) -> R {
    return ((cast_this<f>(This))->*(f))(std::forward<Args>(args)...);
  };
};

template<auto f, class T, class R, class... Args>
struct MethodWrapperImpl<f, R (T::*)(Args...) const noexcept> {
  using signature = R(const void*, Args...) noexcept;
  using value_type = signature*;
  static constexpr value_type value = [](const void* This,
                                         Args... args) noexcept -> R {
    return ((cast_this<f>(This))->*(f))(std::forward<Args>(args)...);
  };
};

template<auto f, class T, class R, class... Args>
struct MethodWrapperImpl<f, R (T::*)(Args...)> {
  using signature = R(void*, Args...);
  using value_type = signature*;
  static constexpr value_type value = [](void* This, Args... args) -> R {
    return ((cast_this<f>(This))->*(f))(std::forward<Args>(args)...);
  };
};

template<auto f, class T, class R, class... Args>
struct MethodWrapperImpl<f, R (T::*)(Args...) noexcept> {
  using signature = R(void*, Args...) noexcept;
  using value_type = signature*;
  static constexpr value_type value = [](void* This,
                                         Args... args) noexcept -> R {
    return ((cast_this<f>(This))->*(f))(std::forward<Args>(args)...);
  };
};

// The rest is added for future support
template<auto f, class R, class Arg1, class... Args>
struct MethodWrapperImpl<f, R (*)(const Arg1*, Args...)> {
  using signature = R(const void*, Args...);
  using value_type = signature*;
  static constexpr value_type value = [](const void* This, Args... args) -> R {
    return f(cast_this<f>(This), std::forward<Args>(args)...);
  };
};

template<auto f, class R, class Arg1, class... Args>
struct MethodWrapperImpl<f, R (*)(const Arg1*, Args...) noexcept> {
  using signature = R(const void*, Args...) noexcept;
  using value_type = signature*;
  static constexpr value_type value = [](const void* This,
                                         Args... args) noexcept -> R {
    return f(cast_this<f>(This), std::forward<Args>(args)...);
  };
};

template<auto f, class R, class Arg1, class... Args>
struct MethodWrapperImpl<f, R (*)(Arg1*, Args...)> {
  using signature = R(void*, Args...);
  using value_type = signature*;
  static constexpr value_type value = [](void* This, Args... args) -> R {
    return f(cast_this<f>(This), std::forward<Args>(args)...);
  };
};

template<auto f, class R, class Arg1, class... Args>
struct MethodWrapperImpl<f, R (*)(Arg1*, Args...) noexcept> {
  using signature = R(void*, Args...) noexcept;
  using value_type = signature*;
  static constexpr value_type value = [](void* This,
                                         Args... args) noexcept -> R {
    return f(cast_this<f>(This), std::forward<Args>(args)...);
  };
};

template<auto f, class R, class Arg1, class... Args>
struct MethodWrapperImpl<f, R (*)(const Arg1&, Args...)> {
  using signature = R(const void*, Args...);
  using value_type = signature*;
  static constexpr value_type value = [](const void* This, Args... args) -> R {
    return f(cast_this<f>(This), std::forward<Args>(args)...);
  };
};

template<auto f, class R, class Arg1, class... Args>
struct MethodWrapperImpl<f, R (*)(const Arg1&, Args...) noexcept> {
  using signature = R(const void*, Args...) noexcept;
  using value_type = signature*;
  static constexpr value_type value = [](const void* This,
                                         Args... args) noexcept -> R {
    return f(cast_this<f>(This), std::forward<Args>(args)...);
  };
};

template<auto f, class R, class Arg1, class... Args>
struct MethodWrapperImpl<f, R (*)(Arg1&, Args...)> {
  using signature = R(void*, Args...);
  using value_type = signature*;
  static constexpr value_type value = [](void* This, Args... args) -> R {
    return f(cast_this<f>(This), std::forward<Args>(args)...);
  };
};

template<auto f, class R, class Arg1, class... Args>
struct MethodWrapperImpl<f, R (*)(Arg1&, Args...) noexcept> {
  using signature = R(void*, Args...) noexcept;
  using value_type = signature*;
  static constexpr value_type value = [](void* This,
                                         Args... args) noexcept -> R {
    return f(cast_this<f>(This), std::forward<Args>(args)...);
  };
};

template<auto f, class R, class Arg1, class... Args>
struct MethodWrapperImpl<f, R (*)(Arg1&&, Args...)> {
  using signature = R(void*, Args...);
  using value_type = signature*;
  static constexpr value_type value = [](void* This, Args... args) -> R {
    return f(cast_this<f>(This), std::forward<Args>(args)...);
  };
};

template<auto f, class R, class Arg1, class... Args>
struct MethodWrapperImpl<f, R (*)(Arg1&&, Args...) noexcept> {
  using signature = R(void*, Args...) noexcept;
  using value_type = signature*;
  static constexpr value_type value = [](void* This,
                                         Args... args) noexcept -> R {
    return f(cast_this<f>(This), std::forward<Args>(args)...);
  };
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

namespace detail {

template<class signature>
struct isThisConstImpl {
  static_assert(
      Logic::False<signature>,
      "The argument of isThisConst MUST be a pointer to a function type "
      "or pointer to a member function type!");
};

template<class T, class R, class... Args>
struct isThisConstImpl<R (T::*)(Args...) const> : Values::Bool_t<true> {};

template<class T, class R, class... Args>
struct isThisConstImpl<R (T::*)(Args...) const noexcept>
    : Values::Bool_t<true> {};

template<class T, class R, class... Args>
struct isThisConstImpl<R (T::*)(Args...)> : Values::Bool_t<false> {};

template<class T, class R, class... Args>
struct isThisConstImpl<R (T::*)(Args...) noexcept> : Values::Bool_t<false> {};

template<class R, class Arg1, class... Args>
struct isThisConstImpl<R (*)(const Arg1*, Args...)> : Values::Bool_t<true> {};

template<class R, class Arg1, class... Args>
struct isThisConstImpl<R (*)(const Arg1*, Args...) noexcept>
    : Values::Bool_t<true> {};

template<class R, class Arg1, class... Args>
struct isThisConstImpl<R (*)(Arg1*, Args...)> : Values::Bool_t<false> {};

template<class R, class Arg1, class... Args>
struct isThisConstImpl<R (*)(Arg1*, Args...) noexcept> : Values::Bool_t<false> {
};

template<class R, class Arg1, class... Args>
struct isThisConstImpl<R (*)(const Arg1&, Args...)> : Values::Bool_t<true> {};

template<class R, class Arg1, class... Args>
struct isThisConstImpl<R (*)(const Arg1&, Args...) noexcept>
    : Values::Bool_t<true> {};

template<class R, class Arg1, class... Args>
struct isThisConstImpl<R (*)(Arg1&, Args...)> : Values::Bool_t<false> {};

template<class R, class Arg1, class... Args>
struct isThisConstImpl<R (*)(Arg1&, Args...) noexcept> : Values::Bool_t<false> {
};

template<class R, class Arg1, class... Args>
struct isThisConstImpl<R (*)(Arg1&&, Args...)> : Values::Bool_t<false> {};

template<class R, class Arg1, class... Args>
struct isThisConstImpl<R (*)(Arg1&&, Args...) noexcept>
    : Values::Bool_t<false> {};
} // namespace detail

template<class F>
struct isThisConst_t : detail::isThisConstImpl<F> {};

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
template<class TList, bool isList = AL::isList<TList>>
struct isThisConstForAllImpl {
  static_assert(AL::isList<TList>,
                "The argument of isThisConstForAll MUST be an element list!");
};

template<class TList>
struct isThisConstForAllImpl<TList, true>
    : AL::ifAllT_t<isThisConstF_t, TList> {};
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
  static_assert(AL::isList<TList>, "The argument of VTable MUST be a list of "
                                   "pointers to memeber functions of a class!");
};

template<class TableType, class TList>
struct With;

template<class TList>
struct VTableImpl<TList, true> {
private:
  using FuncList = AL::MapT<MethodWrapper_t, TList>;
  using SigList = TL::MapFromAL<MethodWrapperPtrType, TList>;
  using TableType = TL::Convert<SigList, std::tuple>;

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
// call
//--------------------------------------------------------------------------------

namespace detail {

struct Empty {};

template<class T, bool hasEmptyBase = std::is_base_of_v<Empty, T>>
class ProxyPtr {
public:
  ProxyPtr(T* ptr) noexcept : ptr_(ptr) {
  }

  template<int ind, class... Args>
  auto call(Args... args) const noexcept(
      std::is_nothrow_invocable_v<decltype(std::get<ind>(*ptr_->vtable_)),
                                  decltype(ptr_->ptr_), Args...>) {
    return std::get<ind>(*ptr_->vtable_)(ptr_->ptr_,
                                         std::forward<Args>(args)...);
  }

private:
  T* ptr_;
};

template<class T>
class ProxyPtr<T, true> {
public:
  struct Convertible {
    template<class U>
    operator U&() const noexcept;
    template<class U>
    operator U&&() const noexcept;
  };

  ProxyPtr(T* ptr) noexcept : ptr_(ptr) {
  }

  template<int ind, class... Args>
  auto call(Args...) const noexcept {
    return Convertible{};
  }

private:
  T* ptr_;
};
} // namespace detail

template<int ind, class T, class... Args>
auto call(T* This, Args... args) noexcept(
    noexcept(detail::ProxyPtr<T>(This).template call<ind>(
        std::forward<Args>(args)...))) {
  return detail::ProxyPtr<T>(This).template call<ind>(
      std::forward<Args>(args)...);
}
//--------------------------------------------------------------------------------
// PtrBase
//--------------------------------------------------------------------------------

namespace detail {

template<class T>
constexpr bool isVoid = std::is_same_v<std::remove_cv_t<T>, void>;

template<class T>
using DisableIfVoid = std::enable_if_t<!isVoid<T>>;

template<class T>
concept NonVoidClass = !detail::isVoid<T>;
} // namespace detail

template<class Data>
class UserInterface;

template<class Data>
class PtrBase {
protected:
  template<class T>
  using Members = typename Data::template Members<T>;
  template<class B>
  using Interface = typename Data::template Interface<B>;

  using EPtr = Interface<detail::Empty>;

  using EMembers = Members<EPtr>;
  using SigList = TL::MapFromAL<MethodWrapperPtrType, EMembers>;
  using TableType = TL::Convert<SigList, std::tuple>;

  using VPtr = Logic::IfElse<isThisConstForAll<EMembers>, const void*, void*>;

  template<class T, bool>
  friend class detail::ProxyPtr;
  friend UserInterface<Data>;
  PtrBase(VPtr ptr, const TableType* vtable) noexcept
      : ptr_(ptr), vtable_(vtable) {
  }

public:
  PtrBase() noexcept = default;
  template<detail::NonVoidClass T>
  PtrBase(T* ptr) noexcept : ptr_(ptr), vtable_(&vTable<Members<T>>) {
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

template<class Data>
class AnyPtr : Data::template Interface<impl::PtrBase<Data>> {
private:
  using Base = Data::template Interface<impl::PtrBase<Data>>;
  using UInterface = impl::UserInterface<Data>;

public:
  template<impl::detail::NonVoidClass T>
  AnyPtr(T* ptr) noexcept : Base{ptr} {
  }

  operator bool() const noexcept {
    return Base::vtable_;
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

  UInterface operator->() const noexcept {
    return UInterface(Base::ptr_, Base::vtable_);
  }
};
} // namespace poly
} // namespace ext
