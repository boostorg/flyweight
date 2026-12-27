/* Copyright 2026 Joaquin M Lopez Munoz.
 * Distributed under the Boost Software License, Version 1.0.
 * (See accompanying file LICENSE_1_0.txt or copy at
 * http://www.boost.org/LICENSE_1_0.txt)
 *
 * See http://www.boost.org/libs/flyweight for library home page.
 */

#ifndef BOOST_FLYWEIGHT_DETAIL_KEY_RETURN_TYPE_HPP
#define BOOST_FLYWEIGHT_DETAIL_KEY_RETURN_TYPE_HPP

#if defined(_MSC_VER)
#pragma once
#endif

#include <boost/type_traits/declval.hpp>

namespace boost{

namespace flyweights{

namespace detail{

/* tells if a type converts to const Key& or a temporary Key */

template<typename T,typename Key>
struct key_return_type
{
private:
  static const Key& select(const Key&);
  static Key        select(Key&&);

public:
  typedef decltype(select(boost::declval<const T&>())) type;
};

} /* namespace flyweights::detail */

} /* namespace flyweights */

} /* namespace boost */

#endif
