/* Boost.Flyweight test of key extractors returning temporaries.
 *
 * Copyright 2026 Joaquin M Lopez Munoz.
 * Distributed under the Boost Software License, Version 1.0.
 * (See accompanying file LICENSE_1_0.txt or copy at
 * http://www.boost.org/LICENSE_1_0.txt)
 *
 * See http://www.boost.org/libs/flyweight for library home page.
 */

#include "test_tmp_key_extractor.hpp"

#include <boost/core/lightweight_test.hpp>
#include <boost/flyweight.hpp>
#include <boost/flyweight/key_value.hpp>
#include <type_traits>

struct value
{
  explicit value(int n_):n(n_){}
  int n;
};

struct extract_key
{
  int operator()(const value& x)const noexcept{return x.n;}
};

typedef boost::flyweight<
  boost::flyweights::key_value<int,value,extract_key>
> fw;

void test_tmp_key_extractor()
{
  fw x(42);
  static_assert(std::is_same<decltype(x.get_key()),int>::value,
    "get_key() must return the extracted key by value");
  const int& k=x.get_key();
  BOOST_TEST_EQ(k,42);

  fw y(42);
  BOOST_TEST(&x.get()==&y.get());
  BOOST_TEST_EQ(k,42);
}
