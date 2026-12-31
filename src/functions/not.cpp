/*
  not.cpp
  
  Author: Paul Hamilton (paul@visualops.com)
  Date: 29-Dec-2026
  
  Licensed under [version 3 of the GNU General Public License] contained in LICENSE.
 
  https://github.com/visualopsholdings/flo
*/

#include "control.hpp"
#include "transform.hpp"
#include "dict.hpp"
#include "log.hpp"

#include <boost/log/trivial.hpp>

using namespace vops::flo;
using namespace vops;

template<>
optional<DictG> Func<Not>::exec(Transform &transform, State *state, const DictG &closure) {

//  L_TRACE("not");

  auto obj = Dict::getObject(closure);
  if (!obj) {
    L_ERROR("closure not object");
    return nullopt;
  }
  auto result = transform.exec(*obj, state);
  if (!result) {
    // not null is true.
    return true;
  }
  auto b = Dict::getBool(*result);
  return !b || !*b;
  
}
