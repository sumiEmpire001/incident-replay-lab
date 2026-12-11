#pragma once
#include <algorithm>
#include <map>
#include <string>
#include <vector>
namespace incident {
struct Event { std::string user; bool success; long long epoch_seconds; };
struct Alert { std::string user; unsigned count; long long epoch_seconds; };
inline bool replay(const std::vector<Event>& input,unsigned threshold,unsigned window,std::vector<Alert>& alerts) {
 if(threshold==0 || window==0 || threshold>100000 || window>31536000) return false;
 std::vector<Event> events=input;
 for(std::size_t i=0;i<events.size();++i) if(events[i].user.empty() || events[i].user.size()>128 || events[i].epoch_seconds<0) return false;
 std::stable_sort(events.begin(),events.end(),[](const Event&a,const Event&b){return a.epoch_seconds<b.epoch_seconds;});
 std::map<std::string,std::vector<long long> > failures;
 alerts.clear();
 for(std::size_t i=0;i<events.size();++i) {
  std::vector<long long>& q=failures[events[i].user];
  if(events[i].success){q.clear();continue;}
  while(!q.empty() && events[i].epoch_seconds-q.front()>=static_cast<long long>(window)) q.erase(q.begin());
  q.push_back(events[i].epoch_seconds);
  if(q.size()==threshold) alerts.push_back(Alert{events[i].user,static_cast<unsigned>(q.size()),events[i].epoch_seconds});
 }
 return true;
}
}
