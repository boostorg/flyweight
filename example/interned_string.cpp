/* Boost.Flyweight example of string interning using std::string_view.
 *
 * Copyright 2026 Joaquin M Lopez Munoz.
 * Distributed under the Boost Software License, Version 1.0.
 * (See accompanying file LICENSE_1_0.txt or copy at
 * http://www.boost.org/LICENSE_1_0.txt)
 *
 * See http://www.boost.org/libs/flyweight for library home page.
 */

#include <boost/flyweight.hpp>
#include <boost/flyweight/key_value.hpp>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

using namespace boost::flyweights;

/* We define a string interning flyweight class that uses std::string_view
 * as its key and stores interned values as std::strings.
 */

struct string_view_extractor
{
  /* In many cases, a key extractor returns a const reference to some internal
   * data member of the value. Here, we construct the key (a std::string_view)
   * on the fly.
   */

  std::string_view operator()(const std::string& s)const noexcept
  {
    return s;
  }
};

using interned_string=flyweight<
  key_value<std::string_view,std::string,string_view_extractor>
>;

/* Tokenization works exclusively with std::string_views. A std::string
 * is constructed only when a word is encountered for the first time.
 */

std::vector<interned_string> tokenize(std::string_view text)
{
  constexpr std::string_view separators=" \t\n.,;:!?'\"-";
  std::vector<interned_string> words;

  for(auto first=text.find_first_not_of(separators);first!=text.npos;){
    auto last=text.find_first_of(separators,first);
    words.emplace_back(text.substr(first,last-first));
    first=text.find_first_not_of(separators,last);
  }

  return words;
}

int main()
{
  std::string_view text=
    "It was the best of times, it was the worst of times, it was the age of "
    "wisdom, it was the age of foolishness, it was the epoch of belief, it "
    "was the epoch of incredulity, it was the season of Light, it was the "
    "season of Darkness, it was the spring of hope, it was the winter of "
    "despair, we had everything before us, we had nothing before us, we were "
    "all going direct to Heaven, we were all going direct the other way--in "
    "short, the period was so far like the present period, that some of its "
    "noisiest authorities insisted on its being received, for good or for "
    "evil, in the superlative degree of comparison only.";

  auto words=tokenize(text);
  for(const auto& w: words)std::cout<<w<<" ";
  std::cout<<"\n";
}
