/* Boost.Flyweight test of key extractors returning temporaries.
 *
 * Copyright 2006-2026 Joaquin M Lopez Munoz.
 * Distributed under the Boost Software License, Version 1.0.
 * (See accompanying file LICENSE_1_0.txt or copy at
 * http://www.boost.org/LICENSE_1_0.txt)
 *
 * See http://www.boost.org/libs/flyweight for library home page.
 */

#include <boost/core/lightweight_test.hpp>
#include "test_tmp_key_extractor.hpp"

int main()
{
  test_tmp_key_extractor();
  return boost::report_errors();
}
