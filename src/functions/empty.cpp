/*
  empty.cpp
  
  Author: Paul Hamilton (paul@visualops.com)
  Date: 31-Dec-2026
  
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
optional<DictG> Func<Empty>::exec(Transform &transform, State *state, const DictG &closure) {

//  L_TRACE("empty " << Dict::toString(closure));

  auto obj = Dict::getObject(closure);
  if (!obj) {
    // no closure is empty.
    return true;
  }
  auto result = transform.exec(*obj, state);
  if (!result) {
    // o result is empty.
    return true;
  }
//  L_TRACE("result: " << Dict::toString(*result));
  auto v = Dict::getVector(*result);
  if (v) {
    return v->size() == 0;
  }
  auto o = Dict::getObject(*result);
  if (o) {
//    L_TRACE("obj: " << Dict::toString(*o) << " size " << o->size());
    return o->size() == 0;
  }
  auto s = Dict::getString(*result);
  if (s) {
    return s->length() == 0;
  }
  
  // no other types of objects are empty.
  return false;
  
}
