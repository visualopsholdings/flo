/*
  formatDate.cpp
  
  Author: Paul Hamilton (paul@visualops.com)
  Date: 1-Jan-2027
  
  Licensed under [version 3 of the GNU General Public License] contained in LICENSE.
 
  https://github.com/visualopsholdings/flo
*/

#include "datefun.hpp"
#include "transform.hpp"
#include "state.hpp"
#include "dict.hpp"
#include "date.hpp"
#include "log.hpp"

using namespace std;
using namespace vops::flo;

template<>
optional<DictG> Func<FormatDate>::exec(Transform &transform, State *state, const DictG &closure) {
  
//  L_TRACE("formatDate " << Dict::toString(closure));

  auto format = Dict::getStringG(closure, "format");
  if (format) {
    auto value = Dict::getObjectG(closure, "value");
    if (!value) {
      return nullopt;
    }
    auto d = transform.exec(*value, state);
    if (!d) {
      return nullopt;
    }
    auto s = Dict::getString(*d);
    if (!s) {
      return nullopt;
    }
    
    time_t t = Date(true).fromISODate(*s) / 1000;
    auto tm = localtime(&t);
    
    string fmt;
    if (*format == "time") {
      fmt = "%I:%M:%S %p";
    }
    else if (*format == "short") {
      fmt = "%b %e, %Y";
    }
    else if (*format == "long") {
      fmt = "%a, %b %e, %Y %I:%M %p";
    }
    else {
      return *s;
    }
    stringstream ss;
    ss << put_time(tm, fmt.c_str());
    return ss.str();
  }

  return nullopt;
         
}
