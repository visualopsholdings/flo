/*
  equal.cpp
  
  Author: Paul Hamilton (paul@visualops.com)
  Date: 30-May-2024
  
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

bool compareNilTo(const DictG &value) {

  // then they are still equal.
  auto b = Dict::getBool(value);
  if (b) {
    // false is the same as nil
    L_TRACE("value is bool");
    return !*b;
  }

  // try for a number.
  auto n = Dict::getNum(value);
  if (n) {
    // 0 is the same as nil.
    return *n == 0;
  }
  
  // anything else doesn't match.
  return false;

}

template<>
optional<DictG> Func<Equal>::exec(Transform &transform, State *state, const DictG &closure) {

//  L_TRACE("equal " << Dict::toString(closure));

  auto a = Dict::getVector(closure);
  if (!a) {
    L_ERROR("closure not array");
    return nullopt;
  }
  
  auto i = a->begin();
  auto head = *i;
  auto lvalue = transform.exec(head, state);
  i++;
  while (i != a->end()) {
    auto rvalue = transform.exec(*i, state);
    if (lvalue) {
      if (rvalue) {
//        L_TRACE("compare by string");
        // compare by their string values.
        if (Dict::toString(*lvalue) != Dict::toString(*rvalue)) {
          return false;
        }
      }
      else {
//        L_TRACE("no rvalue");
        if (!compareNilTo(*lvalue)) {
          return false;
        }
      }
    }
    else if (rvalue) {
//      L_TRACE("no lvalue");
      if (!compareNilTo(*rvalue)) {
        return false;
      }
    }
    else {
//      L_TRACE("both nil");
    }
    
    // try next.
    i++;
  }
  
  // must be all equal.
  return true;
    
}
