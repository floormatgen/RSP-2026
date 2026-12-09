#ifndef RSP_NOVICE_METAFNS_HPP
#define RSP_NOVICE_METAFNS_HPP

namespace rsp::novice::detail {

template<typename Src, typename Dst>
struct carry_const {
  using type = Dst;
};

template<typename Src, typename Dst>
struct carry_const<const Src, Dst> {
  using type = const Dst;
};

template<typename Src, typename Dst>
using carry_const_t = typename carry_const<Src, Dst>::type;

} /* rsp::novice::detail */

#endif /* RSP_NOVICE_METAFNS_HPP */
