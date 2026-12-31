#pragma once
#include <utility>
template <class F> struct FtlRec { F f; template <class... A> decltype(auto) operator()(A&&... a) const { return const_cast<F&>(f)(*this, std::forward<A>(a)...); } };
struct FtlY { template <class F> FtlRec<F> operator%(F f) const { return {std::move(f)}; } };
