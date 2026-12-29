#include "mars_rover_systems/heartbeat.hpp"

#include <cstdint>
#include <string>

namespace mars_rover_systems
{

Heartbeat::Heartbeat(const std::string & rover_name)
: rover_name_(rover_name)
{
}

std::string Heartbeat::make_message(std::int64_t time_nanoseconds) const
{
  return rover_name_ + " is alive...Time(nanoseconds=" +
         std::to_string(time_nanoseconds) + ", clock_type=ROS_TIME)";
}

}  // namespace mars_rover_systems
