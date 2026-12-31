/*
  control.hpp
  
  Author: Paul Hamilton (paul@visualops.com)
  Date: 2-Nov-2025
  
  "Control" category functions as specified in docs.json.
  
  Licensed under [version 3 of the GNU General Public License] contained in LICENSE.
 
  https://github.com/visualopsholdings/flo
*/

#ifndef H_control
#define H_control

#include "function.hpp"

namespace vops {
namespace flo {

class If: public Func<If> {
};

class Apply: public Func<Apply> {
};

class Pass: public Func<Pass> {
};

class Select: public Func<Select> {
};

class Equal: public Func<Equal> {
};

class Quote: public Func<Quote> {
};

class Debug: public Func<Debug> {
};

class NextState: public Func<NextState> {
};

class Elements: public Func<Elements> {
};

class And: public Func<And> {
};

class Or: public Func<Or> {
};

class Complete: public Func<Complete> {
};

class Past: public Func<Past> {
};

class Present: public Func<Present> {
};

class Last: public Func<Last> {
};

class Future: public Func<Future> {
};

class Not: public Func<Not> {
};

class Single: public Func<Single> {
};

class StateName: public Func<StateName> {
};

class Empty: public Func<Empty> {
};

class FirstState: public Func<FirstState> {
};

} // flo
} // vops

#endif // H_control
