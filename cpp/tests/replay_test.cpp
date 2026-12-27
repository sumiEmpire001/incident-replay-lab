#include "incident/replay.hpp"
#include <cassert>
#include <vector>
#include <sstream>
int main() {
 using namespace incident;
 std::vector<Event> events;
 events.push_back(Event{"alice",false,10});
 events.push_back(Event{"alice",false,11});
 events.push_back(Event{"alice",false,12});
 std::vector<Alert> alerts;
 assert(replay(events,3,60,alerts));
 assert(alerts.size()==1 && alerts[0].user=="alice" && alerts[0].epoch_seconds==12);
 events.push_back(Event{"alice",true,13});
 events.push_back(Event{"alice",false,14});
 assert(replay(events,3,60,alerts) && alerts.size()==1);
 events.clear();
 events.push_back(Event{"bob",false,1});
 events.push_back(Event{"bob",false,61});
 assert(replay(events,2,60,alerts) && alerts.empty()); // half-open window
 events.clear();
 events.push_back(Event{"bob",false,4});
 events.push_back(Event{"bob",false,3});
 assert(replay(events,2,60,alerts) && alerts.size()==1 && alerts[0].epoch_seconds==4);
 const std::vector<Alert> previous=alerts;
 events[0].user="";
 assert(!replay(events,2,60,alerts) && alerts.size()==previous.size()); // invalid input preserves output
 assert(!replay(events,0,60,alerts));
 std::vector<Event> too_many_users;
 for(std::size_t i=0;i<=MAX_USERS;++i) {
  std::ostringstream name; name << "user" << i;
  too_many_users.push_back(Event{name.str(),false,static_cast<long long>(i)});
 }
 const std::size_t prior_size=alerts.size();
 assert(!replay(too_many_users,1,60,alerts) && alerts.size()==prior_size);
}
