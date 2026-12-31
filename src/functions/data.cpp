/*
  data.cpp
  
  Author: Paul Hamilton (paul@visualops.com)
  Date: 29-Dec-2026
  
  Licensed under [version 3 of the GNU General Public License] contained in LICENSE.
 
  https://github.com/visualopsholdings/flo
*/

#include "values.hpp"
#include "transform.hpp"
#include "dict.hpp"
#include "log.hpp"

#include <boost/log/trivial.hpp>

using namespace vops::flo;
using namespace vops;

template<>
optional<DictG> Func<Data>::exec(Transform &transform, State *state, const DictG &closure) {

//  L_TRACE("data");

  auto s = Dict::getString(closure);
  if (!s) {
    BOOST_LOG_TRIVIAL(error) << "closure is not string";
    return nullopt;
  }
  
  return *s;
  
}
