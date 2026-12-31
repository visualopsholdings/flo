/*
  getvar.cpp
  
  Author: Paul Hamilton (paul@visualops.com)
  Date: 23-Sep-2026
  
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
optional<DictG> Func<GetVar>::exec(Transform &transform, State *state, const DictG &closure) {

//  L_TRACE("getvar " << Dict::toString(closure));

  auto name = Dict::getString(closure);
  if (!name) {
//    L_ERROR("closure not string");
    return nullopt;
  }
  
	if (!state->hasElem()) {
	  auto context = state->getContext();
	  if (context) {
// 	    L_TRACE(Dict::toString(*context));
// 	    L_TRACE(Dict::toString(*name));
      auto g = Dict::getGeneric(*context, *name);
      if (!g) {
//	      L_TRACE("not found");
        return nullopt;
      }
//	    L_TRACE("returning " << Dict::toString(*g));
	    return *g;
	  }
    L_ERROR("state has no elem or context for getvar");
    return nullopt;
	}
	
//  L_TRACE("getting from elem");
	auto elem = state->getElem();
	auto elemobj = Dict::getObject(elem);
	if (!elemobj) {
    L_ERROR("element is not object");
    return nullopt;
	}
	auto g = Dict::getGeneric(*elemobj, *name);
	if (!g) {
    return nullopt;
	}
	
	return *g;
    
}
