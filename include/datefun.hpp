/*
  datefun.hpp
  
  Author: Paul Hamilton (paul@visualops.com)
  Date: 24-Sep-2026
  
  "Date" category functions as specified in docs.json.
  
  Licensed under [version 3 of the GNU General Public License] contained in LICENSE.
 
  https://github.com/visualopsholdings/flo
*/

#ifndef H_datefun
#define H_datefun

#include "function.hpp"

namespace vops {
namespace flo {

class ConvertDate: public Func<ConvertDate> {
};

class ParseDate: public Func<ParseDate> {
};

class FormatDate: public Func<FormatDate> {
};

} // flo
} // vops

#endif // H_datefun
