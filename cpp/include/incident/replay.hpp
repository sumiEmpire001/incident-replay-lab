#pragma once
#include <algorithm>
#include <deque>
#include <map>
#include <set>
#include <string>
#include <vector>
namespace incident {
static const std::size_t MAX_EVENTS = 100000;
static const std::size_t MAX_USERS = 10000;
struct Event { std::string user; bool success; long long epoch_seconds; };
struct Alert { std::string user; unsigned count; long long epoch_seconds; };
inline bool replay(const std::vector<Event>& input,unsigned threshold,unsigned window,std::vector<Alert>& alerts) {
 if(threshold==0 || window==0 || threshold>100000 || window>31536000 || input.size()>MAX_EVENTS) return false;
 std::vector<Event> events=input;
 std::set<std::string> users;
 for(std::size_t i=0;i<events.size();++i) {
  if(events[i].user.empty() || events[i].user.size()>128 || events[i].epoch_seconds<0) return false;
  users.insert(events[i].user);
  if(users.size()>MAX_USERS) return false;
 }
 std::stable_sort(events.begin(),events.end(),[](const Event&a,const Event&b){return a.epoch_seconds<b.epoch_seconds;});
 std::map<std::string,std::deque<long long> > failures;
 alerts.clear();
 for(std::size_t i=0;i<events.size();++i) {
  std::deque<long long>& q=failures[events[i].user];
  if(events[i].success){q.clear();continue;}
  while(!q.empty() && events[i].epoch_seconds-q.front()>=static_cast<long long>(window)) q.pop_front();
  q.push_back(events[i].epoch_seconds);
  if(q.size()==threshold) alerts.push_back(Alert{events[i].user,static_cast<unsigned>(q.size()),events[i].epoch_seconds});
 }
 return true;
}
}
