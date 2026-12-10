#ifndef RSP_NOVICE_METAFNS_HPP
#define RSP_NOVICE_METAFNS_HPP

namespace rsp::novice::detail {

template<typename T, typename U>
struct carry_const {
  using type = U;
};

template<typename T, typename U>
struct carry_const<const T, U> {
  using type = const U;
};

template<typename T, typename U>
using carry_const_t = typename carry_const<T, U>::type;

} /* rsp::novice::detail */

#endif /* RSP_NOVICE_METAFNS_HPP */
