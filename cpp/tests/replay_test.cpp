#include "incident/replay.hpp"
#include <cassert>
int main(){std::vector<incident::Event> e; e.push_back({"alice",false,10});e.push_back({"alice",false,11});e.push_back({"alice",false,12});std::vector<incident::Alert>a;assert(incident::replay(e,3,60,a));assert(a.size()==1&&a[0].user=="alice");e.push_back({"alice",true,13});e.push_back({"alice",false,14});assert(incident::replay(e,3,60,a)&&a.size()==1);assert(!incident::replay(e,0,60,a));}
