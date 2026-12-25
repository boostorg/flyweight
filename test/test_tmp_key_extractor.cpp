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

#include <boost/config.hpp>
#include <boost/core/lightweight_test.hpp>
#include <boost/core/lightweight_test_trait.hpp>
#include <boost/flyweight.hpp>
#include <boost/flyweight/key_value.hpp>
#include <boost/flyweight/no_tracking.hpp>
#include <type_traits>

using namespace boost::flyweights;

struct value
{
  explicit value(int n_):n(n_){}
  int n;
};

struct extract_key
{
  int operator()(const value& x)const noexcept{return x.n;}
};

struct extract_key_ref
{
  const int& operator()(const value& x)const noexcept{return x.n;}
};

template<
  typename ValueOrKeyValue,typename KeyReturnType,typename TrackingPolicy
>
void test_tmp_key_extractor()
{
  using flyweight=boost::flyweights::flyweight<ValueOrKeyValue,TrackingPolicy>;

  flyweight x(42);
  BOOST_TEST_TRAIT_TRUE((
    std::is_same<decltype(x.get_key()),KeyReturnType>)); 
  const int& k=x.get_key();
  BOOST_TEST_EQ(k,42);

  flyweight y(42);
  BOOST_TEST(&x.get()==&y.get());
  BOOST_TEST_EQ(k,42);
}

template<typename ValueOrKeyValue,typename KeyReturnType>
void test_tmp_key_extractor()
{
  test_tmp_key_extractor<ValueOrKeyValue,KeyReturnType,refcounted>();
  test_tmp_key_extractor<ValueOrKeyValue,KeyReturnType,no_tracking>();
}

#if !defined(BOOST_NO_EXCEPTIONS)
struct throwing_extract_key
{
  static bool do_throw;

  int operator()(const value& x)const
  {
    if(do_throw)throw 42;
    return x.n;
  }
};

bool throwing_extract_key::do_throw=false;

template<typename TrackingPolicy>
void test_throwing_key_extractor()
{
  flyweight<key_value<int,value,throwing_extract_key>,TrackingPolicy> x(42);

  /* Checks get_key noexcept qualifier allows for throwing instead of
   * forcing termination.
   */
  throwing_extract_key::do_throw=true;
  BOOST_TEST_THROWS(x.get_key(),int);
  throwing_extract_key::do_throw=false;
}
#endif

void test_tmp_key_extractor()
{
  test_tmp_key_extractor<int,const int&>();
  test_tmp_key_extractor<key_value<int,value>,const int&>();
  test_tmp_key_extractor<key_value<int,value,extract_key>,int>();
  test_tmp_key_extractor<key_value<int,value,extract_key_ref>,const int&>();

#if !defined(BOOST_NO_EXCEPTIONS)
  test_throwing_key_extractor<refcounted>();
  test_throwing_key_extractor<no_tracking>();
#endif
}
