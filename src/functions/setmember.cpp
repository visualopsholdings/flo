/*
  setmember.cpp
  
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
optional<DictG> Func<SetMember>::exec(Transform &transform, State *state, const DictG &closure) {

//  L_TRACE("setmember " << Dict::toString(closure));

  auto obj = Dict::getObject(closure);
  if (!obj) {
    L_ERROR("closure not object");
    return nullopt;
  }
  
  auto name = Dict::getString(obj, "name");
  if (!name) {
    L_ERROR("missing name");
    return nullopt;
  }
  auto v = Dict::getGeneric(obj, "value");
  if (!v) {
    L_ERROR("missing value");
    return nullopt;
  }
  
  auto value = transform.exec(*v, state);
//  L_TRACE(Dict::toString(*value));
  
	if (!state->hasElem()) {
	  auto context = state->getContext();
	  if (context) {
	    if (!value) {
	      *context = Dict::removeKey(*context, *name);
	      return nullopt;
	    }
      (*context)[*name] = *value;
      return *context;
    }
    L_ERROR("state has no elem or context for setmember with context");
    return nullopt;
	}

  auto elem = state->getElem();
  auto elemobj = Dict::getObject(elem);
  if (!elemobj) {
    L_ERROR("element is not object");
    return nullopt;
  }
  
  // set the actual member into the object.
  // AND return the object :-)
  if (!value) {
	  *elemobj = Dict::removeKey(*elemobj, *name);
    return nullopt;
  }
  
  (*elemobj)[*name] = *value;
  state->setElem(*elemobj);
  return *elemobj;
    
}
