/*
  getmember.cpp
  
  Author: Paul Hamilton (paul@visualops.com)
  Date: 30-May-2024
  
  Licensed under [version 3 of the GNU General Public License] contained in LICENSE.
 
  https://github.com/visualopsholdings/flo
*/

#include "data.hpp"
#include "transform.hpp"
#include "state.hpp"
#include "dict.hpp"
#include "log.hpp"

using namespace vops::flo;
using namespace vops;

template<>
optional<DictG> Func<GetMember>::exec(Transform &transform, State *state, const DictG &closure) {

//  L_TRACE("getmember " << Dict::toString(closure));

  auto obj = Dict::getObject(closure);
  if (!obj) {
    L_ERROR("closure not object");
    return nullopt;
  }
  
  auto name = Dict::getString(*obj, "name");
  if (!name) {
    L_ERROR("missing name");
    return nullopt;
  }

  auto var = Dict::getString(*obj, "var");

  if (!state->hasElem()) {
	  auto context = state->getContext();
	  if (context) {
	    if (var) {
//	      L_TRACE("from context, has var " << Dict::toString(*context) << " " << *var);
        auto o = Dict::getObject(*context, *var);
        if (o) {
          return Dict::getGeneric(*o, *name);
        }
        return nullopt;
	    }
	    // no var, just straight from the context.
      return Dict::getGeneric(*context, *name);
	  }
    L_ERROR("state has no elem or context for getmember");
    return nullopt;
  }
  
  auto elem = state->getElem();
  auto elemobj = Dict::getObject(elem);
  if (!elemobj) {
    L_ERROR("element is not object");
    return nullopt;
  }
  if (var) {
    auto o = Dict::getObject(*elemobj, *var);
    if (!o) {
      return nullopt;
    }
      return Dict::getGeneric(*o, *name);
  }
  // no var, just straight from the obj.
  return Dict::getGeneric(*elemobj, *name);
    
}
