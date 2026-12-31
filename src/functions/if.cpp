/*
  if.cpp
  
  Author: Paul Hamilton (paul@visualops.com)
  Date: 28-May-2024
  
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
optional<DictG> Func<If>::exec(Transform &transform, State *state, const DictG &closure) {
  
//  L_TRACE("if " << Dict::toString(closure));

  auto obj = Dict::getObject(closure);
  if (!obj) {
    L_ERROR("closure not object");
    return nullopt;
  }
  auto p = Dict::getGeneric(obj, "p");
  if (!p) {
    L_ERROR("no p");
    return nullopt;
  }
  auto result = transform.exec(*p, state);
  if (!result) {
    return nullopt;
  }
//  L_TRACE("p: " << Dict::toString(*result));
  auto b = Dict::getBool(*result);
  auto c = Dict::getGeneric(obj, (b && *b) ? "then" : "else");
  if (!c) {
    return nullopt;
  }
  
  // execute the branch.
  return transform.exec(*c, state);
  
}
